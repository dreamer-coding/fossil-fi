/**
 * -----------------------------------------------------------------------------
 * Project: Fossil Logic — Fossil Fi (Friendly Interface)
 *
 * High-level widgets (label, button, list, progress, menu, …).
 * These provide the “user-friendly modern curses-like” surface.
 *
 * Licensed under the Apache License, Version 2.0.
 * Author: Michael Gene Brockus (Dreamer)
 * Copyright (C) 2013-Current Fossil Logic. All rights reserved.
 * -----------------------------------------------------------------------------
 */
#ifndef FOSSIL_FI_WIDGET_H
#define FOSSIL_FI_WIDGET_H

#include "screen.h"
#include "style.h"
#include "event.h"
#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    FOSSIL_FI_WIDGET_LABEL = 0, /**< Non-interactive text, sized to its copied text. */
    FOSSIL_FI_WIDGET_BUTTON,    /**< Pressable text control with a minimum width of four. */
    FOSSIL_FI_WIDGET_PROGRESS,  /**< Horizontal progress bar with a bounded value. */
    FOSSIL_FI_WIDGET_LIST,      /**< Item list; compatibility payload is caller-owned. */
    FOSSIL_FI_WIDGET_INPUT,     /**< Single-line text input buffer. */
    FOSSIL_FI_WIDGET_CHECKBOX,  /**< Toggle control with an owned text label. */
    FOSSIL_FI_WIDGET_MENU       /**< Menu choice list; compatibility payload is caller-owned. */
} fossil_fi_widget_type_t;

typedef struct fossil_fi_widget fossil_fi_widget_t;

/**
 * @brief Retained-mode widget state shared by every widget type.
 *
 * Coordinates and dimensions are in screen cells.  `visible` and `enabled`
 * gate drawing and event handling, while `focused` changes presentation (and
 * may be bold).  Only the union member corresponding to `type` is active.
 * Widget constructors own and destroy their documented text/buffer fields;
 * list and menu item arrays remain caller-owned for compatibility.
 */
struct fossil_fi_widget {
    fossil_fi_widget_type_t type; /**< Active widget type and union member. */
    int                     x, y, width, height; /**< Screen-cell position and size. */
    bool                    focused; /**< Whether focus-dependent presentation applies. */
    bool                    visible; /**< Whether draw is permitted. */
    bool                    enabled; /**< Whether event handling and presentation are enabled. */
    fossil_fi_style_t       style; /**< Base style used while drawing. */
    void                   *user_data; /**< Optional application-owned context. */
    /* type-specific payload */
    union {
        struct { char *text; } label; /**< Owned, null-terminated label text. */
        struct { char *text; bool pressed; } button; /**< Owned text and latest pressed state. */
        struct { int value; int max; } progress; /**< Clamped render value and positive maximum. */
        struct { char **items; int count; int selected; } list; /**< Caller-owned compatibility data. */
        struct { char *buffer; size_t capacity; size_t length; int cursor; } input; /**< Owned text-buffer metadata. */
        struct { char *text; bool checked; } checkbox; /**< Owned text and toggle state. */
        struct { char **items; int count; int selected; } menu; /**< Caller-owned compatibility data. */
    } data;
};

/**
 * @brief Create an owned text label at a screen position.
 * @param w Widget storage to initialize; must not be null.
 * @param x Horizontal screen-cell coordinate.
 * @param y Vertical screen-cell coordinate.
 * @param text Null-terminated text to copy, or null for an empty label.
 * @return 0 on success, or -1 for a null widget or allocation/text-size failure.
 * @note The label starts visible and enabled.  Its width is the byte length of
 *       `text` and its height is one; `fossil_fi_widget_destroy` frees the copy.
 */
int32_t fossil_fi_widget_label_create(fossil_fi_widget_t *w,
                                      int x, int y, const char *text);

/**
 * @brief Create a visible, enabled button widget.
 * @param w Widget storage to initialize; must not be null.
 * @param x Horizontal screen-cell coordinate.
 * @param y Vertical screen-cell coordinate.
 * @param width Button width in cells; must be at least 4.
 * @param text Null-terminated text to copy, or null for no text.
 * @return 0 on success, or -1 for invalid arguments or allocation failure.
 * @note Height is one and the button starts unpressed.  Its text is owned by
 *       the widget and released by `fossil_fi_widget_destroy`.
 */
