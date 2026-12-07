#pragma once
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"
#pragma GCC diagnostic ignored "-Wdeprecated-enum-enum-conversion"

#include "config.h"
#include "esp_log.h"
#include "esp_lvgl_port.h"
#include "lvgl.h"

#include "DisplayPanel.h"

class DisplayScreen
{
private:
    lv_obj_t *screen = nullptr;
    lv_obj_t **labels = nullptr;
    int labelCount = 0;
    bool initialized = false;
    DisplayPanel *parentPanel = nullptr;
    int rotation = 0; // 0, 90, 180, 270

public:
    const static char *TAG;

    DisplayScreen(int rot)
    {
        rotation = rot;
    }

    void Begin(DisplayPanel *panel, bool activate = true)
    {
        parentPanel = panel;

        // create a new screen object in lvgl
        screen = lv_obj_create(NULL);

        initialized = true;

        parentPanel->SetRotation(rotation);

        if (activate)
            Activate();
    }
    void Activate()
    {
        if (initialized)
        {
            lv_scr_load(screen);
        }
    }
    void SetRotation(int rot)
    {
        rotation = rot;

        if (parentPanel != nullptr)
        {
            parentPanel->SetRotation(rot);
        }
    }

    bool IsInitialized()
    {
        return initialized;
    }

    int createLabel(const char *text, int xPos, int yPos, int width = 0, int height = 0, int alignment = LV_ALIGN_TOP_LEFT, bool scroll = true)
    {
        ESP_LOGD(TAG, "Creating label at position (%d, %d) with text: \"%s\", Alignment: %d", xPos, yPos, text, alignment);

        if (!initialized)
        {
            ESP_LOGE(TAG, "Display not initialized. Call Begin() first.");
            return -1;
        }

        lv_obj_t *scr = screen == 0 ? lv_scr_act() : screen;
        lv_obj_t *label = lv_label_create(scr);
        if (scroll)
            lv_label_set_long_mode(label, LV_LABEL_LONG_SCROLL_CIRCULAR); /* Circular scroll */
        lv_label_set_text(label, text);
        /* Size of the screen (if you use rotation 90 or 270, please set disp->driver->ver_res) */
        if (width > 0)
        {
            ESP_LOGD(TAG, "Fixed width");
            lv_obj_set_width(label, width);
        }
        else
        {
            if (scroll)
            {
                ESP_LOGD(TAG, "Fixed width for scrolling");
                lv_obj_set_width(label, parentPanel->GetHRes());
            }
        }
        if (height > 0)
        {
            lv_obj_set_height(label, height);
        }
        lv_obj_align(label, alignment, xPos, yPos);
        lv_obj_set_style_text_font(label, &lv_font_montserrat_14, 0);

        return addLabel(label);
    }
    int getLabelCount() const
    {
        return labelCount;
    }
    int addLabel(lv_obj_t *label)
    {
        if (labels == nullptr)
        {
            labels = new lv_obj_t *[1];
            labelCount = 0;
        }
        else
        {
            lv_obj_t **newLabels = new lv_obj_t *[labelCount + 1];
            for (int i = 0; i < labelCount; ++i)
            {
                newLabels[i] = labels[i];
            }
            delete[] labels;
            labels = newLabels;
        }
        labels[labelCount++] = label;
        return labelCount - 1; // Return the index of the newly added label
    }
    void setLabelText(int index, const char *text)
    {
        if (index < 0 || index >= labelCount)
        {
            ESP_LOGE(TAG, "Invalid label index: %d, text = %s", index, text);
            return;
        }
        lv_label_set_text(labels[index], text);
    }
    void setLabelPosition(int index, int xPos, int yPos)
    {
        setLabelPosition(index, LV_ALIGN_TOP_LEFT, xPos, yPos);
    }
    void setLabelPosition(int index, lv_align_t alignment, int xPos, int yPos)
    {
        if (index < 0 || index >= labelCount)
        {
            ESP_LOGE(TAG, "Invalid label index: %d", index);
            return;
        }
        ESP_LOGD(TAG, "Label %d: Alignment %d", index, alignment);
        lv_obj_align(labels[index], alignment, xPos, yPos);
    }
    void setLabelFontSize(int index, int fontSize)
    {
        switch (fontSize)
        {
        case 8:
            lv_obj_set_style_text_font(labels[index], &lv_font_montserrat_8, 0);
            break;
        case 14:
            lv_obj_set_style_text_font(labels[index], &lv_font_montserrat_14, 0);
            break;
        case 24:
            lv_obj_set_style_text_font(labels[index], &lv_font_montserrat_24, 0);
            break;
        case 30:
            lv_obj_set_style_text_font(labels[index], &lv_font_montserrat_30, 0);
            break;
        default:
            ESP_LOGE(TAG, "Unsupported font size %d", fontSize);
            break;
        }
    }
};