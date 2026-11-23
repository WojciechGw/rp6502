// oled_render.c -- the OLED service's picture (include/oled_render.h).
//
// What it draws is boombox.com's /oled picture, rmt/apps/boombox/screen.c,
// taken apart into widgets: the same font, icons, meter and sums, so that
// tests/test_oled_render.c can draw boombox's screen both ways and compare
// them byte for byte. The data is tools/mkoled.py's, in oled_data.h.
#include "oled_render.h"

#include "oled_contract.h"
#include "oled_data.h"

_Static_assert(OLED_NEEDLE_N == OLED_POS_MAX + 1, "oled_data.h has another number of needle positions");
_Static_assert(OLED_R_VALUE == OLED_R_P3 + 1 && OLED_WIDGET_SIZE - OLED_R_VALUE > OLED_TEXT_MAX,
               "a record holds its parameters and a text's characters");

// A text's or a label's character as drawn: ' ' to '~', '?' for any other.
static const uint8_t *glyph(uint8_t c) {
    if (c < ' ' || c > '~') c = '?';
    return oled_font[c - ' '];
}

bool oled_rect(const uint8_t *rec, oled_rect_t *r) {
    unsigned page = rec[OLED_R_PAGE], x = rec[OLED_R_X], w = rec[OLED_R_W];
    unsigned pages = 1, cols;
    switch (rec[OLED_R_TYPE]) {
    case OLED_W_TEXT:
        if (w > OLED_TEXT_MAX) w = OLED_TEXT_MAX;
        cols = 6u * w;
        break;
    case OLED_W_METER:
        if (page > OLED_PAGES - OLED_METER_PAGES || x > OLED_COLS - OLED_METER_COLS) return false;
        pages = OLED_METER_PAGES;
        cols = OLED_METER_COLS;
        break;
    case OLED_W_BAR:
    case OLED_W_ICON:
        cols = w;
        break;
    default:
        return false;
    }
    if (page >= OLED_PAGES || x >= OLED_COLS || !cols) return false;
    if (cols > OLED_COLS - x) cols = OLED_COLS - x;
    r->page = (uint8_t)page;
    r->pages = (uint8_t)pages;
    r->x = (uint8_t)x;
    r->cols = (uint8_t)cols;
    return true;
}

void oled_normalize(uint8_t *rec) {
    if (rec[OLED_R_TYPE] != OLED_W_TEXT) return;
    unsigned i = OLED_R_VALUE;
    while (i < OLED_WIDGET_SIZE && rec[i]) ++i;
    while (i < OLED_WIDGET_SIZE) rec[i++] = 0;
}

// scr_volbal()'s frame and its fill or marker.
static uint8_t bar_column(const uint8_t *rec, unsigned c) {
    unsigned w = rec[OLED_R_W], mode = rec[OLED_R_P0];
    unsigned max = rec[OLED_R_P1] ? rec[OLED_R_P1] : 1u;
    unsigned v = rec[OLED_R_VALUE];
    if (v > max) v = max;
    uint8_t b = (c == 0 || c == w - 1u) ? 0x7Fu : 0x41u;
    if (!(mode & 1u)) {
        if (w >= 5u) {
            unsigned n = v * (w - 4u) / max;
            if (c >= 2u && c < 2u + n) b |= 0x1Cu;
        }
    } else if (w >= 8u) {
        unsigned n = v * (w - 7u) / max;
        if (c >= 2u + n && c < 5u + n) b |= 0x1Cu;
    }
    if ((mode & 2u) && c == w / 2u - 1u) b |= 0x22u;
    return b;
}

uint8_t oled_column(const uint8_t *rec, unsigned page, unsigned col) {
    switch (rec[OLED_R_TYPE]) {
    case OLED_W_TEXT: {
        unsigned i = col / 6u, g = col % 6u;
        uint8_t c = rec[OLED_R_VALUE + i];
        if (g == 5u || !c) return 0;
        return glyph(c)[g];
    }
    case OLED_W_METER: {
        uint8_t b = oled_scale[page * OLED_METER_COLS + col];
        uint8_t label = rec[OLED_R_P0];
        if (label && col >= OLED_LABEL_X && col < OLED_LABEL_X + 5u) {
            // Rows 31-37: the glyph's row 0 is bit 7 of page 3, the rest page 4.
            uint8_t g = glyph(label)[col - OLED_LABEL_X];
            if (page == 3u) b |= (uint8_t)(g << 7);
            else if (page == 4u) b |= (uint8_t)(g >> 1);
        }
        return b;
    }
    case OLED_W_BAR:
        return bar_column(rec, col);
    case OLED_W_ICON: {
        uint8_t icon = rec[OLED_R_VALUE];
        if (icon >= sizeof oled_icon_w || col >= oled_icon_w[icon]) return 0;
        return oled_icons[oled_icon_at[icon] + col];
    }
    default:
        return 0;
    }
}

// scr_meter()'s Bresenham, from the pivot's end to the arc's.
void oled_line_start(oled_line_t *l, uint8_t pos) {
    if (pos > OLED_POS_MAX) pos = OLED_POS_MAX;
    const uint8_t *n = oled_needle[pos];
    l->x = n[0];
    l->y = n[1];
    l->x1 = n[2];
    l->y1 = n[3];
    if (l->x1 >= l->x) {
        l->dx = l->x1 - l->x;
        l->sx = 1;
    } else {
        l->dx = l->x - l->x1;
        l->sx = -1;
    }
    if (l->y1 >= l->y) {
        l->dy = l->y - l->y1;
        l->sy = 1;
    } else {
        l->dy = l->y1 - l->y;
        l->sy = -1;
    }
    l->err = l->dx + l->dy;
    l->done = false;
}

bool oled_line_step(oled_line_t *l, uint8_t *fb, const oled_rect_t *r, unsigned n) {
    while (!l->done && n--) {
        if (l->x >= 0 && l->x < OLED_METER_COLS && l->y >= 0 && l->y < OLED_METER_PAGES * 8)
            fb[(r->page + ((unsigned)l->y >> 3)) * OLED_COLS + r->x + (unsigned)l->x] |=
                (uint8_t)(1u << (l->y & 7));
        if (l->x == l->x1 && l->y == l->y1) {
            l->done = true;
            break;
        }
        int e2 = 2 * l->err;
        if (e2 >= l->dy) {
            l->err += l->dy;
            l->x += l->sx;
        }
        if (e2 <= l->dx) {
            l->err += l->dx;
            l->y += l->sy;
        }
    }
    return l->done;
}

// scr_vu(), in 32 bits: the same for boombox's levels, which stay below 4097.
uint16_t oled_vu_step(uint16_t vu, uint16_t level) {
    if (level >= vu) return (uint16_t)(vu + ((uint32_t)level - vu + 1u) / 2u);
    return (uint16_t)(vu - ((uint32_t)vu - level + 1u) / 2u);
}

// scr_pos().
uint8_t oled_vu_pos(uint16_t vu, uint16_t full) {
    if (!full) full = 1;
    if (vu >= full) return OLED_POS_MAX;
    return (uint8_t)(((uint32_t)vu * OLED_POS_MAX + full / 2u) / full);
}