int32_t fossil_fi_widget_button_create(fossil_fi_widget_t *w,
                                       int x, int y, int width,
                                       const char *text);

/**
 * @brief Create a visible, enabled progress widget initialized to zero.
 * @param w Widget storage to initialize; must not be null.
 * @param x Horizontal screen-cell coordinate.
 * @param y Vertical screen-cell coordinate.
 * @param width Inner representation width plus brackets; must be at least 3.
 * @param max Positive maximum value.
 * @return 0 on success, or -1 for invalid arguments.
 * @note Values below zero and above `max` are clamped only while drawing.
 */
int32_t fossil_fi_widget_progress_create(fossil_fi_widget_t *w,
                                         int x, int y, int width,
                                         int max);

/**
 * @brief Release resources owned by a widget and clear it.
 * @param w Widget to destroy; null is accepted and ignored.
 * @note Strings and input buffers owned by the widget are freed.  List/menu
 *       item arrays remain caller-owned.  The widget is zeroed and not reusable
 *       unless initialized again by a constructor.
 */
void fossil_fi_widget_destroy(fossil_fi_widget_t *w);

/**
 * @brief Draw a widget to a screen using its current state and style.
 * @param w Widget to draw; null is accepted and ignored.
 * @param screen Destination screen; null is accepted and ignored.
 * @note Nothing is drawn unless `visible` is true.  `enabled` removes the
 *       bold draw attribute and `focused` adds it transiently.  Screen bounds
 *       are enforced by the screen implementation.
 */
void fossil_fi_widget_draw(fossil_fi_widget_t *w, fossil_fi_screen_t *screen);

/**
 * @brief Feed one event to a widget.
 * @param w Widget that receives the event.
 * @param ev Event to process.
 * @return true if the event is consumed by the widget; false otherwise.
 * @note Hidden or disabled widgets reject events.  Currently, a focused button
 *       consumes Enter by setting `data.button.pressed`; other widget types
 *       and key states do not consume events.
 */
bool fossil_fi_widget_handle_event(fossil_fi_widget_t *w,
                                   const fossil_fi_event_t *ev);

/**
 * @brief Put one already-constructed cell onto a screen.
 * @param screen Destination screen; null is accepted and ignored.
 * @param y Vertical screen coordinate.
 * @param x Horizontal screen coordinate.
 * @param cell Cell containing its codepoint and style.
 * @return No return value.
 * @note Coordinates outside the int range are rejected before forwarding to
 *       `fossil_fi_screen_put`, which performs final screen-bounds checks.
 */
void fossil_fi_widget_put_cell(fossil_fi_screen_t *screen,
                               int64_t y, int64_t x,
                               const fossil_fi_cell_t *cell);

/**
 * @brief Construct and put one styled character onto a screen.
 * @param screen Destination screen.
 * @param y Vertical screen coordinate.
 * @param x Horizontal screen coordinate.
 * @param ch Unicode codepoint to write.
 * @param style Style to associate with the cell.
 * @return No return value.
 * @note The style pointer must be valid for the duration of the call.
 */
void fossil_fi_widget_put_char(fossil_fi_screen_t *screen,
                               int y, int64_t x, uint32_t ch,
                               const fossil_fi_style_t *style);

/**
 * @brief Draw a rectangular `+`, `-`, `|` frame for a widget.
 * @param screen Destination screen.
 * @param w Widget whose position and dimensions define the frame.
 * @param style Style applied to every frame cell.
 * @return No return value.
 * @note Frames are omitted unless width and height are at least 2.  Corner and
 *       edge characters are generated by this helper and may be screen-clipped.
 */
void fossil_fi_widget_draw_frame(fossil_fi_screen_t *screen,
                                 const fossil_fi_widget_t *w,
                                 const fossil_fi_style_t *style);

