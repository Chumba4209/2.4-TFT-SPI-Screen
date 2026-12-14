
#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>


// TFT PIN CONFIGURATION

#define TFT_CS    7
#define TFT_DC    2
#define TFT_RST  -1

#define TFT_MOSI  6
#define TFT_MISO  5
#define TFT_SCK   4

// Touchscreen pins
#define TOUCH_CS  0
#define TOUCH_IRQ 1

Adafruit_ILI9341 tft(&SPI, TFT_DC, TFT_CS, TFT_RST);


// DISPLAY TEST

void testColors() {
    uint16_t colors[] = {
        ILI9341_RED,
        ILI9341_GREEN,
        ILI9341_BLUE,
        ILI9341_WHITE,
        ILI9341_BLACK
    };

    const char* names[] = {
        "RED", "GREEN", "BLUE", "WHITE", "BLACK"
    };

    for (int i = 0; i < 5; i++) {
        Serial.print("Testing color: ");
        Serial.println(names[i]);

        tft.fillScreen(colors[i]);
        delay(1000);
    }
}

void testGraphics() {
    tft.fillScreen(ILI9341_BLACK);

    tft.setTextColor(ILI9341_WHITE);
    tft.setTextSize(3);
    tft.setCursor(20, 20);
    tft.println("TFT TEST");

    tft.setTextSize(2);
    tft.setTextColor(ILI9341_CYAN);
    tft.setCursor(20, 60);
    tft.println("ESP32-C3 Mini");

    tft.setTextColor(ILI9341_GREEN);
    tft.setCursor(20, 90);
    tft.println("Display Working!");

    tft.drawFastHLine(20, 120, 280, ILI9341_WHITE);

    tft.fillRect(20, 145, 80, 60, ILI9341_RED);
    tft.fillCircle(160, 175, 30, ILI9341_GREEN);
    tft.fillTriangle(
        220, 205,
        260, 145,
        300, 205,
        ILI9341_BLUE
    );
}


// SETUP

void setup() {
    Serial.begin(115200);
    delay(1000);

    Serial.println("Starting TFT display test...");

    // Disable touchscreen during display test
    pinMode(TOUCH_CS, OUTPUT);
    digitalWrite(TOUCH_CS, HIGH);

    pinMode(TFT_CS, OUTPUT);
    digitalWrite(TFT_CS, HIGH);

    // Initialize custom SPI pins
    SPI.begin(TFT_SCK, TFT_MISO, TFT_MOSI, TFT_CS);

    // Initialize display at 10 MHz
    tft.begin(10000000);
    tft.setRotation(1);

    Serial.println("TFT initialization complete");

    Serial.print("Display width: ");
    Serial.println(tft.width());

    Serial.print("Display height: ");
    Serial.println(tft.height());

    testColors();
    testGraphics();

    Serial.println("Display test completed.");
}


// LOOP

void loop() {
    delay(1000);
}
