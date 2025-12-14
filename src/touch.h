#pragma once

#include <Wire.h>
#include "Touch_GT911.h"   // локальний файл з архіву
#include <Arduino_GFX_Library.h>

// Піни GT911 (ESP32-S3)
#define TOUCH_GT911_SCL 45
#define TOUCH_GT911_SDA 19
#define TOUCH_GT911_INT -1
#define TOUCH_GT911_RST -1

// Ротація сенсора
#define TOUCH_GT911_ROTATION ROTATION_NORMAL

// Картування координат під панель 480x480
#define TOUCH_MAP_X1 480
#define TOUCH_MAP_X2 0
#define TOUCH_MAP_Y1 480
#define TOUCH_MAP_Y2 0

// Глобальний дисплей
extern Arduino_GFX *gfx;

// Останні координати
static int touch_last_x = 0;
static int touch_last_y = 0;

// Об’єкт тач-контролера
static Touch_GT911 ts(
    TOUCH_GT911_SDA,
    TOUCH_GT911_SCL,
    TOUCH_GT911_INT,
    TOUCH_GT911_RST,
    (TOUCH_MAP_X1 > TOUCH_MAP_X2 ? TOUCH_MAP_X1 : TOUCH_MAP_X2),
    (TOUCH_MAP_Y1 > TOUCH_MAP_Y2 ? TOUCH_MAP_Y1 : TOUCH_MAP_Y2));

inline void touch_init()
{
  Wire.begin(TOUCH_GT911_SDA, TOUCH_GT911_SCL);
  ts.begin();
  ts.setRotation(TOUCH_GT911_ROTATION);
}

inline bool touch_has_signal()
{
  // GT911 читається по I2C завжди
  return true;
}

inline bool touch_touched()
{
  ts.read();
  if (ts.isTouched && ts.points_num > 0)
  {
    const auto &p = ts.points[0];
    // Перемапити у координати екрану з урахуванням напрямків
    touch_last_x = map(p.x, TOUCH_MAP_X1, TOUCH_MAP_X2, 0, gfx->width() - 1);
    touch_last_y = map(p.y, TOUCH_MAP_Y1, TOUCH_MAP_Y2, 0, gfx->height() - 1);
    return true;
  }
  return false;
}

inline bool touch_released()
{
  // Для простих обробок достатньо true
  return true;
}

// Допоміжний доступ до останніх координат
inline int touch_get_x() { return touch_last_x; }
inline int touch_get_y() { return touch_last_y; }