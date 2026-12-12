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
FOSSIL_SUITE(cpp_event_suite);

// Setup function for the test suite
FOSSIL_SETUP(cpp_event_suite) {
    // Setup code here
}

// Teardown function for the test suite
FOSSIL_TEARDOWN(cpp_event_suite) {
    // Teardown code here
}

// * * * * * * * * * * * * * * * * * * * * * * * *
// * Fossil Logic Test Cases
// * * * * * * * * * * * * * * * * * * * * * * * *
// The test cases below are provided as samples, inspired
// by the Meson build system's approach of using test cases
// as samples for library usage.
// * * * * * * * * * * * * * * * * * * * * * * * *

// Test: Event::poll rejects an invalid terminal.
FOSSIL_TEST(cpp_test_event_class_poll_invalid_terminal) {
    fossil::fi::Terminal terminal;
    fossil_fi_event_t event = {0};

    ASSUME_ITS_TRUE(!fossil::fi::Event::poll(terminal, event));
}

// Test: Event::wait rejects an invalid terminal for both timeout modes.
FOSSIL_TEST(cpp_test_event_class_wait_invalid_terminal) {
    fossil::fi::Terminal terminal;
    fossil_fi_event_t event = {0};

    ASSUME_ITS_TRUE(!fossil::fi::Event::wait(terminal, event, 0));
    ASSUME_ITS_TRUE(!fossil::fi::Event::wait(terminal, event));
}

// Test: Event operations continue to reject an invalid terminal when interleaved.
FOSSIL_TEST(cpp_test_event_class_poll_wait_invalid_terminal_interleaved) {
    fossil::fi::Terminal terminal;
    fossil_fi_event_t event = {0};

    ASSUME_ITS_TRUE(!fossil::fi::Event::poll(terminal, event));
    ASSUME_ITS_TRUE(!fossil::fi::Event::wait(terminal, event, 0));
    ASSUME_ITS_TRUE(!fossil::fi::Event::poll(terminal, event));
}

// * * * * * * * * * * * * * * * * * * * * * * * *
// * Fossil Logic Test Pool
// * * * * * * * * * * * * * * * * * * * * * * * *
FOSSIL_TEST_GROUP(cpp_event_tests) {
    FOSSIL_ADD_TEST(cpp_event_suite, cpp_test_event_class_poll_invalid_terminal);
    FOSSIL_ADD_TEST(cpp_event_suite, cpp_test_event_class_wait_invalid_terminal);
    FOSSIL_ADD_TEST(cpp_event_suite, cpp_test_event_class_poll_wait_invalid_terminal_interleaved);

    FOSSIL_ADD_SUITE(cpp_event_suite);
}
