#include <string.h>

#include "screens.h"
#include "images.h"
#include "fonts.h"
#include "actions.h"
#include "vars.h"
#include "styles.h"
#include "ui.h"

#include <string.h>

objects_t objects;

//
// Event handlers
//

lv_obj_t *tick_value_change_obj;

//
// Screens
//

void create_screen_screen_connection() {
    lv_obj_t *obj = lv_obj_create(0);
    objects.screen_connection = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 480, 272);
    lv_obj_set_style_bg_color(obj, lv_color_hex(0xff000000), LV_PART_MAIN | LV_STATE_DEFAULT);
    {
        lv_obj_t *parent_obj = obj;
        {
            // textConnect
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.text_connect = obj;
            lv_obj_set_pos(obj, 172, 205);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff000000), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &lv_font_montserrat_20, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "Connecting...");
        }
        {
            // animationImgNyanCat
            lv_obj_t *obj = lv_animimg_create(parent_obj);
            objects.animation_img_nyan_cat = obj;
            lv_obj_set_pos(obj, 165, 50);
            lv_obj_set_size(obj, 150, 150);
            static const lv_image_dsc_t *images[9] = {
                &img_frame_000,
                &img_frame_001,
                &img_frame_002,
                &img_frame_003,
                &img_frame_004,
                &img_frame_005,
                &img_frame_006,
                &img_frame_007,
                &img_frame_008,
            };
            lv_animimg_set_src(obj, (const void **)images, 9);
            lv_animimg_set_duration(obj, 1000);
            lv_animimg_set_repeat_count(obj, LV_ANIM_REPEAT_INFINITE);
            lv_animimg_start(obj);
        }
        {
            // btnSkip
            lv_obj_t *obj = lv_imagebutton_create(parent_obj);
            objects.btn_skip = obj;
            lv_obj_set_pos(obj, 435, 227);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, 40);
            lv_imagebutton_set_src(obj, LV_IMAGEBUTTON_STATE_RELEASED, NULL, &img_img_skip, NULL);
            lv_imagebutton_set_src(obj, LV_IMAGEBUTTON_STATE_PRESSED, NULL, &img_img_skip, NULL);
            lv_obj_add_event_cb(obj, action_btn_skip_event_callback, LV_EVENT_PRESSED, (void *)0);
        }
    }
    
    tick_screen_screen_connection();
}

void tick_screen_screen_connection() {
}

void create_screen_screen_clock_mode() {
    lv_obj_t *obj = lv_obj_create(0);
    objects.screen_clock_mode = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 480, 272);
    lv_obj_set_style_bg_color(obj, lv_color_hex(0xff000000), LV_PART_MAIN | LV_STATE_DEFAULT);
    {
        lv_obj_t *parent_obj = obj;
        {
            // imgNumPos1
            lv_obj_t *obj = lv_image_create(parent_obj);
            objects.img_num_pos1 = obj;
            lv_obj_set_pos(obj, 17, 61);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_image_set_src(obj, &img_img_num0);
        }
        {
            // imgNumPos2
            lv_obj_t *obj = lv_image_create(parent_obj);
            objects.img_num_pos2 = obj;
            lv_obj_set_pos(obj, 120, 61);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_image_set_src(obj, &img_img_num1);
        }
        {
            // imgNumPos3
            lv_obj_t *obj = lv_image_create(parent_obj);
            objects.img_num_pos3 = obj;
            lv_obj_set_pos(obj, 260, 61);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_image_set_src(obj, &img_img_num4);
        }
        {
            // imgNumPos4
            lv_obj_t *obj = lv_image_create(parent_obj);
            objects.img_num_pos4 = obj;
            lv_obj_set_pos(obj, 363, 61);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_image_set_src(obj, &img_img_num3);
        }
        {
            // imgColon
            lv_obj_t *obj = lv_image_create(parent_obj);
            objects.img_colon = obj;
            lv_obj_set_pos(obj, 220, 61);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_image_set_src(obj, &img_img_colon);
        }
        {
            // imgIconClockMode
            lv_obj_t *obj = lv_image_create(parent_obj);
            objects.img_icon_clock_mode = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_image_set_src(obj, &img_clock_100px);
        }
        {
            // btnLeft
            lv_obj_t *obj = lv_imagebutton_create(parent_obj);
            objects.btn_left = obj;
            lv_obj_set_pos(obj, 0, 222);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, 50);
            lv_imagebutton_set_src(obj, LV_IMAGEBUTTON_STATE_RELEASED, NULL, &img_left_100px, NULL);
            lv_imagebutton_set_src(obj, LV_IMAGEBUTTON_STATE_PRESSED, NULL, &img_left_100px, NULL);
            lv_obj_add_event_cb(obj, action_btn_left_event_callback, LV_EVENT_PRESSED, (void *)0);
        }
        {
            // btnRight
            lv_obj_t *obj = lv_imagebutton_create(parent_obj);
            objects.btn_right = obj;
            lv_obj_set_pos(obj, 430, 222);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, 50);
            lv_imagebutton_set_src(obj, LV_IMAGEBUTTON_STATE_RELEASED, NULL, &img_right_100px, NULL);
            lv_imagebutton_set_src(obj, LV_IMAGEBUTTON_STATE_PRESSED, NULL, &img_right_100px, NULL);
            lv_obj_add_event_cb(obj, action_btn_right_event_callback, LV_EVENT_PRESSED, (void *)0);
        }
        {
            // boxIndicator
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.box_indicator = obj;
            lv_obj_set_pos(obj, 17, 213);
            lv_obj_set_size(obj, 203, 9);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_HIDDEN);
        }
    }
    
    tick_screen_screen_clock_mode();
}

