// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Theannor
#include "unity.h"
#include "button_press.h"

#define LONG_MS 3000

static void test_short_press_reported_on_release(void)
{
    button_press_t p;
    button_press_init(&p, false, 0);
    TEST_ASSERT_EQUAL(BUTTON_EVENT_NONE, button_press_update(&p, true, 100, LONG_MS));
    // Während des Drückens noch nichts
    TEST_ASSERT_EQUAL(BUTTON_EVENT_NONE, button_press_update(&p, true, 500, LONG_MS));
    TEST_ASSERT_EQUAL(BUTTON_EVENT_SHORT, button_press_update(&p, false, 600, LONG_MS));
    // Danach nichts mehr
    TEST_ASSERT_EQUAL(BUTTON_EVENT_NONE, button_press_update(&p, false, 700, LONG_MS));
}

static void test_long_press_reported_once_while_held(void)
{
    button_press_t p;
    button_press_init(&p, false, 0);
    button_press_update(&p, true, 1000, LONG_MS);
    TEST_ASSERT_EQUAL(BUTTON_EVENT_NONE, button_press_update(&p, true, 3999, LONG_MS));
    TEST_ASSERT_EQUAL(BUTTON_EVENT_LONG, button_press_update(&p, true, 4000, LONG_MS));
    TEST_ASSERT_EQUAL(BUTTON_EVENT_NONE, button_press_update(&p, true, 9000, LONG_MS));
    // Loslassen nach dem Langdruck ist kein kurzer Druck
    TEST_ASSERT_EQUAL(BUTTON_EVENT_NONE, button_press_update(&p, false, 9100, LONG_MS));
}

static void test_release_just_before_long_is_short(void)
{
    button_press_t p;
    button_press_init(&p, false, 0);
    button_press_update(&p, true, 0, LONG_MS);
    TEST_ASSERT_EQUAL(BUTTON_EVENT_NONE, button_press_update(&p, true, LONG_MS - 1, LONG_MS));
    TEST_ASSERT_EQUAL(BUTTON_EVENT_SHORT, button_press_update(&p, false, LONG_MS, LONG_MS));
}

static void test_held_at_start_is_ignored(void)
{
    // z. B. der Druck, der aus dem Deep Sleep geweckt hat
    button_press_t p;
    button_press_init(&p, true, 0);
    TEST_ASSERT_EQUAL(BUTTON_EVENT_NONE, button_press_update(&p, true, 10000, LONG_MS));
    TEST_ASSERT_EQUAL(BUTTON_EVENT_NONE, button_press_update(&p, false, 10100, LONG_MS));
    // Der nächste Druck zählt wieder
    button_press_update(&p, true, 11000, LONG_MS);
    TEST_ASSERT_EQUAL(BUTTON_EVENT_SHORT, button_press_update(&p, false, 11200, LONG_MS));
}

static void test_new_press_after_long_press_counts(void)
{
    button_press_t p;
    button_press_init(&p, false, 0);
    button_press_update(&p, true, 0, LONG_MS);
    TEST_ASSERT_EQUAL(BUTTON_EVENT_LONG, button_press_update(&p, true, LONG_MS, LONG_MS));
    button_press_update(&p, false, 5000, LONG_MS);
    button_press_update(&p, true, 6000, LONG_MS);
    TEST_ASSERT_EQUAL(BUTTON_EVENT_LONG, button_press_update(&p, true, 6000 + LONG_MS, LONG_MS));
}

static void test_long_press_survives_tick_overflow(void)
{
    button_press_t p;
    button_press_init(&p, false, 0);
    button_press_update(&p, true, UINT32_MAX - 1000, LONG_MS);
    TEST_ASSERT_EQUAL(BUTTON_EVENT_NONE, button_press_update(&p, true, 1000, LONG_MS));
    TEST_ASSERT_EQUAL(BUTTON_EVENT_LONG, button_press_update(&p, true, 2000, LONG_MS));
}

void run_button_press_tests(void)
{
    RUN_TEST(test_short_press_reported_on_release);
    RUN_TEST(test_long_press_reported_once_while_held);
    RUN_TEST(test_release_just_before_long_is_short);
    RUN_TEST(test_held_at_start_is_ignored);
    RUN_TEST(test_new_press_after_long_press_counts);
    RUN_TEST(test_long_press_survives_tick_overflow);
}
