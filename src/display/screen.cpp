#include "screen.h"
#include "config.h"
#include <Arduino_GFX_Library.h>

namespace Screen {

  static Arduino_DataBus *bus = new Arduino_ESP32SPI(LCD_DC, LCD_CS, LCD_SCLK, LCD_MOSI);
  static Arduino_GFX *gfx = new Arduino_ST7789(bus, LCD_RST, 1, true,
                                               172, 320, 34, 0, 34, 0);

  // Zones de l'écran (y de départ, hauteur)
  static const int GESTURE_Y = 45, GESTURE_H = 50;
  static const int LUX_Y     = 105, LUX_H   = 50;

  bool init() {
    if (!gfx->begin()) return false;
    pinMode(LCD_BL, OUTPUT);
    digitalWrite(LCD_BL, HIGH);

    gfx->fillScreen(RGB565_BLACK);
    gfx->setTextColor(RGB565_CYAN);
    gfx->setTextSize(2);
    gfx->setCursor(10, 10);
    gfx->print("Capteurs");
    gfx->drawFastHLine(0, 35, gfx->width(), RGB565_DARKGREY);
    return true;
  }

  // ---- Bloc gestes ----
  static void drawGesture(const SensorData& d) {
    static String prev = "";
    if (d.gestureName == "-" || d.gestureName == prev) return;  // pas de données ou pas de changement
    prev = d.gestureName;

    gfx->fillRect(0, GESTURE_Y, gfx->width(), GESTURE_H, RGB565_BLACK);
    gfx->setTextColor(RGB565_YELLOW, RGB565_BLACK);
    gfx->setTextSize(3);
    gfx->setCursor(10, GESTURE_Y + 12);
    gfx->print(d.gestureName);
  }

  // ---- Bloc luminosité ----
  static void drawLux(const SensorData& d) {
    static float prev = -2;
    if (d.lux < 0 || d.lux == prev) return;                       // pas de données ou pas de changement
    prev = d.lux;

    gfx->fillRect(0, LUX_Y, gfx->width(), LUX_H, RGB565_BLACK);
    gfx->setTextColor(RGB565_GREEN, RGB565_BLACK);
    gfx->setTextSize(3);
    gfx->setCursor(10, LUX_Y + 12);
    gfx->printf("%.0f lux", d.lux);
  }

  void draw(const SensorData& d) {
    drawGesture(d);
    drawLux(d);
  }

}