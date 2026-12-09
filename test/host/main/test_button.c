// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Theannor
#include "unity.h"
#include "button_debounce.h"
#include "button_input.h"
#include "Mockgpio.h"

#define DEBOUNCE_MS 40

// --- Entprellen ---

static void test_press_counts_after_debounce_time(void)
{
    button_debounce_t b;
    button_debounce_init(&b, false, 0);
    TEST_ASSERT_FALSE(button_debounce_update(&b, true, 100, DEBOUNCE_MS));
    TEST_ASSERT_FALSE(button_debounce_update(&b, true, 139, DEBOUNCE_MS));
    TEST_ASSERT_TRUE(button_debounce_update(&b, true, 140, DEBOUNCE_MS));
    // Gehalten: nur einmal
    TEST_ASSERT_FALSE(button_debounce_update(&b, true, 150, DEBOUNCE_MS));
    TEST_ASSERT_FALSE(button_debounce_update(&b, true, 2000, DEBOUNCE_MS));
}

static void test_release_and_press_again_counts_again(void)
{
    button_debounce_t b;
    button_debounce_init(&b, false, 0);
    button_debounce_update(&b, true, 0, DEBOUNCE_MS);
    TEST_ASSERT_TRUE(button_debounce_update(&b, true, 40, DEBOUNCE_MS));
    // Loslassen zählt nicht als Druck
    TEST_ASSERT_FALSE(button_debounce_update(&b, false, 50, DEBOUNCE_MS));
    TEST_ASSERT_FALSE(button_debounce_update(&b, false, 100, DEBOUNCE_MS));
    TEST_ASSERT_FALSE(b.stable);
    TEST_ASSERT_FALSE(button_debounce_update(&b, true, 110, DEBOUNCE_MS));
    TEST_ASSERT_TRUE(button_debounce_update(&b, true, 150, DEBOUNCE_MS));
}

static void test_bouncing_restarts_debounce_time(void)
{
    button_debounce_t b;
    button_debounce_init(&b, false, 0);
    button_debounce_update(&b, true, 0, DEBOUNCE_MS);
    button_debounce_update(&b, false, 20, DEBOUNCE_MS);
    button_debounce_update(&b, true, 30, DEBOUNCE_MS);
    TEST_ASSERT_FALSE(button_debounce_update(&b, true, 60, DEBOUNCE_MS));
    TEST_ASSERT_TRUE(button_debounce_update(&b, true, 70, DEBOUNCE_MS));
}

static void test_short_glitch_is_ignored(void)
{
    button_debounce_t b;
    button_debounce_init(&b, false, 0);
    for (uint32_t t = 0; t < 1000; t += 10) {
        // Alle 10 ms wechselnd: nie 40 ms stabil
        TEST_ASSERT_FALSE(button_debounce_update(&b, (t / 10) % 2 == 0, t, DEBOUNCE_MS));
    }
}

static void test_held_at_start_needs_new_press(void)
{
    button_debounce_t b;
    button_debounce_init(&b, true, 0);
    TEST_ASSERT_FALSE(button_debounce_update(&b, true, 100, DEBOUNCE_MS));
    button_debounce_update(&b, false, 200, DEBOUNCE_MS);
    button_debounce_update(&b, false, 240, DEBOUNCE_MS);
    button_debounce_update(&b, true, 300, DEBOUNCE_MS);
    TEST_ASSERT_TRUE(button_debounce_update(&b, true, 340, DEBOUNCE_MS));
}

static void test_debounce_survives_tick_overflow(void)
{
    button_debounce_t b;
    button_debounce_init(&b, false, UINT32_MAX - 100);
    button_debounce_update(&b, true, UINT32_MAX - 10, DEBOUNCE_MS);
    TEST_ASSERT_TRUE(button_debounce_update(&b, true, 30, DEBOUNCE_MS));
}

// --- GPIO ---

static gpio_config_t s_cfg;
static esp_err_t capture_config(const gpio_config_t *cfg, int calls)
{
    (void)calls;
    s_cfg = *cfg;
    return ESP_OK;
}

static void test_init_sets_input_with_pull_up(void)
{
    gpio_config_Stub(capture_config);
    TEST_ASSERT_EQUAL(ESP_OK, button_input_init(4));
    TEST_ASSERT_EQUAL_UINT64(1ULL << 4, s_cfg.pin_bit_mask);
    TEST_ASSERT_EQUAL(GPIO_MODE_INPUT, s_cfg.mode);
    TEST_ASSERT_EQUAL(GPIO_PULLUP_ENABLE, s_cfg.pull_up_en);
    TEST_ASSERT_EQUAL(GPIO_PULLDOWN_DISABLE, s_cfg.pull_down_en);
    TEST_ASSERT_EQUAL(GPIO_INTR_DISABLE, s_cfg.intr_type);
}

static void test_init_passes_error_on(void)
{
    gpio_config_ExpectAnyArgsAndReturn(ESP_ERR_INVALID_ARG);
    TEST_ASSERT_EQUAL(ESP_ERR_INVALID_ARG, button_input_init(4));
}

static void test_init_rejects_invalid_gpio(void)
{
    // Ohne Aufruf von gpio_config (der Mock würde sonst scheitern)
    TEST_ASSERT_EQUAL(ESP_ERR_INVALID_ARG, button_input_init(-1));
    TEST_ASSERT_EQUAL(ESP_ERR_INVALID_ARG, button_input_init(64));
}

static void test_pressed_means_low_level(void)
{
    gpio_get_level_ExpectAndReturn(4, 0);
    TEST_ASSERT_TRUE(button_input_is_pressed(4));
    gpio_get_level_ExpectAndReturn(4, 1);
    TEST_ASSERT_FALSE(button_input_is_pressed(4));
}

void run_button_tests(void)
{
    RUN_TEST(test_press_counts_after_debounce_time);
    RUN_TEST(test_release_and_press_again_counts_again);
    RUN_TEST(test_bouncing_restarts_debounce_time);
    RUN_TEST(test_short_glitch_is_ignored);
    RUN_TEST(test_held_at_start_needs_new_press);
    RUN_TEST(test_debounce_survives_tick_overflow);
    RUN_TEST(test_init_sets_input_with_pull_up);
    RUN_TEST(test_init_passes_error_on);
    RUN_TEST(test_init_rejects_invalid_gpio);
    RUN_TEST(test_pressed_means_low_level);
}
