// oled_render.h -- the OLED service's picture (src/oled_render.c), without
// I/O, so that the host tests build it natively. The format of a widget's
// record and what each type draws: docs/OLED_SERVICE_EN.md §5.
//
// The SH1106's 128x64 is 8 pages of 128 columns, a byte a column, row 0 bit
// 0. A widget covers a rectangle of whole pages; oled_column() gives each
// byte of it but a meter's needle, which oled_line_step() draws over them a
// few pixels at a time, so that Core 0 can spread a widget over passes of
// its idle loop.
#ifndef OLED_RENDER_H
#define OLED_RENDER_H

#include <stdbool.h>
#include <stdint.h>

#define OLED_COLS        128
#define OLED_PAGES       8
#define OLED_METER_COLS  64
#define OLED_METER_PAGES 5
#define OLED_POS_MAX     48     // a needle's positions are 0 to this one
#define OLED_TEXT_MAX    21     // characters in a text widget

// A record's bytes before its value, at OLED_R_VALUE.
enum { OLED_R_TYPE, OLED_R_PAGE, OLED_R_X, OLED_R_W, OLED_R_P0, OLED_R_P1, OLED_R_P2, OLED_R_P3 };

typedef struct {
    uint8_t page, pages;        // the first page and how many
    uint8_t x, cols;            // the first column and how many, cut at 127
} oled_rect_t;

typedef struct {
    int  x, y, x1, y1, dx, dy, sx, sy, err;
    bool done;
} oled_line_t;

// The rectangle the widget draws in: false if it draws nothing -- no type,
// an unknown one, or a page, column or width out of range.
bool oled_rect(const uint8_t *rec, oled_rect_t *r);
// A text's value as it is drawn: every byte after the first 0 made 0.
void oled_normalize(uint8_t *rec);
// The byte at column col of page page of the widget's rectangle, both from
// its corner; for a meter, without the needle.
uint8_t oled_column(const uint8_t *rec, unsigned page, unsigned col);
// A meter's needle at pos, 0 to OLED_POS_MAX, from its pivot's end.
void oled_line_start(oled_line_t *l, uint8_t pos);
// Up to n of its pixels into fb, the meter's rectangle at r: true when the
// needle is all drawn.
bool oled_line_step(oled_line_t *l, uint8_t *fb, const oled_rect_t *r, unsigned n);
// A meter's average a step on: half the way to level.
uint16_t oled_vu_step(uint16_t vu, uint16_t level);
// Its needle's position, linear in vu, OLED_POS_MAX at full and above.
uint8_t oled_vu_pos(uint16_t vu, uint16_t full);

#endif