void tick_screen_screen_clock_mode() {
}

void create_screen_screen_meme_mode() {
    lv_obj_t *obj = lv_obj_create(0);
    objects.screen_meme_mode = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 480, 272);
    lv_obj_set_style_bg_color(obj, lv_color_hex(0xff000000), LV_PART_MAIN | LV_STATE_DEFAULT);
    {
        lv_obj_t *parent_obj = obj;
        {
            // imgIcon
            lv_obj_t *obj = lv_image_create(parent_obj);
            objects.img_icon = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_image_set_src(obj, &img_angry_face_meme_100px);
        }
        {
            // btnMemeLeft
            lv_obj_t *obj = lv_imagebutton_create(parent_obj);
            objects.btn_meme_left = obj;
            lv_obj_set_pos(obj, 0, 222);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, 50);
            lv_imagebutton_set_src(obj, LV_IMAGEBUTTON_STATE_RELEASED, NULL, &img_left_100px, NULL);
            lv_imagebutton_set_src(obj, LV_IMAGEBUTTON_STATE_PRESSED, NULL, &img_left_100px, NULL);
            lv_obj_add_event_cb(obj, action_btn_left_event_callback, LV_EVENT_PRESSED, (void *)0);
        }
        {
            // btnMemeRight
            lv_obj_t *obj = lv_imagebutton_create(parent_obj);
            objects.btn_meme_right = obj;
            lv_obj_set_pos(obj, 430, 222);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, 50);
            lv_imagebutton_set_src(obj, LV_IMAGEBUTTON_STATE_RELEASED, NULL, &img_right_100px, NULL);
            lv_imagebutton_set_src(obj, LV_IMAGEBUTTON_STATE_PRESSED, NULL, &img_right_100px, NULL);
            lv_obj_add_event_cb(obj, action_btn_right_event_callback, LV_EVENT_PRESSED, (void *)0);
        }
        {
            // animationImgMeme_1
            lv_obj_t *obj = lv_animimg_create(parent_obj);
            objects.animation_img_meme_1 = obj;
            lv_obj_set_pos(obj, 40, 50);
            lv_obj_set_size(obj, 200, 183);
            static const lv_image_dsc_t *images[10] = {
                &img_evernight_000,
                &img_evernight_001,
                &img_evernight_002,
                &img_evernight_003,
                &img_evernight_004,
                &img_evernight_005,
                &img_evernight_006,
                &img_evernight_007,
                &img_evernight_008,
                &img_evernight_009,
            };
            lv_animimg_set_src(obj, (const void **)images, 10);
            lv_animimg_set_duration(obj, 1000);
            lv_animimg_set_repeat_count(obj, LV_ANIM_REPEAT_INFINITE);
            lv_animimg_start(obj);
        }
        {
            // animationImgMeme_2
            lv_obj_t *obj = lv_animimg_create(parent_obj);
            objects.animation_img_meme_2 = obj;
            lv_obj_set_pos(obj, 240, 50);
            lv_obj_set_size(obj, 200, 183);
            static const lv_image_dsc_t *images[10] = {
                &img_evernight_000,
                &img_evernight_001,
                &img_evernight_002,
                &img_evernight_003,
                &img_evernight_004,
                &img_evernight_005,
                &img_evernight_006,
                &img_evernight_007,
                &img_evernight_008,
                &img_evernight_009,
            };
            lv_animimg_set_src(obj, (const void **)images, 10);
            lv_animimg_set_duration(obj, 1000);
            lv_animimg_set_repeat_count(obj, LV_ANIM_REPEAT_INFINITE);
            lv_animimg_start(obj);
        }
    }
    
    tick_screen_screen_meme_mode();
}

