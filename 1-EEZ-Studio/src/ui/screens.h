#ifndef EEZ_LVGL_UI_SCREENS_H
#define EEZ_LVGL_UI_SCREENS_H

#include <lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

// Screens

enum ScreensEnum {
    _SCREEN_ID_FIRST = 1,
    SCREEN_ID_SCREEN_CONNECTION = 1,
    SCREEN_ID_SCREEN_CLOCK_MODE = 2,
    SCREEN_ID_SCREEN_MEME_MODE = 3,
    _SCREEN_ID_LAST = 3
};

typedef struct _objects_t {
    lv_obj_t *screen_connection;
    lv_obj_t *screen_clock_mode;
    lv_obj_t *screen_meme_mode;
    lv_obj_t *text_connect;
    lv_obj_t *animation_img_nyan_cat;
    lv_obj_t *btn_skip;
    lv_obj_t *img_num_pos1;
    lv_obj_t *img_num_pos2;
    lv_obj_t *img_num_pos3;
    lv_obj_t *img_num_pos4;
    lv_obj_t *img_colon;
    lv_obj_t *img_icon_clock_mode;
    lv_obj_t *btn_left;
    lv_obj_t *btn_right;
    lv_obj_t *box_indicator;
    lv_obj_t *img_icon;
    lv_obj_t *btn_meme_left;
    lv_obj_t *btn_meme_right;
    lv_obj_t *animation_img_meme_1;
    lv_obj_t *animation_img_meme_2;
} objects_t;

extern objects_t objects;

void create_screen_screen_connection();
void tick_screen_screen_connection();

void create_screen_screen_clock_mode();
void tick_screen_screen_clock_mode();

void create_screen_screen_meme_mode();
void tick_screen_screen_meme_mode();

void tick_screen_by_id(enum ScreensEnum screenId);
void tick_screen(int screen_index);

void create_screens();

#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_SCREENS_H*/