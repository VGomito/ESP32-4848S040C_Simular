#include "ui.h"
#include <Arduino.h>
#include <Arduino_GFX_Library.h>

#include <lvgl.h>
#include "fonts.h"

// ВАЖЛИВО: gfx визначений у main.cpp, тут робимо extern
extern Arduino_GFX *gfx;

// External fonts (generated .c files in src/)
extern const lv_font_t font_noto_36;
extern const lv_font_t font_noto_digits_72;

static void make_panel_like(lv_obj_t *obj)
{
    // прибираємо скрол/скролбари — саме вони дають вертикальні "полоси"
    lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
#if LVGL_VERSION_MAJOR >= 8
    lv_obj_set_scrollbar_mode(obj, LV_SCROLLBAR_MODE_OFF);
#endif
    lv_obj_set_style_border_width(obj, 0, 0);
    lv_obj_set_style_shadow_width(obj, 0, 0);
}

static lv_obj_t* make_tile(lv_obj_t *parent,
                           int x, int y, int w, int h,
                           lv_color_t bg, lv_color_t outline,
                           bool active)
{
    lv_obj_t *tile = lv_obj_create(parent);
    lv_obj_set_pos(tile, x, y);
    lv_obj_set_size(tile, w, h);
    make_panel_like(tile);

    lv_obj_set_style_bg_color(tile, bg, 0);
    lv_obj_set_style_bg_opa(tile, LV_OPA_COVER, 0);

    lv_obj_set_style_radius(tile, 16, 0);

    // Outline (зовнішній) замість border (внутрішній) — менше артефактів
    lv_obj_set_style_outline_width(tile, active ? 3 : 2, 0);
    lv_obj_set_style_outline_color(tile, outline, 0);
    lv_obj_set_style_outline_pad(tile, 0, 0);

    // padding
    lv_obj_set_style_pad_left(tile, 14, 0);
    lv_obj_set_style_pad_right(tile, 14, 0);
    lv_obj_set_style_pad_top(tile, 10, 0);
    lv_obj_set_style_pad_bottom(tile, 10, 0);

    return tile;
}

