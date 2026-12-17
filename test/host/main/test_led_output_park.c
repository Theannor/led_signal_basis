// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Theannor
#include "unity.h"
#include "led_output.h"
#include "Mockled_strip.h"
#include "Mockled_strip_spi.h"
#include "Mockgpio.h"

static int s_dummy_strip;
#define FAKE_HANDLE ((led_strip_handle_t)&s_dummy_strip)
#define DATA_GPIO 10

static esp_err_t new_spi_device_stub(const led_strip_config_t *led_config,
                                     const led_strip_spi_config_t *spi_config,
                                     led_strip_handle_t *ret_strip, int cmock_num_calls)
{
    (void)led_config;
    (void)spi_config;
    (void)cmock_num_calls;
    *ret_strip = FAKE_HANDLE;
    return ESP_OK;
}

static void init_ok(void)
{
    led_strip_new_spi_device_Stub(new_spi_device_stub);
    TEST_ASSERT_EQUAL(ESP_OK, led_output_init(DATA_GPIO, 24));
}

static gpio_config_t s_cfg;
static esp_err_t capture_config(const gpio_config_t *cfg, int calls)
{
    (void)calls;
    s_cfg = *cfg;
    return ESP_OK;
}

// Erwartet das Halten der Leitung auf low
static void expect_hold_low(void)
{
    gpio_config_Stub(capture_config);
    gpio_set_level_ExpectAndReturn(DATA_GPIO, 0, ESP_OK);
    gpio_hold_en_ExpectAndReturn(DATA_GPIO, ESP_OK);
    gpio_deep_sleep_hold_en_Expect();
}

static void test_park_clears_frees_and_holds_low(void)
{
    init_ok();
    led_strip_clear_ExpectAndReturn(FAKE_HANDLE, ESP_OK);
    led_strip_del_ExpectAndReturn(FAKE_HANDLE, ESP_OK);
    expect_hold_low();
    TEST_ASSERT_EQUAL(ESP_OK, led_output_park(DATA_GPIO));
    TEST_ASSERT_EQUAL_UINT64(1ULL << DATA_GPIO, s_cfg.pin_bit_mask);
    TEST_ASSERT_EQUAL(GPIO_MODE_OUTPUT, s_cfg.mode);
    TEST_ASSERT_EQUAL(GPIO_PULLUP_DISABLE, s_cfg.pull_up_en);
    TEST_ASSERT_EQUAL(GPIO_PULLDOWN_DISABLE, s_cfg.pull_down_en);
    // Strip ist danach frei
    led_color_t c = {0};
    TEST_ASSERT_EQUAL(ESP_ERR_INVALID_STATE, led_output_show(&c, 1));
}

static void test_park_without_strip_only_holds_line(void)
{
    expect_hold_low();
    TEST_ASSERT_EQUAL(ESP_OK, led_output_park(DATA_GPIO));
}

static void test_park_continues_after_clear_error(void)
{
    init_ok();
    led_strip_clear_ExpectAndReturn(FAKE_HANDLE, ESP_FAIL);
    led_strip_del_ExpectAndReturn(FAKE_HANDLE, ESP_OK);
    expect_hold_low();
    TEST_ASSERT_EQUAL(ESP_FAIL, led_output_park(DATA_GPIO));
}

static void test_park_stops_holding_on_gpio_error(void)
{
    gpio_config_ExpectAnyArgsAndReturn(ESP_ERR_INVALID_ARG);
    // Kein gpio_set_level, gpio_hold_en oder gpio_deep_sleep_hold_en
    TEST_ASSERT_EQUAL(ESP_ERR_INVALID_ARG, led_output_park(DATA_GPIO));
}

static void test_park_reports_hold_error(void)
{
    gpio_config_Stub(capture_config);
    gpio_set_level_ExpectAndReturn(DATA_GPIO, 0, ESP_OK);
    gpio_hold_en_ExpectAndReturn(DATA_GPIO, ESP_ERR_NOT_SUPPORTED);
    TEST_ASSERT_EQUAL(ESP_ERR_NOT_SUPPORTED, led_output_park(DATA_GPIO));
}

static void test_unpark_releases_hold(void)
{
    gpio_hold_dis_ExpectAndReturn(DATA_GPIO, ESP_OK);
    TEST_ASSERT_EQUAL(ESP_OK, led_output_unpark(DATA_GPIO));
    gpio_hold_dis_ExpectAndReturn(DATA_GPIO, ESP_ERR_NOT_SUPPORTED);
    TEST_ASSERT_EQUAL(ESP_ERR_NOT_SUPPORTED, led_output_unpark(DATA_GPIO));
}

void run_led_output_park_tests(void)
{
    RUN_TEST(test_park_clears_frees_and_holds_low);
    RUN_TEST(test_park_without_strip_only_holds_line);
    RUN_TEST(test_park_continues_after_clear_error);
    RUN_TEST(test_park_stops_holding_on_gpio_error);
    RUN_TEST(test_park_reports_hold_error);
    RUN_TEST(test_unpark_releases_hold);
}
