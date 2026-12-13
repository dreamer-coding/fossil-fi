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
FOSSIL_SUITE(c_window_suite);

// Setup function for the test suite
FOSSIL_SETUP(c_window_suite) {
    // Setup code here
}

// Teardown function for the test suite
FOSSIL_TEARDOWN(c_window_suite) {
    // Teardown code here
}

// * * * * * * * * * * * * * * * * * * * * * * * *
// * Fossil Logic Test Cases
// * * * * * * * * * * * * * * * * * * * * * * * *
// The test cases below are provided as samples, inspired
// by the Meson build system's approach of using test cases
// as samples for library usage.
// * * * * * * * * * * * * * * * * * * * * * * * *

// Test: Window creation and content access
FOSSIL_TEST(c_test_window_create) {
    fossil_fi_window_t win;
    int32_t result = fossil_fi_window_create(&win, 2, 3, 12, 8, "sample", true);

    ASSUME_ITS_TRUE(result == 0);
    ASSUME_ITS_TRUE(win.x == 2 && win.y == 3);
    ASSUME_ITS_TRUE(win.width == 12 && win.height == 8);
    ASSUME_ITS_TRUE(win.border);
    ASSUME_ITS_TRUE(win.title != NULL && strcmp(win.title, "sample") == 0);
    ASSUME_ITS_TRUE(fossil_fi_window_content(&win) != NULL);
    ASSUME_ITS_TRUE(fossil_fi_window_content(&win) == win.content);

    fossil_fi_window_destroy(&win);
}

// Test: Creating a window without a border or title
FOSSIL_TEST(c_test_window_create_plain) {
    fossil_fi_window_t win;
    int32_t result = fossil_fi_window_create(&win, 0, 0, 10, 5, NULL, false);

    ASSUME_ITS_TRUE(result == 0);
    ASSUME_ITS_FALSE(win.border);
    ASSUME_ITS_TRUE(win.title == NULL);
    ASSUME_ITS_TRUE(fossil_fi_window_content(&win) != NULL);

    fossil_fi_window_destroy(&win);
}

// Test: Moving a window updates its screen position
FOSSIL_TEST(c_test_window_move) {
    fossil_fi_window_t win;
    ASSUME_ITS_TRUE(fossil_fi_window_create(&win, 1, 2, 10, 6, NULL, false) == 0);

    fossil_fi_window_move(&win, 7, 9);

    ASSUME_ITS_TRUE(win.x == 7 && win.y == 9);
    ASSUME_ITS_TRUE(win.width == 10 && win.height == 6);
    fossil_fi_window_destroy(&win);
}

// Test: Resizing a window updates its dimensions and content buffer
FOSSIL_TEST(c_test_window_resize) {
    fossil_fi_window_t win;
    ASSUME_ITS_TRUE(fossil_fi_window_create(&win, 0, 0, 10, 6, NULL, true) == 0);

    fossil_fi_window_resize(&win, 14, 9);

    ASSUME_ITS_TRUE(win.width == 14 && win.height == 9);
    ASSUME_ITS_TRUE(fossil_fi_window_content(&win) != NULL);
    fossil_fi_window_destroy(&win);
}

// * * * * * * * * * * * * * * * * * * * * * * * *
// * Fossil Logic Test Pool
// * * * * * * * * * * * * * * * * * * * * * * * *
FOSSIL_TEST_GROUP(c_window_tests) {
    FOSSIL_ADD_TEST(c_window_suite, c_test_window_create);
    FOSSIL_ADD_TEST(c_window_suite, c_test_window_create_plain);
    FOSSIL_ADD_TEST(c_window_suite, c_test_window_move);
    FOSSIL_ADD_TEST(c_window_suite, c_test_window_resize);

    FOSSIL_ADD_SUITE(c_window_suite);
}
