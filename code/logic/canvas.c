/**
 * -----------------------------------------------------------------------------
 * Project: Fossil Logic — Fossil Fi
 * canvas.c — 2D cell drawing primitives
 * Licensed under Apache-2.0. Copyright (C) 2013-Current Fossil Logic.
 * -----------------------------------------------------------------------------
 */
#include "fossil/fi/canvas.h"
#include <string.h>

static void fossil_fi_canvas_store(fossil_fi_screen_t *target, int x, int y,
                                   const fossil_fi_cell_t *cell)
{
    if (!target || !cell || x < 0 || y < 0 ||
        x >= target->cols || y >= target->rows || !target->back) return;

    target->back[(size_t)y * (size_t)target->cols + (size_t)x] = *cell;
}

void fossil_fi_canvas_init(fossil_fi_canvas_t *canvas, fossil_fi_screen_t *target)
{
    if (!canvas) return;
    canvas->target = target;
    fossil_fi_style_reset(&canvas->default_style);
}

void fossil_fi_canvas_put(fossil_fi_canvas_t *c, int x, int y,
                          uint32_t codepoint, const fossil_fi_style_t *style)
{
    if (!c || !c->target) return;

    fossil_fi_cell_t cell;
    cell.codepoint = codepoint;
    cell.style = style ? *style : c->default_style;

     fossil_fi_canvas_store(c->target, x, y, &cell);
}

void fossil_fi_canvas_hline(fossil_fi_canvas_t *c, int x, int y, int length,
                            uint32_t ch, const fossil_fi_style_t *style)
{
    if (!c || length <= 0) return;

    for (int i = 0; i < length; ++i) {
        /* Avoid overflowing x as the line reaches the end of the integer range. */
        if (i > 0 && x == 2147483647) break;
        fossil_fi_canvas_put(c, x + i, y, ch, style);
    }
}

void fossil_fi_canvas_vline(fossil_fi_canvas_t *c, int x, int y, int length,
                            uint32_t ch, const fossil_fi_style_t *style)
{
    if (!c || length <= 0) return;

    for (int i = 0; i < length; ++i) {
        if (i > 0 && y == 2147483647) break;
        fossil_fi_canvas_put(c, x, y + i, ch, style);
    }
}

void fossil_fi_canvas_rect(fossil_fi_canvas_t *c, int x, int y, int w, int h,
                           uint32_t ch, const fossil_fi_style_t *style, bool filled)
{
    if (!c || w <= 0 || h <= 0) return;

    if (filled) {
        for (int row = 0; row < h; ++row) {
            if (row > 0 && y == 2147483647) break;
            fossil_fi_canvas_hline(c, x, y + row, w, ch, style);
        }
    } else {
        fossil_fi_canvas_hline(c, x, y, w, ch, style);

        if (h > 1) {
            if (y > 2147483647 - (h - 1)) {
                fossil_fi_canvas_vline(c, x, y, h, ch, style);
                if (w > 1)
                    fossil_fi_canvas_vline(c, x, y, h, ch, style);
            } else {
                fossil_fi_canvas_hline(c, x, y + h - 1, w, ch, style);
                fossil_fi_canvas_vline(c, x, y, h, ch, style);
                if (w > 1)
                    fossil_fi_canvas_vline(c, x + w - 1, y, h, ch, style);
            }
        } else {
            fossil_fi_canvas_vline(c, x, y, 1, ch, style);
            if (w > 1)
                fossil_fi_canvas_vline(c, x + w - 1, y, 1, ch, style);
        }
    }
}

void fossil_fi_canvas_text(fossil_fi_canvas_t *c, int x, int y,
                           const char *text, const fossil_fi_style_t *style)
{
    if (!c || !c->target || !text) return;

    fossil_fi_screen_puts(c->target, x, y, text,
                          style ? style : &c->default_style);
}

void fossil_fi_canvas_blit(fossil_fi_canvas_t *c,
                           int dest_x, int dest_y,
                           const fossil_fi_cell_t *src,
                           int src_w, int src_h)
{
    if (!c || !c->target || !src || src_w <= 0 || src_h <= 0) return;

    for (int row = 0; row < src_h; ++row) {
        if (row > 0 && dest_y == 2147483647) break;

        for (int col = 0; col < src_w; ++col) {
            if (col > 0 && dest_x == 2147483647) break;

            size_t index = (size_t)row * (size_t)src_w + (size_t)col;
            fossil_fi_canvas_store(c->target,
                                   dest_x + col,
                                   dest_y + row,
                                   &src[index]);
        }
    }
}
