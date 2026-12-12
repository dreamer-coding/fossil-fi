/**
 * -----------------------------------------------------------------------------
 * Project: Fossil Logic — Fossil Fi
 * widget.c — high-level widgets + migration helpers for fossil-io TUI bits
 * Licensed under Apache-2.0. Copyright (C) 2013-Current Fossil Logic.
 * -----------------------------------------------------------------------------
 */
#include "fossil/fi/widget.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <limits.h>
#include <stdint.h>
#include <errno.h>

static void fossil_fi_widget_put_cell(fossil_fi_screen_t *screen,
                                      int64_t y, int64_t x,
                                      const fossil_fi_cell_t *cell)
{
    if (y < INT_MIN || y > INT_MAX || x < INT_MIN || x > INT_MAX) return;
    /* fossil_fi_screen_put applies the screen's actual row/column bounds. */
    fossil_fi_screen_put(screen, (int)y, (int)x, cell);
}

static void fossil_fi_widget_put_char(fossil_fi_screen_t *screen,
                                      int y, int64_t x, uint32_t ch,
                                      const fossil_fi_style_t *style)
{
    fossil_fi_cell_t cell;
    cell.codepoint = ch;
    cell.style = *style;
    fossil_fi_widget_put_cell(screen, y, x, &cell);
}

static void fossil_fi_widget_draw_frame(fossil_fi_screen_t *screen,
                                        const fossil_fi_widget_t *w,
                                        const fossil_fi_style_t *style)
{
    if (w->width < 2 || w->height < 2) return;
    int64_t right = (int64_t)w->x + w->width - 1;
    int64_t bottom = (int64_t)w->y + w->height - 1;
    for (int i = 0; i < w->width; ++i) {
        uint32_t top_ch = (i == 0 || i == w->width - 1) ? '+' : '-';
        fossil_fi_widget_put_char(screen, w->y, (int64_t)w->x + i,
                                  top_ch, style);
        if (w->height > 1)
            fossil_fi_widget_put_char(screen, (int)bottom,
                                      (int64_t)w->x + i,
                                      (i == 0 || i == w->width - 1) ? '+' : '-',
                                      style);
    }
    for (int i = 1; i < w->height - 1; ++i) {
        fossil_fi_widget_put_char(screen, w->y + i, w->x, '|', style);
        fossil_fi_widget_put_char(screen, w->y + i, right, '|', style);
    }
}

int32_t fossil_fi_widget_label_create(fossil_fi_widget_t *w,
                                      int x, int y, const char *text)
{
    if (!w) return -1;
    memset(w, 0, sizeof(*w));
    w->type = FOSSIL_FI_WIDGET_LABEL;
    w->x = x; w->y = y;
    w->visible = true; w->enabled = true;
    fossil_fi_style_reset(&w->style);
    if (text) {
        size_t text_len = strlen(text);
        if (text_len > INT_MAX) {
            memset(w, 0, sizeof(*w));
            return -1;
        }
        size_t len = text_len + 1;
        w->data.label.text = (char *)malloc(len);
        if (!w->data.label.text) {
            memset(w, 0, sizeof(*w));
            return -1;
        }
        memcpy(w->data.label.text, text, len);
        w->width = (int)text_len;
        w->height = 1;
    }
    return 0;
}

int32_t fossil_fi_widget_button_create(fossil_fi_widget_t *w,
                                       int x, int y, int width,
                                       const char *text)
{
    if (!w || width < 4) return -1;
    memset(w, 0, sizeof(*w));
    w->type = FOSSIL_FI_WIDGET_BUTTON;
    w->x = x; w->y = y; w->width = width; w->height = 1;
    w->visible = true; w->enabled = true;
    fossil_fi_style_reset(&w->style);
    w->style.attrs |= FOSSIL_FI_ATTR_BOLD;
    if (text) {
        size_t len = strlen(text) + 1;
        w->data.button.text = (char *)malloc(len);
        if (!w->data.button.text) {
            memset(w, 0, sizeof(*w));
            return -1;
        }
        memcpy(w->data.button.text, text, len);
    }
    return 0;
}

int32_t fossil_fi_widget_progress_create(fossil_fi_widget_t *w,
                                         int x, int y, int width,
                                         int max)
{
    if (!w || width < 3 || max <= 0) return -1;
    memset(w, 0, sizeof(*w));
    w->type = FOSSIL_FI_WIDGET_PROGRESS;
    w->x = x; w->y = y; w->width = width; w->height = 1;
    w->visible = true; w->enabled = true;
    fossil_fi_style_reset(&w->style);
    w->data.progress.max = max;
    w->data.progress.value = 0;
    return 0;
}

