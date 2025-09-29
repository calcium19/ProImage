#include "event.h"
#include "Arduino.h"
#include "ui.h"   // contains objects.myImage
#include <stdlib.h>
#include <string.h>

static uint8_t *internal_buf = nullptr;
static size_t internal_buf_size = 0;
lv_img_dsc_t img_dsc;
static int last_w = 0;
static int last_h = 0;

void cam_display_init(lv_obj_t * parent) {
    // เตรียม img descriptor (no data yet)
    img_dsc.header.always_zero = 0;
    img_dsc.header.cf = LV_IMG_CF_TRUE_COLOR; // RGB565 ต้อง match LV_COLOR_DEPTH==16
    img_dsc.data = nullptr;
    img_dsc.data_size = 0; // ต้องเป็น 0 ในการเริ่มต้น
    img_dsc.header.w = 0;  // ต้องเป็น 0
    img_dsc.header.h = 0;  // ต้องเป็น 0
    last_w = 0;
    last_h = 0;
}

void cam_display_update_frame(const uint8_t *frame_rgb565, int w, int h) {
    size_t size = (size_t)w * h * 2;
    if (size == 0 || frame_rgb565 == nullptr) return;

    if (internal_buf_size != size) {
        if (internal_buf) free(internal_buf);
        internal_buf = (uint8_t*)malloc(size);
        internal_buf_size = size;
    }
    if (!internal_buf) {
        return; 
    }
    memcpy(internal_buf, frame_rgb565, size);

    img_dsc.data = internal_buf;
    img_dsc.data_size = size;
    img_dsc.header.w = w;
    img_dsc.header.h = h;

    // ตั้ง source ให้ widget และ invalidate
    lv_img_set_src(objects.image, &img_dsc);
    lv_obj_invalidate(objects.image);
}