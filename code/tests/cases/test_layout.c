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
FOSSIL_SUITE(c_layout_suite);

// Setup function for the test suite
FOSSIL_SETUP(c_layout_suite) {
    // Setup code here
}

// Teardown function for the test suite
FOSSIL_TEARDOWN(c_layout_suite) {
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
FOSSIL_TEST(c_test_layout_create) {
    fossil_fi_layout_t layout = {0};

    fossil_fi_layout_create(&layout, FOSSIL_FI_LAYOUT_HORIZONTAL, 2, 3, 40, 10);

    ASSUME_ITS_EQUAL_I32(layout.kind, FOSSIL_FI_LAYOUT_HORIZONTAL);
    ASSUME_ITS_EQUAL_I32(layout.x, 2);
    ASSUME_ITS_EQUAL_I32(layout.y, 3);
    ASSUME_ITS_EQUAL_I32(layout.width, 40);
    ASSUME_ITS_EQUAL_I32(layout.height, 10);

    fossil_fi_layout_destroy(&layout);
}

// Test: Adding children stores their pointers in insertion order.
FOSSIL_TEST(c_test_layout_add) {
    fossil_fi_layout_t layout = {0};
    fossil_fi_widget_t first = {0};
    fossil_fi_widget_t second = {0};

    fossil_fi_layout_create(&layout, FOSSIL_FI_LAYOUT_HORIZONTAL, 0, 0, 20, 5);
    fossil_fi_layout_add(&layout, &first);
    fossil_fi_layout_add(&layout, &second);

    ASSUME_ITS_EQUAL_SIZE(layout.child_count, 2);
    ASSUME_ITS_EQUAL_PTR(layout.children[0], &first);
    ASSUME_ITS_EQUAL_PTR(layout.children[1], &second);

    fossil_fi_layout_destroy(&layout);
}

// Test: Reflow can be invoked for horizontal and vertical layouts.
FOSSIL_TEST(c_test_layout_reflow_linear) {
    fossil_fi_layout_t horizontal = {0};
    fossil_fi_layout_t vertical = {0};
    fossil_fi_widget_t horizontal_child = {0};
    fossil_fi_widget_t vertical_child = {0};

    fossil_fi_layout_create(&horizontal, FOSSIL_FI_LAYOUT_HORIZONTAL, 1, 2, 30, 8);
    fossil_fi_layout_create(&vertical, FOSSIL_FI_LAYOUT_VERTICAL, 3, 4, 12, 24);
    fossil_fi_layout_add(&horizontal, &horizontal_child);
    fossil_fi_layout_add(&vertical, &vertical_child);

    fossil_fi_layout_reflow(&horizontal);
    fossil_fi_layout_reflow(&vertical);

    ASSUME_ITS_EQUAL_SIZE(horizontal.child_count, 1);
    ASSUME_ITS_EQUAL_SIZE(vertical.child_count, 1);

    fossil_fi_layout_destroy(&horizontal);
    fossil_fi_layout_destroy(&vertical);
}

// Test: Grid layouts retain their column configuration through reflow.
FOSSIL_TEST(c_test_layout_reflow_grid) {
    fossil_fi_layout_t layout = {0};
    fossil_fi_widget_t first = {0};
    fossil_fi_widget_t second = {0};

    fossil_fi_layout_create(&layout, FOSSIL_FI_LAYOUT_GRID, 0, 0, 20, 10);
    layout.columns = 2;
    layout.gap = 1;
    fossil_fi_layout_add(&layout, &first);
    fossil_fi_layout_add(&layout, &second);
    fossil_fi_layout_reflow(&layout);

    ASSUME_ITS_EQUAL_I32(layout.kind, FOSSIL_FI_LAYOUT_GRID);
    ASSUME_ITS_EQUAL_I32(layout.columns, 2);
    ASSUME_ITS_EQUAL_SIZE(layout.child_count, 2);

    fossil_fi_layout_destroy(&layout);
}

// * * * * * * * * * * * * * * * * * * * * * * * *
// * Fossil Logic Test Pool
// * * * * * * * * * * * * * * * * * * * * * * * *
FOSSIL_TEST_GROUP(c_layout_tests) {
    FOSSIL_ADD_TEST(c_layout_suite, c_test_layout_create);
    FOSSIL_ADD_TEST(c_layout_suite, c_test_layout_add);
    FOSSIL_ADD_TEST(c_layout_suite, c_test_layout_reflow_linear);
    FOSSIL_ADD_TEST(c_layout_suite, c_test_layout_reflow_grid);

    FOSSIL_ADD_SUITE(c_layout_suite);
}
