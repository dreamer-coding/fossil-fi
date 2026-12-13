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
FOSSIL_SUITE(cpp_terminal_suite);

// Setup function for the test suite
FOSSIL_SETUP(cpp_terminal_suite) {
    // Setup code here
}

// Teardown function for the test suite
FOSSIL_TEARDOWN(cpp_terminal_suite) {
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
FOSSIL_TEST(cpp_test_terminal_init_shutdown) {
    fossil::fi::Terminal terminal;

    ASSUME_ITS_TRUE(terminal.rows() > 0);
    ASSUME_ITS_TRUE(terminal.cols() > 0);
}

// Test: Querying the terminal size updates its dimensions.
FOSSIL_TEST(cpp_test_terminal_query_size) {
    fossil::fi::Terminal terminal;
    int32_t result = terminal.query_size();
    ASSUME_ITS_TRUE(result == 0);
    if (result == 0) {
        ASSUME_ITS_TRUE(terminal.rows() > 0);
        ASSUME_ITS_TRUE(terminal.cols() > 0);
    }
}

// Test: Raw mode and alternate-screen state can be entered and restored.
FOSSIL_TEST(cpp_test_terminal_modes) {
    fossil::fi::Terminal terminal;
    int32_t result = terminal.set_raw(true);
    ASSUME_ITS_TRUE(result == 0);
    if (result == 0) {
        result = terminal.set_raw(false);
        ASSUME_ITS_TRUE(result == 0);
    }

    result = terminal.set_alt_screen(true);
    ASSUME_ITS_TRUE(result == 0);
    if (result == 0) {
        result = terminal.set_alt_screen(false);
        ASSUME_ITS_TRUE(result == 0);
    }
}

// Test: Cursor visibility can be updated and empty writes succeed.
FOSSIL_TEST(cpp_test_terminal_cursor_and_writes) {
    fossil::fi::Terminal terminal;

    terminal.set_cursor_visible(false);
    ASSUME_ITS_TRUE(!terminal.handle()->cursor_visible);
    terminal.set_cursor_visible(true);
    ASSUME_ITS_TRUE(terminal.handle()->cursor_visible);

    ASSUME_ITS_TRUE(terminal.write("", 0) == 0);
    ASSUME_ITS_TRUE(terminal.puts("") == 0);
    ASSUME_ITS_TRUE(terminal.puts(std::string()) == 0);
}

// * * * * * * * * * * * * * * * * * * * * * * * *
// * Fossil Logic Test Pool
// * * * * * * * * * * * * * * * * * * * * * * * *
FOSSIL_TEST_GROUP(cpp_terminal_tests) {
    FOSSIL_ADD_TEST(cpp_terminal_suite, cpp_test_terminal_init_shutdown);
    FOSSIL_ADD_TEST(cpp_terminal_suite, cpp_test_terminal_query_size);
    FOSSIL_ADD_TEST(cpp_terminal_suite, cpp_test_terminal_modes);
    FOSSIL_ADD_TEST(cpp_terminal_suite, cpp_test_terminal_cursor_and_writes);

    FOSSIL_ADD_SUITE(cpp_terminal_suite);
}
