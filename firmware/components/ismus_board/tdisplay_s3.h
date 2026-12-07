// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later
//
// LilyGO T-Display S3 (non-touch) fixed resources, from LilyGO's
// T-Display-S3 examples/factory/pin_config.h.

#pragma once

#include "ismus_board.h"

#define TDISPLAY_S3_LCD                                                                        \
    {                                                                                          \
        .data = {GPIO_NUM_39, GPIO_NUM_40, GPIO_NUM_41, GPIO_NUM_42, GPIO_NUM_45, GPIO_NUM_46,  \
                 GPIO_NUM_47, GPIO_NUM_48},                                                    \
        .wr = GPIO_NUM_8, .rd = GPIO_NUM_9, .dc = GPIO_NUM_7, .cs = GPIO_NUM_6,                \
        .rst = GPIO_NUM_5, .backlight = GPIO_NUM_38, .power_on = GPIO_NUM_15, .h_res = 320,    \
        .v_res = 170, .gap_x = 0, .gap_y = 35, .pclk_hz = 16 * 1000 * 1000,                    \
    }

#define TDISPLAY_S3_BUTTON_BACK GPIO_NUM_0
#define TDISPLAY_S3_BUTTON_OK GPIO_NUM_14

// Battery sense goes through a 1:2 divider on the board.
#define TDISPLAY_S3_BATTERY {.gpio = GPIO_NUM_4, .divider = 2}