void fossil_fi_widget_destroy(fossil_fi_widget_t *w)
{
    if (!w) return;
    switch (w->type) {
        case FOSSIL_FI_WIDGET_LABEL:
            free(w->data.label.text);
            break;
        case FOSSIL_FI_WIDGET_BUTTON:
            free(w->data.button.text);
            break;
        case FOSSIL_FI_WIDGET_INPUT:
            free(w->data.input.buffer);
            break;
        case FOSSIL_FI_WIDGET_CHECKBOX:
            free(w->data.checkbox.text);
            break;
        case FOSSIL_FI_WIDGET_LIST:
        case FOSSIL_FI_WIDGET_MENU:
            /* caller owns items array for now */
            break;
        default:
            break;
    }
    memset(w, 0, sizeof(*w));
}

void fossil_fi_widget_draw(fossil_fi_widget_t *w, fossil_fi_screen_t *screen)
{
    if (!w || !screen || !w->visible) return;

    fossil_fi_style_t style = w->style;
    /* Focus is visible without changing the caller's persistent style. */
    if (w->focused) style.attrs |= FOSSIL_FI_ATTR_BOLD;
    if (!w->enabled) style.attrs &= ~FOSSIL_FI_ATTR_BOLD;

    switch (w->type) {
        case FOSSIL_FI_WIDGET_LABEL:
            if (w->data.label.text)
                fossil_fi_screen_puts(screen, w->y, w->x,
                                      w->data.label.text, &style);
            break;
        case FOSSIL_FI_WIDGET_BUTTON: {
            const char *t = w->data.button.text ? w->data.button.text : "";
            int text_width = w->width >= 4 ? w->width - 4 : 0;
            if (text_width > 0) {
                fossil_fi_widget_put_char(screen, w->y, w->x,
                                          w->focused ? '>' : '[', &style);
                fossil_fi_widget_put_char(screen, w->y,
                                          (int64_t)w->x + 1, ' ', &style);
                for (int i = 0; i < text_width; ++i) {
                    unsigned char ch = (unsigned char)t[i];
                    if (!ch) ch = ' ';
                    fossil_fi_widget_put_char(screen, w->y,
                                              (int64_t)w->x + 2 + i,
                                              ch, &style);
                }
                fossil_fi_widget_put_char(screen, w->y,
                                          (int64_t)w->x + w->width - 2,
                                          ' ', &style);
                fossil_fi_widget_put_char(screen, w->y,
                                          (int64_t)w->x + w->width - 1,
                                          w->focused ? '<' : ']', &style);
            }
            if (w->data.button.pressed && w->width >= 4) {
                fossil_fi_widget_put_char(screen, w->y, w->x, '{', &style);
                fossil_fi_widget_put_char(screen, w->y,
                                          (int64_t)w->x + w->width - 1,
                                          '}', &style);
            }
            break;
        }
        case FOSSIL_FI_WIDGET_INPUT: {
            if (w->width <= 0) break;
            fossil_fi_widget_draw_frame(screen, w, &style);
            const char *text = w->data.input.buffer ? w->data.input.buffer : "";
            int left = w->width >= 2 ? 1 : 0;
            int visible = w->width - left - (w->width >= 2 ? 1 : 0);
            if (visible < 0) visible = 0;
            for (int i = 0; i < visible; ++i) {
                unsigned char ch = (unsigned char)text[i];
                if (!ch) ch = ' ';
                fossil_fi_widget_put_char(screen, w->y, (int64_t)w->x + left + i,
                                          ch, &style);
            }
            if (w->focused && visible > 0)
                fossil_fi_widget_put_char(screen, w->y,
                                          (int64_t)w->x + left + visible - 1,
                                          '_', &style);
            break;
        }
        case FOSSIL_FI_WIDGET_CHECKBOX: {
            const char *text = w->data.checkbox.text ? w->data.checkbox.text : "";
            fossil_fi_widget_put_char(screen, w->y, w->x,
                                      w->data.checkbox.checked ? '[' : '[', &style);
            fossil_fi_widget_put_char(screen, w->y, (int64_t)w->x + 1,
                                      w->data.checkbox.checked ? 'x' : ' ', &style);
            fossil_fi_widget_put_char(screen, w->y, (int64_t)w->x + 2, ']', &style);
            if (w->width > 3)
                fossil_fi_screen_puts(screen, w->y, w->x + 4, text, &style);
            break;
        }
        case FOSSIL_FI_WIDGET_LIST:
        case FOSSIL_FI_WIDGET_MENU:
            /* The compatibility data model owns the item array externally. */
            fossil_fi_widget_draw_frame(screen, w, &style);
            if (w->width > 2 && w->height > 2)
                fossil_fi_screen_puts(screen, w->y + 1, w->x + 1,
                                      w->type == FOSSIL_FI_WIDGET_MENU ? "Menu" : "List",
                                      &style);
            break;
        case FOSSIL_FI_WIDGET_PROGRESS: {
            if (w->width < 3 || w->data.progress.max <= 0) break;
            int inner_width = w->width - 2;
            int value = w->data.progress.value;
            if (value < 0) value = 0;
            if (value > w->data.progress.max) value = w->data.progress.max;
            int filled = (int)(((int64_t)value * inner_width) /
                               w->data.progress.max);

            fossil_fi_cell_t cell;
            cell.style = style;
            cell.codepoint = '[';
            fossil_fi_widget_put_cell(screen, w->y, w->x, &cell);
            for (int i = 0; i < inner_width; ++i) {
                cell.codepoint = (uint32_t)(i < filled ? '#' : '-');
                fossil_fi_widget_put_cell(screen, w->y,
                                          (int64_t)w->x + 1 + i, &cell);
            }
            cell.codepoint = ']';
            fossil_fi_widget_put_cell(screen, w->y,
                                      (int64_t)w->x + w->width - 1, &cell);
            break;
        }
        default:
            break;
    }
}

