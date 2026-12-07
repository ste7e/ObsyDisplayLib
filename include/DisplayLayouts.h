// The abstraction of the panel hardware
DisplayPanel displayPanel(OLED_PIN_NUM_SDA, OLED_PIN_NUM_SCL);

// labels common to most pages
DisplayLabel roofStatusLabel(0, 0, 0, 0, LV_ALIGN_TOP_RIGHT, false);
DisplayLabel rainStatusLabel(0, 0, 128, 0);
DisplayLabel lightsOnLabel(0, 50, 72, 0);
DisplayLabel timeLabel(0, 0, 0, 0, LV_ALIGN_BOTTOM_RIGHT, false);

// Sleep countdown display
DisplayLabel sleepLabel(0, 30, 128, 30, LV_ALIGN_TOP_LEFT, false);
DisplayPage sleepWarningDisplay(OLED_ROTATION, {&sleepLabel}); // Sleep warning page with sleepLabel

// Page 1 labels - status marquee
DisplayLabel statusLabel(0, 30, 0, 0); // Label 0: x=0, y=30, scrolling

// Page 2 labels - rain report
DisplayLabel rainReportLabel(0, 30, 0, 0); // Label 0: x=0, y=30, scrolling

// The collection of pages to be shown in rotation
DisplayPage* displayPage[] {
    new DisplayPage(OLED_ROTATION, {&statusLabel, &roofStatusLabel, &rainStatusLabel, &lightsOnLabel, &timeLabel}),
    new DisplayPage(OLED_ROTATION, {&rainReportLabel, &roofStatusLabel, &rainStatusLabel, &lightsOnLabel, &timeLabel})
};

