#ifndef EVENT_H
#define EVENT_H

#include <lvgl.h>
#include "ui.h"
#pragma once
#if defined(EEZ_FOR_LVGL)
#include <eez/flow/lvgl_api.h>
#endif
#if !defined(EEZ_FOR_LVGL)
#include "screens.h"
#endif
extern lv_img_dsc_t img_dsc;
#ifdef __cplusplus
extern "C"
{
#endif
void cam_display_init(lv_obj_t * parent);
void cam_display_update_frame(const uint8_t * frame_rgb565, int width, int height);

#ifdef __cplusplus
}
#endif
#endif