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
FOSSIL_SUITE(cpp_window_suite);

// Setup function for the test suite
FOSSIL_SETUP(cpp_window_suite) {
    // Setup code here
}

// Teardown function for the test suite
FOSSIL_TEARDOWN(cpp_window_suite) {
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
FOSSIL_TEST(cpp_test_window_create) {
    fossil::fi::Window win(2, 3, 12, 8, "sample", true);
    fossil_fi_window_t* handle = win.handle();

    ASSUME_ITS_TRUE(handle != NULL);
    ASSUME_ITS_TRUE(handle->x == 2 && handle->y == 3);
    ASSUME_ITS_TRUE(handle->width == 12 && handle->height == 8);
    ASSUME_ITS_TRUE(handle->border);
    ASSUME_ITS_TRUE(handle->title != NULL && strcmp(handle->title, "sample") == 0);
    ASSUME_ITS_TRUE(win.content() != NULL);
    ASSUME_ITS_TRUE(win.content() == handle->content);
}

// Test: Creating a window without a border or title
FOSSIL_TEST(cpp_test_window_create_plain) {
    fossil::fi::Window win(0, 0, 10, 5, "", false);

    ASSUME_ITS_FALSE(win.handle()->border);
    ASSUME_ITS_TRUE(win.content() != NULL);
}

// Test: Moving a window updates its screen position
FOSSIL_TEST(cpp_test_window_move) {
    fossil::fi::Window win(1, 2, 10, 6, "", false);

    win.move(7, 9);

    ASSUME_ITS_TRUE(win.handle()->x == 7 && win.handle()->y == 9);
    ASSUME_ITS_TRUE(win.handle()->width == 10 && win.handle()->height == 6);
}

// Test: Resizing a window updates its dimensions and content buffer
FOSSIL_TEST(cpp_test_window_resize) {
    fossil::fi::Window win(0, 0, 10, 6, "", true);

    win.resize(14, 9);

    ASSUME_ITS_TRUE(win.handle()->width == 14 && win.handle()->height == 9);
    ASSUME_ITS_TRUE(win.content() != NULL);
}

// * * * * * * * * * * * * * * * * * * * * * * * *
// * Fossil Logic Test Pool
// * * * * * * * * * * * * * * * * * * * * * * * *
FOSSIL_TEST_GROUP(cpp_window_tests) {
    FOSSIL_ADD_TEST(cpp_window_suite, cpp_test_window_create);
    FOSSIL_ADD_TEST(cpp_window_suite, cpp_test_window_create_plain);
    FOSSIL_ADD_TEST(cpp_window_suite, cpp_test_window_move);
    FOSSIL_ADD_TEST(cpp_window_suite, cpp_test_window_resize);

    FOSSIL_ADD_SUITE(cpp_window_suite);
}
