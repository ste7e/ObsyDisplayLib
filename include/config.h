#define ESP32s3

#if defined(ESP32s2) || defined(ESP32s3)
#define OLED_PIN_NUM_SDA 4
#define OLED_PIN_NUM_SCL 5
#else
#define OLED_PIN_NUM_SDA 16
#define OLED_PIN_NUM_SCL 17
#endif
#define OLED_PIN_NUM_RST -1

#define OLED_ROTATION 180

