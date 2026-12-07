#pragma once

#include "DisplayScreen.h"
#include "variableArgs.h"

class DisplayLabel
{
public:
    const char *TAG = "DisplayLabel";
    DisplayLabel(int x, int y, int width = 0, int height = 0, lv_align_t alignment = LV_ALIGN_TOP_LEFT, bool scroll = true)
    {
        // Create a label object
        for (int i = 0; i < MAX_DISPLAYS; i++)
        {
            parentDisplay[i] = nullptr;
            labelId[i] = -1; // Invalid label ID
        }

        this->x = x;
        this->y = y;
        this->width = width;
        this->height = height;
        this->alignment = alignment;
        this->scroll = scroll;
        this->enabled = true;
    }

    DisplayLabel &AddToParentDisplay(DisplayScreen *parent)
    {
        if (!parent->IsInitialized())
        {
            ESP_LOGD(TAG, "AddToDisplay called on non-initialized display object");
            return *this;
        }

        // find next parent slot
        int i = 0;
        for (i = 0; parentDisplay[i] != nullptr && i < MAX_DISPLAYS; i++)
            ;

        if (i >= MAX_DISPLAYS)
        {
            ESP_LOGD(TAG, "AddToParentDisplay called when all parent slots have been used");
            return *this;
        }

        parentDisplay[i] = parent;
        labelId[i] = parentDisplay[i]->createLabel("", x, y, width, height, alignment, scroll);

        return *this;
    }

    DisplayLabel &setText(const char *text)
    {
        for (int i = 0; i < MAX_DISPLAYS; i++)
        {
            if ((parentDisplay[i] != nullptr) && (parentDisplay[i]->IsInitialized()))
                parentDisplay[i]->setLabelText(labelId[i], text);
        }
        return *this;
    }

    DisplayLabel &setTextFormat(const char *fmt, ...)
    {
        VARIABLE_ARGS(fmt, buf)
        return setText(buf);
    }

    DisplayLabel &setPosition(int x, int y)
    {
        for (int i = 0; i < MAX_DISPLAYS; i++)
        {
            if ((parentDisplay[i] != nullptr) && (parentDisplay[i]->IsInitialized()))
                parentDisplay[i]->setLabelPosition(labelId[i], alignment, x, y);
        }
        return *this;
    }

    DisplayLabel &setFontSize(int newSize)
    {
        fontSize = newSize;
        for (int i = 0; i < MAX_DISPLAYS; i++)
        {
            if ((parentDisplay[i] != nullptr) && (parentDisplay[i]->IsInitialized()))
                parentDisplay[i]->setLabelFontSize(labelId[i], fontSize);
        }
        return *this;
    }

    DisplayLabel &setAlignment(lv_align_t newAlignment)
    {
        alignment = newAlignment;
        return *this;
    }

    void Enable()
    {
        enabled = true;
    }
    void Disable()
    {
        enabled = false;
    }

private:
    DisplayScreen *parentDisplay[MAX_DISPLAYS];
    int labelId[MAX_DISPLAYS];
    int x, y, width, height;
    int fontSize = 0;
    lv_align_t alignment = LV_ALIGN_TOP_LEFT;
    bool scroll = true;
    bool enabled = true; // enabled = visible
};

#define VARIABLE_ARGS(fmt, buf)    \
    va_list args;                  \
    va_start(args, fmt);           \
    VARIABLE_ARGSV(fmt, args, buf) \
    va_end(args);

