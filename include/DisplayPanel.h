
#include "esp_lcd_panel_io.h"
#include "esp_lcd_panel_ops.h"
#include "esp_err.h"
#include "esp_log.h"
#include "driver/i2c_master.h"
#include "esp_lvgl_port.h"
#include "lvgl.h"
#include "esp_lcd_panel_vendor.h"

#include "config.h"

#define I2C_BUS_PORT 0
#define OLED_PIXEL_CLOCK_HZ (400 * 1000)
#define OLED_I2C_HW_ADDR 0x3C
#define OLED_LCD_CMD_BITS 8
#define OLED_LCD_PARAM_BITS 8
#define OLED_LCD_H_RES 128
#define OLED_LCD_V_RES 64

class DisplayPanel
{
public:
    DisplayPanel() : pinSDA(OLED_PIN_NUM_SDA), pinSCL(OLED_PIN_NUM_SCL) {};
    DisplayPanel(int sdaPin, int sclPin) : pinSDA(sdaPin), pinSCL(sclPin) {}

    const char *TAG = "DisplayPanel";

    void Begin()
    {
        ESP_LOGI(TAG, "Initialize I2C bus");
        i2c_master_bus_handle_t i2c_bus = NULL;
        i2c_master_bus_config_t bus_config = {
            .i2c_port = I2C_BUS_PORT,
            .sda_io_num = static_cast<gpio_num_t>(pinSDA),
            .scl_io_num = static_cast<gpio_num_t>(pinSCL),
            .clk_source = I2C_CLK_SRC_DEFAULT,
            .glitch_ignore_cnt = 7,
            .flags = {
                .enable_internal_pullup = true,
            },
        };

        ESP_ERROR_CHECK(i2c_new_master_bus(&bus_config, &i2c_bus));

        ESP_LOGI(TAG, "Install panel IO");
        esp_lcd_panel_io_i2c_config_t io_config = {
            .dev_addr = OLED_I2C_HW_ADDR,
            .scl_speed_hz = OLED_PIXEL_CLOCK_HZ,
            .control_phase_bytes = 1,              // According to SSD1306 datasheet
            .dc_bit_offset = 6,                    // According to SSD1306 datasheet
            .lcd_cmd_bits = OLED_LCD_CMD_BITS,     // According to SSD1306 datasheet
            .lcd_param_bits = OLED_LCD_PARAM_BITS, // According to SSD1306 datasheet
            .on_color_trans_done = NULL,
            .user_ctx = NULL,
            .flags = {},
        };
        ESP_ERROR_CHECK(esp_lcd_new_panel_io_i2c(i2c_bus, &io_config, &io_handle));

        ESP_LOGI(TAG, "Install SSD1306 panel driver");
        panel_handle = NULL;
        esp_lcd_panel_dev_config_t panel_config = {};
        // panel_config.reset_gpio_num = OLED_PIN_NUM_RST;
        panel_config.bits_per_pixel = 1;
        esp_lcd_panel_ssd1306_config_t ssd1306_config = {
            .height = OLED_LCD_V_RES,
        };
        panel_config.vendor_config = &ssd1306_config;
        ESP_ERROR_CHECK(esp_lcd_new_panel_ssd1306(io_handle, &panel_config, &panel_handle));

        ESP_ERROR_CHECK(esp_lcd_panel_reset(panel_handle));
        ESP_ERROR_CHECK(esp_lcd_panel_init(panel_handle));
        ESP_ERROR_CHECK(esp_lcd_panel_disp_on_off(panel_handle, true));

        ESP_LOGI(TAG, "Initialize LVGL");
        const lvgl_port_cfg_t lvgl_cfg = ESP_LVGL_PORT_INIT_CONFIG();
        lvgl_port_init(&lvgl_cfg);

        disp = lvgl_port_add_disp(GetDisplayConfig());
    }

    lvgl_port_display_cfg_t *GetDisplayConfig()
    {
        disp_cfg.io_handle = io_handle;
        disp_cfg.panel_handle = panel_handle;
        return &disp_cfg;
    }

    void SetRotation(int rotation)
    {
        if (disp != nullptr)
        {
            lv_disp_rot_t lv_rotation = LV_DISP_ROT_NONE;
            switch (rotation)
            {
            case 0:
                lv_rotation = LV_DISP_ROT_NONE;
                break;
            case 90:
                lv_rotation = LV_DISP_ROT_90;
                break;
            case 180:
                lv_rotation = LV_DISP_ROT_180;
                break;
            case 270:
                lv_rotation = LV_DISP_ROT_270;
                break;
            default:
                ESP_LOGW(TAG, "Invalid rotation value: %d. Using default (0)", rotation);
                lv_rotation = LV_DISP_ROT_NONE;
                break;
            }
            lv_disp_set_rotation(disp, lv_rotation);
        }
    }

    void SwitchOnOff(bool on)
    {
        esp_lcd_panel_disp_on_off(panel_handle, on);
    }

    int GetHRes() {
        return disp->driver->hor_res;
    }
    int GetVRes() {
        return disp->driver->ver_res;
    }

private:
    esp_lcd_panel_handle_t panel_handle = nullptr;
    esp_lcd_panel_io_handle_t io_handle = NULL;
    lv_disp_t *disp = nullptr;

    int pinSDA = OLED_PIN_NUM_SDA;
    int pinSCL = OLED_PIN_NUM_SCL;

    lvgl_port_display_cfg_t disp_cfg = {
        .io_handle = io_handle,
        .panel_handle = panel_handle,
        .buffer_size = OLED_LCD_H_RES * OLED_LCD_V_RES,
        .double_buffer = true,
        .hres = OLED_LCD_H_RES,
        .vres = OLED_LCD_V_RES,
        .monochrome = true,
        .rotation = {
            .swap_xy = false,
            .mirror_x = false,
            .mirror_y = false,
        },
        .flags = {},
    };
};