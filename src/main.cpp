#include <Arduino.h>
#include <lvgl.h>

#include "display_4848s040.h"
#include "ui.h"
#include "fonts.h"

Arduino_GFX *gfx = nullptr;

/* ================= LVGL ================= */

static lv_disp_draw_buf_t draw_buf;
static lv_color_t *buf1;
static lv_disp_drv_t disp_drv;

void lvgl_flush_cb(lv_disp_drv_t *disp, const lv_area_t *area, lv_color_t *color_p)
{
    uint32_t w = area->x2 - area->x1 + 1;
    uint32_t h = area->y2 - area->y1 + 1;

    Arduino_ST7701_RGBPanel *panel =
        static_cast<Arduino_ST7701_RGBPanel *>(gfx);

    panel->draw16bitRGBBitmap(
        area->x1,
        area->y1,
        (uint16_t *)color_p,
        w,
        h
    );

    lv_disp_flush_ready(disp);
}

void setup_lvgl()
{
    lv_init();

    buf1 = (lv_color_t *)malloc(sizeof(lv_color_t) * 480 * 40);
    lv_disp_draw_buf_init(&draw_buf, buf1, NULL, 480 * 40);

    lv_disp_drv_init(&disp_drv);
    disp_drv.hor_res = 480;
    disp_drv.ver_res = 480;
    disp_drv.flush_cb = lvgl_flush_cb;
    disp_drv.draw_buf = &draw_buf;

    lv_disp_drv_register(&disp_drv);

    Serial.println("LVGL: display driver registered");
}

void setup()
{
    Serial.begin(115200);
    delay(300);

    Serial.println("BOOT: app started");

    display_init();
    setup_lvgl();

    drawFirstScreen480();

    Serial.println("UI: drawn");
}

void loop()
{
    lv_timer_handler();
    delay(5);
}