void drawFirstScreen480()
{
    // ---------- Base background (Arduino_GFX) ----------
    gfx->fillScreen(gfx->color565(206, 221, 229)); // #CEDDE5 (тоноване)

    lv_obj_t *scr = lv_scr_act();

    // LVGL поверх Arduino_GFX
    lv_obj_set_style_bg_opa(scr, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(scr, 0, 0);
    lv_obj_set_style_pad_all(scr, 0, 0);

    // ---------- Colors (тоновані) ----------
    const lv_color_t C_BAR    = lv_color_hex(0xBED1DE); // toned from #D4E9F7
    const lv_color_t C_ACTIVE = lv_color_hex(0x8ABC62); // toned from #9AD16D
    const lv_color_t C_GREY   = lv_color_hex(0xCACACA); // toned from #E1E1E1
    const lv_color_t C_OUT    = lv_color_hex(0xB8B8B8);

    // ---------- Layout ----------
    const int W = 480, H = 480;

    const int barH = 67;
    const int bottomBarH = 67;

    const int gapBarTiles = 8;
    const int gapCols = 10;
    const int gapRows = 10;

    const int leftX = 8;
    const int tileW = (W - leftX * 2 - gapCols) / 2; // 227
    const int rightX = leftX + tileW + gapCols;

    const int topY = barH + gapBarTiles + 3; // підняті плитки
    const int availableH = H - barH - bottomBarH - gapBarTiles * 2 - gapRows;
    const int tileH = availableH / 2;
    const int bottomY = topY + tileH + gapRows;

    // ---------- Top bar ----------
    lv_obj_t *top_bar = lv_obj_create(scr);
    lv_obj_set_pos(top_bar, 0, 0);
    lv_obj_set_size(top_bar, W, barH);
    make_panel_like(top_bar);
    lv_obj_set_style_bg_color(top_bar, C_BAR, 0);
    lv_obj_set_style_bg_opa(top_bar, LV_OPA_COVER, 0);

    lv_obj_t *lbl_day = lv_label_create(top_bar);
    lv_label_set_text(lbl_day, "СУБОТА");
    lv_obj_set_style_text_font(lbl_day, &font_noto_36, 0);
    lv_obj_set_style_text_color(lbl_day, lv_color_hex(0x000000), 0);
    lv_obj_align(lbl_day, LV_ALIGN_LEFT_MID, -4, 0); // було 6, стало -4 (вліво на 10)

    lv_obj_t *lbl_temp = lv_label_create(top_bar);
    lv_label_set_text(lbl_temp, "+12,2°C");
    lv_obj_set_style_text_font(lbl_temp, &font_noto_36, 0);
    lv_obj_set_style_text_color(lbl_temp, lv_color_hex(0x000000), 0);
    lv_obj_align(lbl_temp, LV_ALIGN_CENTER, 10, 0); // як було

    lv_obj_t *lbl_time = lv_label_create(top_bar);
    lv_label_set_text(lbl_time, "15:25");
    lv_obj_set_style_text_font(lbl_time, &font_noto_36, 0);
    lv_obj_set_style_text_color(lbl_time, lv_color_hex(0x000000), 0);
    lv_obj_align(lbl_time, LV_ALIGN_RIGHT_MID, -6, 0);

    // ---------- Tiles ----------
    lv_obj_t *t1 = make_tile(scr, leftX - 2, topY, tileW, tileH, C_ACTIVE, C_OUT, true);

    lv_obj_t *t1_min = lv_label_create(t1);
    lv_label_set_text(t1_min, "40");
    lv_obj_set_style_text_font(t1_min, &font_noto_36, 0);   // було montserrat_28
    lv_obj_align(t1_min, LV_ALIGN_TOP_LEFT, -2, -2);

    lv_obj_t *t1_max = lv_label_create(t1);
    lv_label_set_text(t1_max, "50");
    lv_obj_set_style_text_font(t1_max, &font_noto_36, 0);   // було montserrat_28
    lv_obj_align(t1_max, LV_ALIGN_TOP_RIGHT, 2, -2);

    lv_obj_t *t1_val = lv_label_create(t1);
    lv_label_set_text(t1_val, "48");
    lv_obj_set_style_text_font(t1_val, &font_noto_digits_72, 0);
    lv_obj_align(t1_val, LV_ALIGN_CENTER, 0, -6);

    lv_obj_t *t1_name = lv_label_create(t1);
    lv_label_set_text(t1_name, "радіатори");
    lv_obj_set_style_text_font(t1_name, &font_noto_36, 0);
    lv_obj_align(t1_name, LV_ALIGN_BOTTOM_MID, 0, 3);

    lv_obj_t *t2 = make_tile(scr, rightX, topY, tileW, tileH, C_GREY, C_OUT, false);

    lv_obj_t *t2_min = lv_label_create(t2);
    lv_label_set_text(t2_min, "35");
    lv_obj_set_style_text_font(t2_min, &font_noto_36, 0);   // було montserrat_28
    lv_obj_align(t2_min, LV_ALIGN_TOP_LEFT, -2, -2);

    lv_obj_t *t2_max = lv_label_create(t2);
    lv_label_set_text(t2_max, "40");
    lv_obj_set_style_text_font(t2_max, &font_noto_36, 0);   // було montserrat_28
    lv_obj_align(t2_max, LV_ALIGN_TOP_RIGHT, 2, -2);

    lv_obj_t *t2_val = lv_label_create(t2);
    lv_label_set_text(t2_val, "38");
    lv_obj_set_style_text_font(t2_val, &font_noto_digits_72, 0);
    lv_obj_align(t2_val, LV_ALIGN_CENTER, 0, -6);

    lv_obj_t *t2_name = lv_label_create(t2);
    lv_label_set_text(t2_name, "т.підлога");
    lv_obj_set_style_text_font(t2_name, &font_noto_36, 0);
    lv_obj_align(t2_name, LV_ALIGN_BOTTOM_MID, 0, 3);

    lv_obj_t *t3 = make_tile(scr, leftX - 2, bottomY, tileW, tileH, C_GREY, C_OUT, false);

    lv_obj_t *t3_min = lv_label_create(t3);
    lv_label_set_text(t3_min, "50");
    lv_obj_set_style_text_font(t3_min, &font_noto_36, 0);   // було montserrat_28
    lv_obj_align(t3_min, LV_ALIGN_TOP_LEFT, -2, -2);

    lv_obj_t *t3_max = lv_label_create(t3);
    lv_label_set_text(t3_max, "60");
    lv_obj_set_style_text_font(t3_max, &font_noto_36, 0);   // було montserrat_28
    lv_obj_align(t3_max, LV_ALIGN_TOP_RIGHT, 2, -2);

    lv_obj_t *t3_val = lv_label_create(t3);
    lv_label_set_text(t3_val, "58");
    lv_obj_set_style_text_font(t3_val, &font_noto_digits_72, 0);
    lv_obj_align(t3_val, LV_ALIGN_CENTER, 0, -6);

    lv_obj_t *t3_name = lv_label_create(t3);
    lv_label_set_text(t3_name, "бойлер");
    lv_obj_set_style_text_font(t3_name, &font_noto_36, 0);
    lv_obj_align(t3_name, LV_ALIGN_BOTTOM_MID, 0, 3);

    lv_obj_t *t4 = make_tile(scr, rightX, bottomY, tileW, tileH, C_GREY, C_OUT, false);

    lv_obj_t *t4_min = lv_label_create(t4);
    lv_label_set_text(t4_min, "60");
    lv_obj_set_style_text_font(t4_min, &font_noto_36, 0);   // було montserrat_28
    lv_obj_align(t4_min, LV_ALIGN_TOP_LEFT, -2, -2);

    lv_obj_t *t4_max = lv_label_create(t4);
    lv_label_set_text(t4_max, "70");
    lv_obj_set_style_text_font(t4_max, &font_noto_36, 0);   // було montserrat_28
    lv_obj_align(t4_max, LV_ALIGN_TOP_RIGHT, 2, -2);

    lv_obj_t *t4_val = lv_label_create(t4);
    lv_label_set_text(t4_val, "65");
    lv_obj_set_style_text_font(t4_val, &font_noto_digits_72, 0);
    lv_obj_align(t4_val, LV_ALIGN_CENTER, 0, -6);

    lv_obj_t *t4_name = lv_label_create(t4);
    lv_label_set_text(t4_name, "ттк");
    lv_obj_set_style_text_font(t4_name, &font_noto_36, 0);
    lv_obj_align(t4_name, LV_ALIGN_BOTTOM_MID, 0, 3);

    // ---------- Bottom bar ----------
    lv_obj_t *bottom_bar = lv_obj_create(scr);
    lv_obj_set_pos(bottom_bar, 0, H - bottomBarH);
    lv_obj_set_size(bottom_bar, W, bottomBarH);
    make_panel_like(bottom_bar);
    lv_obj_set_style_bg_color(bottom_bar, C_BAR, 0);
    lv_obj_set_style_bg_opa(bottom_bar, LV_OPA_COVER, 0);

    lv_obj_t *lbl_boiler = lv_label_create(bottom_bar);
    lv_label_set_text(lbl_boiler, "котел 58°C");
    lv_obj_set_style_text_font(lbl_boiler, &font_noto_36, 0);
    lv_obj_set_style_text_color(lbl_boiler, lv_color_hex(0x000000), 0);
    lv_obj_align(lbl_boiler, LV_ALIGN_LEFT_MID, -4, 0); // було 6, стало -4 (вліво на 10)

    lv_obj_t *lbl_press = lv_label_create(bottom_bar);
    lv_label_set_text(lbl_press, "1,2 bar");
    lv_obj_set_style_text_font(lbl_press, &font_noto_36, 0);
    lv_obj_set_style_text_color(lbl_press, lv_color_hex(0x000000), 0);
    lv_obj_align(lbl_press, LV_ALIGN_CENTER, 30, 0); // було 20, стало 30 (вправо на 10)

    lv_obj_t *lbl_daypart = lv_label_create(bottom_bar);
    lv_label_set_text(lbl_daypart, "ДЕНЬ");
    lv_obj_set_style_text_font(lbl_daypart, &font_noto_36, 0);
    lv_obj_set_style_text_color(lbl_daypart, lv_color_hex(0x000000), 0);
    lv_obj_align(lbl_daypart, LV_ALIGN_RIGHT_MID, -2 + 10, 0); // як було

    lv_refr_now(NULL);
}
