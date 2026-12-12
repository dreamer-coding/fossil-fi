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
FOSSIL_SUITE(c_event_suite);

// Setup function for the test suite
FOSSIL_SETUP(c_event_suite) {
    // Setup code here
}

// Teardown function for the test suite
FOSSIL_TEARDOWN(c_event_suite) {
    // Teardown code here
}

// * * * * * * * * * * * * * * * * * * * * * * * *
// * Fossil Logic Test Cases
// * * * * * * * * * * * * * * * * * * * * * * * *
// The test cases below are provided as samples, inspired
// by the Meson build system's approach of using test cases
// as samples for library usage.
// * * * * * * * * * * * * * * * * * * * * * * * *

// Test: Event types cover the supported event categories.
FOSSIL_TEST(c_test_event_types) {
    ASSUME_ITS_TRUE(FOSSIL_FI_EVENT_NONE == 0);
    ASSUME_ITS_TRUE(FOSSIL_FI_EVENT_KEY != FOSSIL_FI_EVENT_MOUSE);
    ASSUME_ITS_TRUE(FOSSIL_FI_EVENT_RESIZE != FOSSIL_FI_EVENT_TIMER);
}

// Test: A key event carries the key, character, and modifier state.
FOSSIL_TEST(c_test_event_key) {
    fossil_fi_event_t event = {0};

    event.type = FOSSIL_FI_EVENT_KEY;
    event.data.key.key = FOSSIL_FI_KEY_CHAR;
    event.data.key.codepoint = 'A';
    event.data.key.ctrl = true;
    event.data.key.alt = false;
    event.data.key.shift = true;

    ASSUME_ITS_TRUE(event.type == FOSSIL_FI_EVENT_KEY);
    ASSUME_ITS_TRUE(event.data.key.key == FOSSIL_FI_KEY_CHAR);
    ASSUME_ITS_TRUE(event.data.key.codepoint == 'A');
    ASSUME_ITS_TRUE(event.data.key.ctrl);
    ASSUME_ITS_TRUE(!event.data.key.alt);
    ASSUME_ITS_TRUE(event.data.key.shift);
}

// Test: Mouse, resize, and timer events expose their payload fields.
FOSSIL_TEST(c_test_event_payloads) {
    fossil_fi_event_t event = {0};

    event.type = FOSSIL_FI_EVENT_MOUSE;
    event.data.mouse.x = 12;
    event.data.mouse.y = 7;
    event.data.mouse.button = 1;
    event.data.mouse.pressed = true;
    ASSUME_ITS_TRUE(event.type == FOSSIL_FI_EVENT_MOUSE);
    ASSUME_ITS_TRUE(event.data.mouse.x == 12 && event.data.mouse.y == 7);
    ASSUME_ITS_TRUE(event.data.mouse.button == 1 && event.data.mouse.pressed);

    event.type = FOSSIL_FI_EVENT_RESIZE;
    event.data.resize.rows = 24;
    event.data.resize.cols = 80;
    ASSUME_ITS_TRUE(event.type == FOSSIL_FI_EVENT_RESIZE);
    ASSUME_ITS_TRUE(event.data.resize.rows == 24 && event.data.resize.cols == 80);

    event.type = FOSSIL_FI_EVENT_TIMER;
    event.data.timer.id = UINT64_C(42);
    ASSUME_ITS_TRUE(event.type == FOSSIL_FI_EVENT_TIMER);
    ASSUME_ITS_TRUE(event.data.timer.id == UINT64_C(42));
}

// Test: Polling and zero-timeout waiting reject a missing terminal.
FOSSIL_TEST(c_test_event_poll_invalid_terminal) {
    fossil_fi_event_t event = {0};

    ASSUME_ITS_TRUE(!fossil_fi_event_poll(NULL, &event));
    ASSUME_ITS_TRUE(!fossil_fi_event_wait(NULL, &event, 0));
}

// * * * * * * * * * * * * * * * * * * * * * * * *
// * Fossil Logic Test Pool
// * * * * * * * * * * * * * * * * * * * * * * * *
FOSSIL_TEST_GROUP(c_event_tests) {
    FOSSIL_ADD_TEST(c_event_suite, c_test_event_types);
    FOSSIL_ADD_TEST(c_event_suite, c_test_event_key);
    FOSSIL_ADD_TEST(c_event_suite, c_test_event_payloads);
    FOSSIL_ADD_TEST(c_event_suite, c_test_event_poll_invalid_terminal);

    FOSSIL_ADD_SUITE(c_event_suite);
}