/**
 * @brief Display a simple terminal menu and return the zero-based choice index.
 * @param prompt Prompt text shown before choices; null omits the prompt.
 * @param choices Array of null-terminated choice strings; null entries render empty.
 * @param num_choices Number of entries in `choices`; must be positive.
 * @return Selected zero-based index, or -1 for invalid input, I/O failure, or cancellation.
 * @note This deprecated compatibility adapter has no screen/canvas parameter.
 *       New retained-mode code should construct a widget and call
 *       `fossil_fi_widget_draw` on a `fossil_fi_screen_t`.
 */
int fossil_fi_widget_display_menu(const char *prompt,
                                  const char *choices[],
                                  int num_choices);

/**
 * @brief Write a terminal percentage bar to standard output.
 * @param progress Percentage to display; clamped to 0 through 100.
 * @return No return value.
 * @note This deprecated compatibility adapter writes immediately and has no
 *       screen/canvas parameter.  A progress widget is preferred for retained UI.
 */
void fossil_fi_widget_show_progress(int progress);

#ifdef __cplusplus
} /* extern "C" */

#include <string>
#include <vector>

namespace fossil::fi {

    class Widget {
    public:
        /** Initialize a label; text is copied by the C API and owned until destroy. */
        static int32_t label(fossil_fi_widget_t& w, int x, int y, const std::string& text) {
            return fossil_fi_widget_label_create(&w, x, y, text.c_str());
        }
        /** Initialize a button; width must be at least 4. */
        static int32_t button(fossil_fi_widget_t& w, int x, int y, int width, const std::string& text) {
            return fossil_fi_widget_button_create(&w, x, y, width, text.c_str());
        }
        /** Initialize a progress widget; width must be at least 3 and max positive. */
        static int32_t progress(fossil_fi_widget_t& w, int x, int y, int width, int max) {
            return fossil_fi_widget_progress_create(&w, x, y, width, max);
        }
        /** Destroy a widget and free resources owned by it. */
        static void destroy(fossil_fi_widget_t& w) { fossil_fi_widget_destroy(&w); }
        /** Draw a widget when visible, using focus and enabled state for presentation. */
        static void draw(fossil_fi_widget_t& w, Screen& screen) {
            fossil_fi_widget_draw(&w, screen.handle());
        }
        /** Feed an event to a widget and return whether it was consumed. */
        static bool handle_event(fossil_fi_widget_t& w, const fossil_fi_event_t& ev) {
            return fossil_fi_widget_handle_event(&w, &ev);
        }
        /** Put a preconstructed styled cell at an int64 screen coordinate. */
        static void put_cell(fossil_fi_screen_t& screen, int64_t y, int64_t x,
                             const fossil_fi_cell_t& cell) {
            fossil_fi_widget_put_cell(&screen, y, x, &cell);
        }
        /** Put one Unicode codepoint and style at a screen coordinate. */
        static void put_char(fossil_fi_screen_t& screen, int y, int64_t x,
                             uint32_t ch, const fossil_fi_style_t& style) {
            fossil_fi_widget_put_char(&screen, y, x, ch, &style);
        }
        /** Draw a bounded rectangular frame using widget dimensions. */
        static void draw_frame(fossil_fi_screen_t& screen, const fossil_fi_widget_t& w,
                               const fossil_fi_style_t& style) {
            fossil_fi_widget_draw_frame(&screen, &w, &style);
        }
        /** Display a terminal menu and return the zero-based selected index. */
        static int display_menu(const std::string& prompt,
                                const std::vector<std::string>& choices) {
            std::vector<const char*> ptrs;
            ptrs.reserve(choices.size());
            for (const auto& s : choices) ptrs.push_back(s.c_str());
            return fossil_fi_widget_display_menu(prompt.c_str(), ptrs.data(),
                                                static_cast<int>(ptrs.size()));
        }
        /** Display a clamped 0--100 percent terminal progress bar. */
        static void show_progress(int progress) {
            fossil_fi_widget_show_progress(progress);
        }
    };

} /* namespace fossil::fi */

#endif /* __cplusplus */

#endif /* FOSSIL_FI_WIDGET_H */
