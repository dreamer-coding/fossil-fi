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
FOSSIL_SUITE(cpp_style_suite);

// Setup function for the test suite
FOSSIL_SETUP(cpp_style_suite) {
    // Setup code here
}

// Teardown function for the test suite
FOSSIL_TEARDOWN(cpp_style_suite) {
    // Teardown code here
}

// * * * * * * * * * * * * * * * * * * * * * * * *
// * Fossil Logic Test Cases
// * * * * * * * * * * * * * * * * * * * * * * * *
// The test cases below are provided as samples, inspired
// by the Meson build system's approach of using test cases
// as samples for library usage.
// * * * * * * * * * * * * * * * * * * * * * * * *

// Test: Construction and reset restore terminal defaults
FOSSIL_TEST(cpp_test_style_reset) {
    fossil::fi::Style style;
    ASSUME_ITS_TRUE(style.handle()->fg == FOSSIL_FI_COLOR_DEFAULT);
    ASSUME_ITS_TRUE(style.handle()->bg == FOSSIL_FI_COLOR_DEFAULT);
    ASSUME_ITS_TRUE(style.handle()->attrs == FOSSIL_FI_ATTR_NONE);

    style.set_fg(FOSSIL_FI_COLOR_RED);
    style.set_bg(FOSSIL_FI_COLOR_BLUE);
    style.set_attr(FOSSIL_FI_ATTR_BOLD | FOSSIL_FI_ATTR_UNDERLINE);
    style.reset();

    ASSUME_ITS_TRUE(style.handle()->fg == FOSSIL_FI_COLOR_DEFAULT);
    ASSUME_ITS_TRUE(style.handle()->bg == FOSSIL_FI_COLOR_DEFAULT);
    ASSUME_ITS_TRUE(style.handle()->attrs == FOSSIL_FI_ATTR_NONE);
}

// Test: Style setters update colour and attribute values
FOSSIL_TEST(cpp_test_style_setters) {
    fossil::fi::Style style;
    style.set_fg(FOSSIL_FI_COLOR_RED);
    style.set_bg(FOSSIL_FI_COLOR_BLUE);
    style.set_attr(FOSSIL_FI_ATTR_BOLD);
    style.add_attr(FOSSIL_FI_ATTR_UNDERLINE);

    ASSUME_ITS_TRUE(style.handle()->fg == FOSSIL_FI_COLOR_RED);
    ASSUME_ITS_TRUE(style.handle()->bg == FOSSIL_FI_COLOR_BLUE);
    ASSUME_ITS_TRUE((style.handle()->attrs & FOSSIL_FI_ATTR_BOLD) != 0);
    ASSUME_ITS_TRUE((style.handle()->attrs & FOSSIL_FI_ATTR_UNDERLINE) != 0);
}

// Test: A Style is converted to an ANSI sequence
FOSSIL_TEST(cpp_test_style_to_ansi) {
    fossil::fi::Style style;
    style.set_fg(FOSSIL_FI_COLOR_RED);
    style.set_bg(FOSSIL_FI_COLOR_BLUE);
    style.add_attr(FOSSIL_FI_ATTR_BOLD);

    char buffer[64] = {0};
    int32_t result = style.to_ansi(buffer, sizeof(buffer));

    ASSUME_ITS_TRUE(result > 0);
    ASSUME_ITS_TRUE((size_t)result < sizeof(buffer));
    ASSUME_ITS_TRUE(buffer[0] == '\033');
    ASSUME_ITS_TRUE(strstr(buffer, "31") != NULL);
    ASSUME_ITS_TRUE(strstr(buffer, "44") != NULL);
}

// Test: Markup parsing populates a Style object
FOSSIL_TEST(cpp_test_style_parse_markup) {
    fossil::fi::Style style;
    const char *markup = "{red,bold}";
    int32_t result = fossil::fi::Style::parse_markup(markup, style);

    ASSUME_ITS_TRUE(result == (int32_t)strlen(markup));
    ASSUME_ITS_TRUE(style.handle()->fg == FOSSIL_FI_COLOR_RED);
    ASSUME_ITS_TRUE((style.handle()->attrs & FOSSIL_FI_ATTR_BOLD) != 0);
}

// Test: Style exposes mutable and read-only handles
FOSSIL_TEST(cpp_test_style_handle) {
    fossil::fi::Style style;
    fossil_fi_style_t *mutable_handle = style.handle();
    mutable_handle->fg = FOSSIL_FI_COLOR_GREEN;

    const fossil::fi::Style& const_style = style;
    const fossil_fi_style_t *readonly_handle = const_style.handle();
    ASSUME_ITS_TRUE(readonly_handle->fg == FOSSIL_FI_COLOR_GREEN);
}

// * * * * * * * * * * * * * * * * * * * * * * * *
// * Fossil Logic Test Pool
// * * * * * * * * * * * * * * * * * * * * * * * *
FOSSIL_TEST_GROUP(cpp_style_tests) {
    FOSSIL_ADD_TEST(cpp_style_suite, cpp_test_style_reset);
    FOSSIL_ADD_TEST(cpp_style_suite, cpp_test_style_setters);
    FOSSIL_ADD_TEST(cpp_style_suite, cpp_test_style_to_ansi);
    FOSSIL_ADD_TEST(cpp_style_suite, cpp_test_style_parse_markup);
    FOSSIL_ADD_TEST(cpp_style_suite, cpp_test_style_handle);

    FOSSIL_ADD_SUITE(cpp_style_suite);
}
