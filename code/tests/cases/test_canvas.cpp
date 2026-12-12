/*
 * -----------------------------------------------------------------------------
 * Project: Fossil Logic
 *
 * performance, cross-platform applications and libraries. The code contained
 * This file is part of the Fossil Logic project, which aims to develop high-
 * herein is subject to the terms and conditions defined in the project license.
 *
 * Author: Michael Gene Brockus (Dreamer)
 *
 * Copyright (C) 2024 Fossil Logic. All rights reserved.
 * -----------------------------------------------------------------------------
 */
#include <fossil/maip/framework.h>

#include "fossil/fi/framework.h"

// * * * * * * * * * * * * * * * * * * * * * * * *
// * Fossil Logic Test Utilities
// * * * * * * * * * * * * * * * * * * * * * * * *
// Setup steps for things like test fixtures and
// mock objects are set here.
// * * * * * * * * * * * * * * * * * * * * * * * *

// Define the test suite and add test cases
FOSSIL_SUITE(cpp_canvas_suite);

// Setup function for the test suite
FOSSIL_SETUP(cpp_canvas_suite) {
    // Setup code here
}

// Teardown function for the test suite
FOSSIL_TEARDOWN(cpp_canvas_suite) {
    // Teardown code here
}

// * * * * * * * * * * * * * * * * * * * * * * * *
// * Fossil Logic Test Cases
// * * * * * * * * * * * * * * * * * * * * * * * *
// The test cases below are provided as samples, inspired
// by the Meson build system's approach of using test cases
// as samples for library usage.
// * * * * * * * * * * * * * * * * * * * * * * * *

// Test: Canvas initialization binds drawing operations to its target screen.
FOSSIL_TEST(cpp_test_canvas_init) {
    fossil_fi_cell_t back[1] = {0};
    fossil_fi_screen_t screen = {0};
    fossil::fi::Canvas canvas(&screen);
    fossil::fi::Style style;

    screen.rows = 1;
    screen.cols = 1;
    screen.back = back;

    canvas.put(0, 0, 'C', style);

    ASSUME_ITS_TRUE(canvas.handle()->target == &screen);
    ASSUME_ITS_TRUE(back[0].codepoint == 'C');
}

// Test: Canvas put writes a codepoint and the requested style.
FOSSIL_TEST(cpp_test_canvas_put) {
    fossil_fi_cell_t back[4] = {0};
    fossil_fi_screen_t screen = {0};
    fossil::fi::Canvas canvas(&screen);
    fossil::fi::Style style;

    style.handle()->fg = FOSSIL_FI_COLOR_GREEN;
    style.handle()->bg = FOSSIL_FI_COLOR_DEFAULT;
    style.handle()->attrs = FOSSIL_FI_ATTR_BOLD;

    screen.rows = 2;
    screen.cols = 2;
    screen.back = back;
    canvas.put(1, 0, 'A', style);

    ASSUME_ITS_TRUE(back[1].codepoint == 'A');
    ASSUME_ITS_TRUE(back[1].style.fg == style.handle()->fg);
    ASSUME_ITS_TRUE(back[1].style.attrs == style.handle()->attrs);
}

// Test: Horizontal and vertical lines draw their codepoint across the target.
FOSSIL_TEST(cpp_test_canvas_lines) {
    fossil_fi_cell_t back[9] = {0};
    fossil_fi_screen_t screen = {0};
    fossil::fi::Canvas canvas(&screen);
    fossil::fi::Style style;

    style.handle()->fg = FOSSIL_FI_COLOR_CYAN;
    style.handle()->bg = FOSSIL_FI_COLOR_DEFAULT;
    style.handle()->attrs = FOSSIL_FI_ATTR_UNDERLINE;

    screen.rows = 3;
    screen.cols = 3;
    screen.back = back;
    canvas.hline(0, 0, 3, '-', style);
    canvas.vline(2, 0, 3, '|', style);

    ASSUME_ITS_TRUE(back[0].codepoint == '-');
    ASSUME_ITS_TRUE(back[1].codepoint == '-');
    ASSUME_ITS_TRUE(back[2].codepoint == '|');
    ASSUME_ITS_TRUE(back[5].codepoint == '|');
    ASSUME_ITS_TRUE(back[8].codepoint == '|');
    ASSUME_ITS_TRUE(back[5].style.fg == style.handle()->fg);
}

// Test: Canvas rectangles support both outline and filled drawing.
FOSSIL_TEST(cpp_test_canvas_rect) {
    fossil_fi_cell_t back[16] = {0};
    fossil_fi_screen_t screen = {0};
    fossil::fi::Canvas canvas(&screen);
    fossil::fi::Style style;

    style.handle()->fg = FOSSIL_FI_COLOR_RED;
    style.handle()->bg = FOSSIL_FI_COLOR_DEFAULT;
    style.handle()->attrs = FOSSIL_FI_ATTR_BOLD;

    screen.rows = 4;
    screen.cols = 4;
    screen.back = back;
    canvas.rect(0, 0, 3, 3, '#', style, false);
    canvas.rect(1, 1, 2, 2, '*', style, true);

    ASSUME_ITS_TRUE(back[0].codepoint == '#');
    ASSUME_ITS_TRUE(back[1].codepoint == '#');
    ASSUME_ITS_TRUE(back[4].codepoint == '#');
    ASSUME_ITS_TRUE(back[5].codepoint == '*');
    ASSUME_ITS_TRUE(back[6].codepoint == '*');
    ASSUME_ITS_TRUE(back[9].codepoint == '*');
    ASSUME_ITS_TRUE(back[10].codepoint == '*');
}

// Test: Canvas text writes consecutive characters with the supplied style.
FOSSIL_TEST(cpp_test_canvas_text) {
    fossil_fi_cell_t back[3] = {0};
    fossil_fi_screen_t screen = {0};
    fossil::fi::Canvas canvas(&screen);
    fossil::fi::Style style;

    style.handle()->fg = FOSSIL_FI_COLOR_CYAN;
    style.handle()->bg = FOSSIL_FI_COLOR_DEFAULT;
    style.handle()->attrs = FOSSIL_FI_ATTR_UNDERLINE;

    screen.rows = 1;
    screen.cols = 3;
    screen.back = back;
    canvas.text(0, 0, "Hi!", style);

    ASSUME_ITS_TRUE(back[0].codepoint == 'H');
    ASSUME_ITS_TRUE(back[1].codepoint == 'i');
    ASSUME_ITS_TRUE(back[2].codepoint == '!');
    ASSUME_ITS_TRUE(back[1].style.fg == style.handle()->fg);
    ASSUME_ITS_TRUE(back[1].style.attrs == style.handle()->attrs);
}

// * * * * * * * * * * * * * * * * * * * * * * * *
// * Fossil Logic Test Pool
// * * * * * * * * * * * * * * * * * * * * * * * *
FOSSIL_TEST_GROUP(cpp_canvas_tests) {
    FOSSIL_ADD_TEST(cpp_canvas_suite, cpp_test_canvas_init);
    FOSSIL_ADD_TEST(cpp_canvas_suite, cpp_test_canvas_put);
    FOSSIL_ADD_TEST(cpp_canvas_suite, cpp_test_canvas_lines);
    FOSSIL_ADD_TEST(cpp_canvas_suite, cpp_test_canvas_rect);
    FOSSIL_ADD_TEST(cpp_canvas_suite, cpp_test_canvas_text);

    FOSSIL_ADD_SUITE(cpp_canvas_suite);
}
