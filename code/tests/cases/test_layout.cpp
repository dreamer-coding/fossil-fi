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
FOSSIL_SUITE(cpp_layout_suite);

// Setup function for the test suite
FOSSIL_SETUP(cpp_layout_suite) {
    // Setup code here
}

// Teardown function for the test suite
FOSSIL_TEARDOWN(cpp_layout_suite) {
    // Teardown code here
}

// * * * * * * * * * * * * * * * * * * * * * * * *
// * Fossil Logic Test Cases
// * * * * * * * * * * * * * * * * * * * * * * * *
// The test cases below are provided as samples, inspired
// by the Meson build system's approach of using test cases
// as samples for library usage.
// * * * * * * * * * * * * * * * * * * * * * * * *

// Test: Creating a layout stores its kind and bounds.
FOSSIL_TEST(cpp_test_layout_create) {
    fossil::fi::Layout layout(FOSSIL_FI_LAYOUT_HORIZONTAL, 2, 3, 40, 10);
    fossil_fi_layout_t* handle = layout.handle();

    ASSUME_NOT_CNULL(handle);
    ASSUME_ITS_EQUAL_I32(handle->kind, FOSSIL_FI_LAYOUT_HORIZONTAL);
    ASSUME_ITS_EQUAL_I32(handle->x, 2);
    ASSUME_ITS_EQUAL_I32(handle->y, 3);
    ASSUME_ITS_EQUAL_I32(handle->width, 40);
    ASSUME_ITS_EQUAL_I32(handle->height, 10);
}

// Test: Adding children stores their pointers in insertion order.
FOSSIL_TEST(cpp_test_layout_add) {
    fossil::fi::Layout layout(FOSSIL_FI_LAYOUT_HORIZONTAL, 0, 0, 20, 5);
    fossil_fi_widget_t first = {};
    fossil_fi_widget_t second = {};

    layout.add(&first);
    layout.add(&second);
    fossil_fi_layout_t* handle = layout.handle();

    ASSUME_NOT_CNULL(handle);
    ASSUME_ITS_EQUAL_SIZE(handle->child_count, 2);
    ASSUME_ITS_EQUAL_PTR(handle->children[0], &first);
    ASSUME_ITS_EQUAL_PTR(handle->children[1], &second);
}

// Test: Reflow can be invoked for horizontal and vertical layouts.
FOSSIL_TEST(cpp_test_layout_reflow_linear) {
    fossil::fi::Layout horizontal(FOSSIL_FI_LAYOUT_HORIZONTAL, 1, 2, 30, 8);
    fossil::fi::Layout vertical(FOSSIL_FI_LAYOUT_VERTICAL, 3, 4, 12, 24);
    fossil_fi_widget_t horizontal_child = {};
    fossil_fi_widget_t vertical_child = {};

    horizontal.add(&horizontal_child);
    vertical.add(&vertical_child);

    horizontal.reflow();
    vertical.reflow();

    ASSUME_ITS_EQUAL_SIZE(horizontal.handle()->child_count, 1);
    ASSUME_ITS_EQUAL_SIZE(vertical.handle()->child_count, 1);
}

// Test: Grid layouts retain their column configuration through reflow.
FOSSIL_TEST(cpp_test_layout_reflow_grid) {
    fossil::fi::Layout layout(FOSSIL_FI_LAYOUT_GRID, 0, 0, 20, 10);
    fossil_fi_widget_t first = {};
    fossil_fi_widget_t second = {};

    layout.handle()->columns = 2;
    layout.handle()->gap = 1;
    layout.add(&first);
    layout.add(&second);
    layout.reflow();

    ASSUME_ITS_EQUAL_I32(layout.handle()->kind, FOSSIL_FI_LAYOUT_GRID);
    ASSUME_ITS_EQUAL_I32(layout.handle()->columns, 2);
    ASSUME_ITS_EQUAL_SIZE(layout.handle()->child_count, 2);
}

// * * * * * * * * * * * * * * * * * * * * * * * *
// * Fossil Logic Test Pool
// * * * * * * * * * * * * * * * * * * * * * * * *
FOSSIL_TEST_GROUP(cpp_layout_tests) {
    FOSSIL_ADD_TEST(cpp_layout_suite, cpp_test_layout_create);
    FOSSIL_ADD_TEST(cpp_layout_suite, cpp_test_layout_add);
    FOSSIL_ADD_TEST(cpp_layout_suite, cpp_test_layout_reflow_linear);
    FOSSIL_ADD_TEST(cpp_layout_suite, cpp_test_layout_reflow_grid);

    FOSSIL_ADD_SUITE(cpp_layout_suite);
}