void tick_screen_screen_meme_mode() {
}

typedef void (*tick_screen_func_t)();
tick_screen_func_t tick_screen_funcs[] = {
    tick_screen_screen_connection,
    tick_screen_screen_clock_mode,
    tick_screen_screen_meme_mode,
};
void tick_screen(int screen_index) {
    tick_screen_funcs[screen_index]();
}
void tick_screen_by_id(enum ScreensEnum screenId) {
    tick_screen_funcs[screenId - 1]();
}

//
// Fonts
//

ext_font_desc_t fonts[] = {
#if LV_FONT_MONTSERRAT_8
    { "MONTSERRAT_8", &lv_font_montserrat_8 },
#endif
#if LV_FONT_MONTSERRAT_10
    { "MONTSERRAT_10", &lv_font_montserrat_10 },
#endif
#if LV_FONT_MONTSERRAT_12
    { "MONTSERRAT_12", &lv_font_montserrat_12 },
#endif
#if LV_FONT_MONTSERRAT_14
    { "MONTSERRAT_14", &lv_font_montserrat_14 },
#endif
#if LV_FONT_MONTSERRAT_16
    { "MONTSERRAT_16", &lv_font_montserrat_16 },
#endif
#if LV_FONT_MONTSERRAT_18
    { "MONTSERRAT_18", &lv_font_montserrat_18 },
#endif
#if LV_FONT_MONTSERRAT_20
    { "MONTSERRAT_20", &lv_font_montserrat_20 },
#endif
#if LV_FONT_MONTSERRAT_22
    { "MONTSERRAT_22", &lv_font_montserrat_22 },
#endif
#if LV_FONT_MONTSERRAT_24
    { "MONTSERRAT_24", &lv_font_montserrat_24 },
#endif
#if LV_FONT_MONTSERRAT_26
    { "MONTSERRAT_26", &lv_font_montserrat_26 },
#endif
#if LV_FONT_MONTSERRAT_28
    { "MONTSERRAT_28", &lv_font_montserrat_28 },
#endif
#if LV_FONT_MONTSERRAT_30
    { "MONTSERRAT_30", &lv_font_montserrat_30 },
#endif
#if LV_FONT_MONTSERRAT_32
    { "MONTSERRAT_32", &lv_font_montserrat_32 },
#endif
#if LV_FONT_MONTSERRAT_34
    { "MONTSERRAT_34", &lv_font_montserrat_34 },
#endif
#if LV_FONT_MONTSERRAT_36
    { "MONTSERRAT_36", &lv_font_montserrat_36 },
#endif
#if LV_FONT_MONTSERRAT_38
    { "MONTSERRAT_38", &lv_font_montserrat_38 },
#endif
#if LV_FONT_MONTSERRAT_40
    { "MONTSERRAT_40", &lv_font_montserrat_40 },
#endif
#if LV_FONT_MONTSERRAT_42
    { "MONTSERRAT_42", &lv_font_montserrat_42 },
#endif
#if LV_FONT_MONTSERRAT_44
    { "MONTSERRAT_44", &lv_font_montserrat_44 },
#endif
#if LV_FONT_MONTSERRAT_46
    { "MONTSERRAT_46", &lv_font_montserrat_46 },
#endif
#if LV_FONT_MONTSERRAT_48
    { "MONTSERRAT_48", &lv_font_montserrat_48 },
#endif
};

//
// Color themes
//

uint32_t active_theme_index = 0;

//
//
//

void create_screens() {

// Set default LVGL theme
    lv_display_t *dispp = lv_display_get_default();
    lv_theme_t *theme = lv_theme_default_init(dispp, lv_palette_main(LV_PALETTE_BLUE), lv_palette_main(LV_PALETTE_RED), false, LV_FONT_DEFAULT);
    lv_display_set_theme(dispp, theme);
    
    // Initialize screens
    // Create screens
    create_screen_screen_connection();
    create_screen_screen_clock_mode();
    create_screen_screen_meme_mode();
}