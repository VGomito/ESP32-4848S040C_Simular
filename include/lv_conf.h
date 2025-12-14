#pragma once

/* LVGL configuration for ESP32-S3 480x480 */

#define LV_COLOR_DEPTH        16
#define LV_COLOR_16_SWAP      0

#define LV_TICK_CUSTOM        1
#define LV_TICK_CUSTOM_INCLUDE "Arduino.h"
#define LV_TICK_CUSTOM_SYS_TIME_EXPR (millis())

#define LV_USE_LOG            0

/* IMPORTANT:
 * Use system heap (malloc/free). This avoids tiny LV_MEM_SIZE limitations
 * and lets ESP32 manage memory (incl. PSRAM when available).
 */
#define LV_MEM_CUSTOM         1
#define LV_MEM_CUSTOM_INCLUDE <stdlib.h>
#define LV_MEM_CUSTOM_ALLOC   malloc
#define LV_MEM_CUSTOM_FREE    free
#define LV_MEM_CUSTOM_REALLOC realloc

/* Needed for label zoom/transform rendering */
#define LV_DRAW_COMPLEX       1

/* --- Fonts --- */
#define LV_USE_FONT_COMPRESSED 1

#define LV_FONT_DEFAULT       &lv_font_montserrat_14

#define LV_FONT_MONTSERRAT_14  1
#define LV_FONT_MONTSERRAT_20  1
#define LV_FONT_MONTSERRAT_28  1
#define LV_FONT_MONTSERRAT_48  1

/* --- Text --- */
#define LV_TXT_ENC            LV_TXT_ENC_UTF8

/* --- Widgets used --- */
#define LV_USE_LABEL          1
#define LV_USE_BTN            1
#define LV_USE_CONT           1

/* --- Resolution --- */
#define LV_HOR_RES_MAX        480
#define LV_VER_RES_MAX        480
