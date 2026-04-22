#ifndef EEZ_LVGL_UI_IMAGES_H
#define EEZ_LVGL_UI_IMAGES_H

#include <lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

extern const lv_img_dsc_t img_img_num0;
extern const lv_img_dsc_t img_img_num1;
extern const lv_img_dsc_t img_img_num2;
extern const lv_img_dsc_t img_img_num3;
extern const lv_img_dsc_t img_img_num4;
extern const lv_img_dsc_t img_img_num5;
extern const lv_img_dsc_t img_img_num6;
extern const lv_img_dsc_t img_img_num7;
extern const lv_img_dsc_t img_img_num8;
extern const lv_img_dsc_t img_img_num9;
extern const lv_img_dsc_t img_img_colon;
extern const lv_img_dsc_t img_frame_000;
extern const lv_img_dsc_t img_frame_001;
extern const lv_img_dsc_t img_frame_002;
extern const lv_img_dsc_t img_frame_003;
extern const lv_img_dsc_t img_frame_004;
extern const lv_img_dsc_t img_frame_005;
extern const lv_img_dsc_t img_frame_006;
extern const lv_img_dsc_t img_frame_007;
extern const lv_img_dsc_t img_frame_008;
extern const lv_img_dsc_t img_angry_face_meme_100px;
extern const lv_img_dsc_t img_clock_100px;
extern const lv_img_dsc_t img_countdown_96px;
extern const lv_img_dsc_t img_stopwatch_100px;
extern const lv_img_dsc_t img_evernight_000;
extern const lv_img_dsc_t img_evernight_001;
extern const lv_img_dsc_t img_evernight_002;
extern const lv_img_dsc_t img_evernight_003;
extern const lv_img_dsc_t img_evernight_004;
extern const lv_img_dsc_t img_evernight_005;
extern const lv_img_dsc_t img_evernight_006;
extern const lv_img_dsc_t img_evernight_007;
extern const lv_img_dsc_t img_evernight_008;
extern const lv_img_dsc_t img_evernight_009;
extern const lv_img_dsc_t img_img_skip;
extern const lv_img_dsc_t img_left_100px;
extern const lv_img_dsc_t img_right_100px;

#ifndef EXT_IMG_DESC_T
#define EXT_IMG_DESC_T
typedef struct _ext_img_desc_t {
    const char *name;
    const lv_img_dsc_t *img_dsc;
} ext_img_desc_t;
#endif

extern const ext_img_desc_t images[37];

#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_IMAGES_H*/