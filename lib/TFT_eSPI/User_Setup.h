#pragma once

// --- INFORMATION ---
#define USER_SETUP_INFO "ESP32 - adapted for ST7701S parallel display + GT911 touch (HomeDing / CSV)"

// --- DRIVER ---
#define ST7701_DRIVER
#define TFT_WIDTH  480
#define TFT_HEIGHT 480

// --- OFFSETS ---
#define TFT_OFFSET_X 0
#define TFT_OFFSET_Y 0

// --- NOTE ---
// This module uses a 16-bit parallel RGB interface (DE/HSYNC/VSYNC/PCLK) and GT911 touch over I2C.
// The mapping below is taken from the board documentation and HomeDing page for ESP32-4848S040.

// --- BACKLIGHT ---
#define TFT_BL    38
#define TFT_BACKLIGHT_ON HIGH

// --- Parallel / control pins (HomeDing / CSV mapping) ---
#define TFT_PCLK_PIN 21
#define TFT_HSYNC_PIN 16
#define TFT_VSYNC_PIN 17
#define TFT_DE_PIN 18
#define TFT_CS_PIN 39

// --- 16-bit data bus mapping (RGB565 -> D15..D0)
// Mapping follows HomeDing Arduino_ESP32RGBPanel ordering (R0..R4, G0..G5, B0..B4)
// R0..R4: 4,5,6,7,15
// G0..G5: 8,20,3,46,9,10
// B0..B4: 11,12,13,14,0
// RGB565 bit assignment: D15..D11 = R4..R0, D10..D5 = G5..G0, D4..D0 = B4..B0

#define TFT_D15 15
#define TFT_D14 7
#define TFT_D13 6
#define TFT_D12 5
#define TFT_D11 4

#define TFT_D10 10
#define TFT_D9  9
#define TFT_D8  46
#define TFT_D7  3
#define TFT_D6  20
#define TFT_D5  8

#define TFT_D4  0
#define TFT_D3  14
#define TFT_D2  13
#define TFT_D1  12
#define TFT_D0  11

// --- TOUCH (GT911 over I2C) ---
#define TOUCH_SCL 45
#define TOUCH_SDA 19
// Reset / IRQ are not connected on this board (per HomeDing), but define if present
// #define TOUCH_IRQ <pin>

// GT911 typical I2C address (confirm hardware): 0x5D
// #define GT911_I2C_ADDRESS 0x5D

// --- PCLK / timing hint ---
// Preferred PCLK frequency (set in panel init / driver). HomeDing uses ~12MHz.
// PCLK ~ 12000000

// --- Fonts ---
#define LOAD_GLCD
#define LOAD_GFXFF
#define SMOOTH_FONT

// --- SPI SPEED ---
#define SPI_FREQUENCY        40000000
#define SPI_READ_FREQUENCY   20000000

// --- Deprecated touch settings removed (XPT2046) ---

// Reminder: ensure the TFT_eSPI library version supports 16-bit parallel ST7701 driver.
// If TFT_eSPI cannot initialize this panel, consider using Arduino_GFX / LovyanGFX with the
// provided panel init sequence from HomeDing examples.
