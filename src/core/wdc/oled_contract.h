/*
 * Copyright (c) 2026 WojciechGw
 *
 * for Rumbledethumps' Picocomputer 6502
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * oled_render.c, oled_render.h and oled_data.h are copies of the mtRAM
 * firmware's own: the OLED service's picture. The firmware's oled_render.c
 * takes the names below from the module's contract/mtram.h; this copy, which
 * differs from it in that one include, takes them from mtram.h's.
 */

#ifndef _CORE_WDC_OLED_CONTRACT_H_
#define _CORE_WDC_OLED_CONTRACT_H_

#include "core/wdc/mtram.h"

#define OLED_WIDGET_SIZE MTRAM_OLED_WIDGET_SIZE
#define OLED_R_VALUE MTRAM_OLED_R_VALUE
#define OLED_W_TEXT MTRAM_OLED_W_TEXT
#define OLED_W_METER MTRAM_OLED_W_METER
#define OLED_W_BAR MTRAM_OLED_W_BAR
#define OLED_W_ICON MTRAM_OLED_W_ICON

#endif /* _CORE_WDC_OLED_CONTRACT_H_ */
