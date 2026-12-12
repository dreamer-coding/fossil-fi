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
FOSSIL_SUITE(c_terminal_suite);

// Setup function for the test suite
FOSSIL_SETUP(c_terminal_suite) {
    // Setup code here
}

// Teardown function for the test suite
FOSSIL_TEARDOWN(c_terminal_suite) {
    // Teardown code here
}

// * * * * * * * * * * * * * * * * * * * * * * * *
// * Fossil Logic Test Cases
// * * * * * * * * * * * * * * * * * * * * * * * *
// The test cases below are provided as samples, inspired
// by the Meson build system's approach of using test cases
// as samples for library usage.
// * * * * * * * * * * * * * * * * * * * * * * * *

// Test: Initialising a terminal queries its dimensions and shutdown is safe.
FOSSIL_TEST(c_test_terminal_init_shutdown) {
    fossil_fi_terminal_t terminal = {0};
    int32_t result = fossil_fi_terminal_init(&terminal);

    ASSUME_ITS_TRUE(result == 0);
    if (result != 0) {
        return;
    }

    ASSUME_ITS_TRUE(terminal.rows > 0);
    ASSUME_ITS_TRUE(terminal.cols > 0);
    fossil_fi_terminal_shutdown(&terminal);
}

// Test: Querying the terminal size updates its dimensions.
FOSSIL_TEST(c_test_terminal_query_size) {
    fossil_fi_terminal_t terminal = {0};
    int32_t result = fossil_fi_terminal_init(&terminal);

    ASSUME_ITS_TRUE(result == 0);
    if (result != 0) {
        return;
    }

    result = fossil_fi_terminal_query_size(&terminal);
    ASSUME_ITS_TRUE(result == 0);
    if (result == 0) {
        ASSUME_ITS_TRUE(terminal.rows > 0);
        ASSUME_ITS_TRUE(terminal.cols > 0);
    }
    fossil_fi_terminal_shutdown(&terminal);
}

// Test: Raw mode and alternate-screen state can be entered and restored.
FOSSIL_TEST(c_test_terminal_modes) {
    fossil_fi_terminal_t terminal = {0};
    int32_t result = fossil_fi_terminal_init(&terminal);

    ASSUME_ITS_TRUE(result == 0);
    if (result != 0) {
        return;
    }

    result = fossil_fi_terminal_set_raw(&terminal, true);
    ASSUME_ITS_TRUE(result == 0);
    // Some environments report success without enabling raw mode (for example,
    // when the process is not attached to a terminal). Restore only if enabled.
    if (result == 0 && terminal.raw_mode) {
        result = fossil_fi_terminal_set_raw(&terminal, false);
        ASSUME_ITS_TRUE(result == 0);
        ASSUME_ITS_TRUE(!terminal.raw_mode);
    }

    result = fossil_fi_terminal_set_alt_screen(&terminal, true);
    ASSUME_ITS_TRUE(result == 0);
    if (result == 0) {
        ASSUME_ITS_TRUE(terminal.alt_screen);
        result = fossil_fi_terminal_set_alt_screen(&terminal, false);
        ASSUME_ITS_TRUE(result == 0);
        ASSUME_ITS_TRUE(!terminal.alt_screen);
    }

    fossil_fi_terminal_shutdown(&terminal);
}

// Test: Cursor visibility can be updated and empty writes succeed.
FOSSIL_TEST(c_test_terminal_cursor_and_writes) {
    fossil_fi_terminal_t terminal = {0};
    int32_t result = fossil_fi_terminal_init(&terminal);

    ASSUME_ITS_TRUE(result == 0);
    if (result != 0) {
        return;
    }

    fossil_fi_terminal_set_cursor_visible(&terminal, false);
    ASSUME_ITS_TRUE(!terminal.cursor_visible);
    fossil_fi_terminal_set_cursor_visible(&terminal, true);
    ASSUME_ITS_TRUE(terminal.cursor_visible);

    ASSUME_ITS_TRUE(fossil_fi_terminal_write(&terminal, "", 0) == 0);
    ASSUME_ITS_TRUE(fossil_fi_terminal_puts(&terminal, "") == 0);
    fossil_fi_terminal_shutdown(&terminal);
}

// Test: Cursor movement and screen clearing are safe terminal operations.
FOSSIL_TEST(c_test_terminal_cursor_and_clear) {
    fossil_fi_terminal_t terminal = {0};
    int32_t result = fossil_fi_terminal_init(&terminal);

    ASSUME_ITS_TRUE(result == 0);
    if (result != 0) {
        return;
    }

    fossil_fi_terminal_move_cursor(&terminal, 1, 1);
    fossil_fi_terminal_clear(&terminal);
    fossil_fi_terminal_shutdown(&terminal);
}

// * * * * * * * * * * * * * * * * * * * * * * * *
// * Fossil Logic Test Pool
// * * * * * * * * * * * * * * * * * * * * * * * *
FOSSIL_TEST_GROUP(c_terminal_tests) {
    FOSSIL_ADD_TEST(c_terminal_suite, c_test_terminal_init_shutdown);
    FOSSIL_ADD_TEST(c_terminal_suite, c_test_terminal_query_size);
    FOSSIL_ADD_TEST(c_terminal_suite, c_test_terminal_modes);
    FOSSIL_ADD_TEST(c_terminal_suite, c_test_terminal_cursor_and_writes);
    FOSSIL_ADD_TEST(c_terminal_suite, c_test_terminal_cursor_and_clear);

    FOSSIL_ADD_SUITE(c_terminal_suite);
}
