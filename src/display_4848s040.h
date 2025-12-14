#pragma once
#include <Arduino_GFX_Library.h>

extern Arduino_GFX *gfx;

inline void display_init()
{
  Arduino_ESP32RGBPanel *bus = new Arduino_ESP32RGBPanel(
      39, 48, 47,
      18, 17, 16, 21,
      11,12,13,14,0,
      8,20,3,46,9,10,
      4,5,6,7,15);

  gfx = new Arduino_ST7701_RGBPanel(
      bus,
      GFX_NOT_DEFINED,
      0,          // rotation 0..3
      true,       // IPS
      480, 480);

  gfx->begin(16000000);
  gfx->fillScreen(BLACK);

  // Підсвітка (за потреби змінити пін)
  const int LCD_BL = 38;
  pinMode(LCD_BL, OUTPUT);
  digitalWrite(LCD_BL, HIGH);
}