bool fossil_fi_widget_handle_event(fossil_fi_widget_t *w,
                                   const fossil_fi_event_t *ev)
{
    if (!w || !ev || !w->enabled || !w->visible) return false;

    if (w->type == FOSSIL_FI_WIDGET_BUTTON && w->focused &&
        ev->type == FOSSIL_FI_EVENT_KEY) {
        /* Keep pressed synchronized with the latest key event. */
        w->data.button.pressed =
            ev->data.key.key == FOSSIL_FI_KEY_ENTER;
        return w->data.button.pressed;
    }
    return false;
}

/*
 * Deprecated fossil-io compatibility entry points.
 *
 * These signatures do not accept a screen/canvas, so they cannot participate
 * in a caller's retained-mode widget tree. New code should create and draw
 * widgets against its fossil_fi_screen_t instead. Keep these terminal
 * adapters only for source compatibility until downstream callers migrate.
 */
int fossil_fi_widget_display_menu(const char *prompt,
                                  const char *choices[],
                                  int num_choices)
{
    if (!choices || num_choices <= 0) return -1;
    if (prompt) fprintf(stdout, "\033[2J\033[H%s\n\n", prompt);
    else fputs("\033[2J\033[H", stdout);

    /* Render a simple terminal menu; the highlighted row is the default. */
    for (int i = 0; i < num_choices; ++i) {
        if (i == 0) fputs("\033[7m", stdout);
        fprintf(stdout, "  %d) %s", i + 1, choices[i] ? choices[i] : "");
        if (i == 0) fputs("\033[0m", stdout);
        fputc('\n', stdout);
    }
    fputs("\nSelect an item by number: ", stdout);
    fflush(stdout);

    char input[64];
    if (!fgets(input, sizeof(input), stdin)) return -1;
    errno = 0;
    char *end = NULL;
    long selection = strtol(input, &end, 10);
    while (end && (*end == ' ' || *end == '\t' || *end == '\r' || *end == '\n'))
        ++end;
    if (errno == ERANGE || end == input || !end || *end != '\0' ||
        selection < 1 || selection > num_choices)
        return -1;
    return (int)selection - 1;
}

void fossil_fi_widget_show_progress(int progress)
{
    if (progress < 0) progress = 0;
    if (progress > 100) progress = 100;
    int bars = progress / 2;
    fputs("\r\033[2K[", stdout);
    for (int i = 0; i < 50; ++i)
        fputc(i < bars ? '#' : '-', stdout);
    fprintf(stdout, "] %3d%%", progress);
    fflush(stdout);
    if (progress >= 100) fputc('\n', stdout);
}
