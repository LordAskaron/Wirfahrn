/* SPDX-License-Identifier: GPL-3.0-only */
#pragma once
#include "plat.h"
#include "../dsp/dw.h"

#ifndef EN_VERSION
#define EN_VERSION "DEV"
#endif

void ui_init(void);
void ui_frame(void);
void ui_input_only(void);
void ui_say(const char *a, const char *b);
#define UI_SPLASH_N 8
void ui_splash(int f);