#if 0    
void test(const char* fmt, ...)
{
    va_list args;
    __builtin_va_start(args, fmt);
    char dummyBuffer[1];
    va_list args1;
    __builtin_va_copy(args1, args);
    va_list args2;
    __builtin_va_copy(args2, args);
    int bufRequired = vsnprintf(dummyBuffer, 0, fmt, args1);
    if (bufRequired < 1)
    {
        do
        {
            do
            {
                if ((5 >= ((ESP_LOG_ERROR) & ((1 << (3)) - 1))))
                {
                    do
                    {
                        if (((ESP_LOG_ERROR) & ((1 << (3)) - 1)) == ESP_LOG_ERROR)
                        {
                            esp_log((__extension__({ esp_log_config_t __esp_log_config; __esp_log_config.data = (ESP_LOG_ERROR); __esp_log_config; })), "VARIABLE_ARGS", ""
                                                                           "E"
                                                                           " (%"
                                                                           "l"
                                                                           "u"
                                                                           ") %s: "
                                                                           "vsnprintf returned an error for format: "
                                                                           ""
                                                                           "\n",
                                    esp_log_timestamp(), "VARIABLE_ARGS");
                        }
                        else if (((ESP_LOG_ERROR) & ((1 << (3)) - 1)) == ESP_LOG_WARN)
                        {
                            esp_log((__extension__({ esp_log_config_t __esp_log_config; __esp_log_config.data = (ESP_LOG_WARN); __esp_log_config; })), "VARIABLE_ARGS", ""
                                                                           "W"
                                                                           " (%"
                                                                           "l"
                                                                           "u"
                                                                           ") %s: "
                                                                           "vsnprintf returned an error for format: "
                                                                           ""
                                                                           "\n",
                                    esp_log_timestamp(), "VARIABLE_ARGS");
                        }
                        else if (((ESP_LOG_ERROR) & ((1 << (3)) - 1)) == ESP_LOG_DEBUG)
                        {
                            esp_log((__extension__({ esp_log_config_t __esp_log_config; __esp_log_config.data = (ESP_LOG_DEBUG); __esp_log_config; })), "VARIABLE_ARGS", ""
                                                                           "D"
                                                                           " (%"
                                                                           "l"
                                                                           "u"
                                                                           ") %s: "
                                                                           "vsnprintf returned an error for format: "
                                                                           ""
                                                                           "\n",
                                    esp_log_timestamp(), "VARIABLE_ARGS");
                        }
                        else if (((ESP_LOG_ERROR) & ((1 << (3)) - 1)) == ESP_LOG_VERBOSE)
                        {
                            esp_log((__extension__({ esp_log_config_t __esp_log_config; __esp_log_config.data = (ESP_LOG_VERBOSE); __esp_log_config; })), "VARIABLE_ARGS", ""
                                                                           "V"
                                                                           " (%"
                                                                           "l"
                                                                           "u"
                                                                           ") %s: "
                                                                           "vsnprintf returned an error for format: "
                                                                           ""
                                                                           "\n",
                                    esp_log_timestamp(), "VARIABLE_ARGS");
                        }
                        else
                        {
                            esp_log((__extension__({ esp_log_config_t __esp_log_config; __esp_log_config.data = (ESP_LOG_INFO); __esp_log_config; })), "VARIABLE_ARGS", ""
                                                                           "I"
                                                                           " (%"
                                                                           "l"
                                                                           "u"
                                                                           ") %s: "
                                                                           "vsnprintf returned an error for format: "
                                                                           ""
                                                                           "\n",
                                    esp_log_timestamp(), "VARIABLE_ARGS");
                        }
                    } while (0);
                }
            } while (0);
        } while (0);
        do
        {
            do
            {
                if ((5 >= ((ESP_LOG_ERROR) & ((1 << (3)) - 1))))
                {
                    do
                    {
                        if (((ESP_LOG_ERROR) & ((1 << (3)) - 1)) == ESP_LOG_ERROR)
                        {
                            esp_log((__extension__({ esp_log_config_t __esp_log_config; __esp_log_config.data = (ESP_LOG_ERROR); __esp_log_config; })), "VARIABLE_ARGS", ""
                                                                           "E"
                                                                           " (%"
                                                                           "l"
                                                                           "u"
                                                                           ") %s: " fmt ""
                                                                           "\n",
                                    esp_log_timestamp(), "VARIABLE_ARGS");
                        }
                        else if (((ESP_LOG_ERROR) & ((1 << (3)) - 1)) == ESP_LOG_WARN)
                        {
                            esp_log((__extension__({ esp_log_config_t __esp_log_config; __esp_log_config.data = (ESP_LOG_WARN); __esp_log_config; })), "VARIABLE_ARGS", ""
                                                                           "W"
                                                                           " (%"
                                                                           "l"
                                                                           "u"
                                                                           ") %s: " fmt ""
                                                                           "\n",
                                    esp_log_timestamp(), "VARIABLE_ARGS");
                        }
                        else if (((ESP_LOG_ERROR) & ((1 << (3)) - 1)) == ESP_LOG_DEBUG)
                        {
                            esp_log((__extension__({ esp_log_config_t __esp_log_config; __esp_log_config.data = (ESP_LOG_DEBUG); __esp_log_config; })), "VARIABLE_ARGS", ""
                                                                           "D"
                                                                           " (%"
                                                                           "l"
                                                                           "u"
                                                                           ") %s: " fmt ""
                                                                           "\n",
                                    esp_log_timestamp(), "VARIABLE_ARGS");
                        }
                        else if (((ESP_LOG_ERROR) & ((1 << (3)) - 1)) == ESP_LOG_VERBOSE)
                        {
                            esp_log((__extension__({ esp_log_config_t __esp_log_config; __esp_log_config.data = (ESP_LOG_VERBOSE); __esp_log_config; })), "VARIABLE_ARGS", ""
                                                                           "V"
                                                                           " (%"
                                                                           "l"
                                                                           "u"
                                                                           ") %s: " fmt ""
                                                                           "\n",
                                    esp_log_timestamp(), "VARIABLE_ARGS");
                        }
                        else
                        {
                            esp_log((__extension__({ esp_log_config_t __esp_log_config; __esp_log_config.data = (ESP_LOG_INFO); __esp_log_config; })), "VARIABLE_ARGS", ""
                                                                           "I"
                                                                           " (%"
                                                                           "l"
                                                                           "u"
                                                                           ") %s: " fmt ""
                                                                           "\n",
                                    esp_log_timestamp(), "VARIABLE_ARGS");
                        }
                    } while (0);
                }
            } while (0);
        } while (0);
        bufRequired = 10;
    }
    char buf[1 + bufRequired];
    vsnprintf(buf, sizeof(buf), fmt, args2);
    __builtin_va_end(args1);
    __builtin_va_end(args2);
    __builtin_va_end(args);
}
#endif
