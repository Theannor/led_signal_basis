// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Theannor
#include <stdint.h>
#include <stdlib.h>
#include "unity.h"
#include "led_color.h"
#include "led_deco.h"

#define STEP_MS  30  // Takt der Deko-Anzeige auf dem Board

// "Zufall" 0: kleinste Werte aus jedem Bereich
static uint32_t zero_rand(void)
{
    return 0;
}

// Einfacher Pseudo-Zufall (LCG) für Läufe über viele Schritte
static uint32_t s_lcg;
static uint32_t lcg_rand(void)
{
    s_lcg = s_lcg * 1664525u + 1013904223u;
    return s_lcg >> 8;
}

static void assert_color(uint8_t r, uint8_t g, uint8_t b, led_color_t actual)
{
    TEST_ASSERT_EQUAL_UINT8(r, actual.r);
    TEST_ASSERT_EQUAL_UINT8(g, actual.g);
    TEST_ASSERT_EQUAL_UINT8(b, actual.b);
}

static void assert_same(led_color_t expected, led_color_t actual)
{
    assert_color(expected.r, expected.g, expected.b, actual);
}

static led_deco_t s_deco;
static led_color_t s_out[LED_CONFIG_COUNT_MAX];

// --- led_color_mix ---

static void test_mix_ends_give_inputs(void)
{
    led_color_t a = {.r = 10, .g = 20, .b = 30};
    led_color_t b = {.r = 200, .g = 100, .b = 0};
    assert_same(a, led_color_mix(a, b, 0));
    assert_same(b, led_color_mix(a, b, 255));
}

static void test_mix_rounds_between(void)
{
    // 255 * 128 / 255 = 128; 200 * 204 / 255 = 160; 200 * 51 / 255 = 40
    assert_color(128, 128, 128, led_color_mix((led_color_t){0}, (led_color_t){255, 255, 255}, 128));
    assert_color(160, 40, 100, led_color_mix((led_color_t){200, 0, 100}, (led_color_t){0, 200, 100}, 51));
}

// --- Start und Moduswechsel ---

static void test_boot_requested_needs_marker_and_software_reset(void)
{
    TEST_ASSERT_TRUE(led_deco_boot_requested(LED_DECO_BOOT_MARKER, true));
    TEST_ASSERT_FALSE(led_deco_boot_requested(LED_DECO_BOOT_MARKER, false));
    TEST_ASSERT_FALSE(led_deco_boot_requested(0, true));
    TEST_ASSERT_FALSE(led_deco_boot_requested(0xFFFFFFFF, true));
}

static void test_next_cycles_through_all_modes(void)
{
    TEST_ASSERT_EQUAL(LED_DECO_STARS, led_deco_next(LED_DECO_CANDLE));
    TEST_ASSERT_EQUAL(LED_DECO_EMBER, led_deco_next(LED_DECO_SNOW));
    // Nach dem letzten wieder der erste
    TEST_ASSERT_EQUAL(LED_DECO_CANDLE, led_deco_next(LED_DECO_EMBER));
    led_deco_mode_t mode = LED_DECO_CANDLE;
    for (int i = 0; i < LED_DECO_MODE_COUNT; i++) {
        mode = led_deco_next(mode);
    }
    TEST_ASSERT_EQUAL(LED_DECO_CANDLE, mode);
    TEST_ASSERT_EQUAL(6, LED_DECO_MODE_COUNT);
}

static void test_start_limits_count_and_mode(void)
{
    led_deco_start(&s_deco, LED_DECO_MODE_COUNT, 100, zero_rand);
    TEST_ASSERT_EQUAL(LED_DECO_CANDLE, s_deco.mode);
    TEST_ASSERT_EQUAL(LED_CONFIG_COUNT_MAX, s_deco.count);
    TEST_ASSERT_EQUAL_UINT32(0, s_deco.t_ms);
}

// --- Kerzenschein ---

static void test_candle_starts_warm(void)
{
    // Zufall 0: Helligkeit 190 von 255
    led_deco_start(&s_deco, LED_DECO_CANDLE, 3, zero_rand);
    led_deco_update(&s_deco, 0, 255, s_out);
    for (int i = 0; i < 3; i++) {
        assert_color(190, 89, 19, s_out[i]);
    }
}

// Läuft count LEDs über viele Schritte und prüft, dass sich kein Kanal
// je Schritt um mehr als max_step ändert (kein hartes Blinken)
static void assert_gentle(led_deco_mode_t mode, uint8_t brightness, uint8_t max_step)
{
    s_lcg = 12345;
    led_deco_start(&s_deco, mode, 16, lcg_rand);
    led_color_t prev[LED_CONFIG_COUNT_MAX];
    led_deco_update(&s_deco, 0, brightness, prev);
    for (int step = 0; step < 4000; step++) {
        led_deco_update(&s_deco, STEP_MS, brightness, s_out);
        for (int i = 0; i < 16; i++) {
            TEST_ASSERT_LESS_OR_EQUAL(max_step, abs(s_out[i].r - prev[i].r));
            TEST_ASSERT_LESS_OR_EQUAL(max_step, abs(s_out[i].g - prev[i].g));
            TEST_ASSERT_LESS_OR_EQUAL(max_step, abs(s_out[i].b - prev[i].b));
            prev[i] = s_out[i];
        }
    }
}

static void test_candle_flickers_gently_in_range(void)
{
    s_lcg = 1;
    led_deco_start(&s_deco, LED_DECO_CANDLE, 16, lcg_rand);
    for (int step = 0; step < 2000; step++) {
        led_deco_update(&s_deco, STEP_MS, 255, s_out);
        for (int i = 0; i < 16; i++) {
            TEST_ASSERT_GREATER_OR_EQUAL(190, s_out[i].r);
        }
    }
    // 65 Stufen in mindestens 250 ms -> höchstens 8 Stufen je 30 ms
    assert_gentle(LED_DECO_CANDLE, 255, 8);
}

static void test_brightness_limits_all_modes(void)
{
    for (int mode = 0; mode < LED_DECO_MODE_COUNT; mode++) {
        s_lcg = 7;
        led_deco_start(&s_deco, (led_deco_mode_t)mode, 16, lcg_rand);
        for (int step = 0; step < 3000; step++) {
            led_deco_update(&s_deco, STEP_MS, 25, s_out);
            for (int i = 0; i < 16; i++) {
                TEST_ASSERT_LESS_OR_EQUAL(25, s_out[i].r);
                TEST_ASSERT_LESS_OR_EQUAL(25, s_out[i].g);
                TEST_ASSERT_LESS_OR_EQUAL(25, s_out[i].b);
            }
        }
    }
}

static void test_all_modes_change_gently(void)
{
    for (int mode = 0; mode < LED_DECO_MODE_COUNT; mode++) {
        // Schnee: Flocke blendet je LED in 400 ms ein -> höchstens 20 Stufen je 30 ms
        assert_gentle((led_deco_mode_t)mode, 255, 20);
    }
}

// --- Goldene Sterne ---

static void test_star_fades_in_and_out(void)
{
    // Zufall 0: keine Wartezeit, Fadezeit 2000 ms, goldener Stern
    led_deco_start(&s_deco, LED_DECO_STARS, 2, zero_rand);
    led_deco_update(&s_deco, 0, 255, s_out);
    assert_color(110, 60, 22, s_out[0]);  // Grundton: Warmweiß mit 110/255
    led_deco_update(&s_deco, 2000, 255, s_out);
    assert_color(255, 170, 40, s_out[0]);  // Stern voll
    led_deco_update(&s_deco, 2000, 255, s_out);
    assert_color(110, 60, 22, s_out[1]);  // wieder Grundton, jetzt Pause
    TEST_ASSERT_EQUAL_UINT32(4000, s_deco.star[1].wait_ms);
}

// --- Bunte Lichterkette ---

static void test_string_groups_breathe_offset(void)
{
    led_deco_start(&s_deco, LED_DECO_STRING, 8, zero_rand);
    led_deco_update(&s_deco, 0, 255, s_out);
    assert_color(153, 0, 0, s_out[0]);   // Rot, tiefster Punkt (60 %)
    assert_color(0, 203, 0, s_out[1]);   // Grün, eine Viertelperiode weiter
    assert_same(s_out[0], s_out[4]);     // gleiche Gruppe, gleiche Farbe
    led_deco_update(&s_deco, 4000, 255, s_out);
    assert_color(255, 0, 0, s_out[0]);   // halbe Periode: Rot voll
}

// --- Rot-Gold-Grün ---

static void test_fade_runs_red_gold_green_and_back(void)
{
    led_deco_start(&s_deco, LED_DECO_FADE, 2, zero_rand);
    led_deco_update(&s_deco, 0, 255, s_out);
    assert_color(255, 0, 0, s_out[0]);
    led_deco_update(&s_deco, 10000, 255, s_out);
    assert_color(255, 75, 0, s_out[1]);  // halb zwischen Rot und Gold
    led_deco_update(&s_deco, 10000, 255, s_out);
    assert_color(255, 150, 0, s_out[0]);
    led_deco_update(&s_deco, 20000, 255, s_out);
    assert_color(0, 255, 0, s_out[0]);
    led_deco_update(&s_deco, 20000, 255, s_out);
    assert_color(255, 150, 0, s_out[0]);
    led_deco_update(&s_deco, 20000, 255, s_out);
    assert_color(255, 0, 0, s_out[0]);
}

// --- Schneefall ---

static void test_snow_flake_falls_from_last_led(void)
{
    const led_color_t base = led_color_scale((led_color_t){60, 100, 255}, 70);
    const led_color_t white = {255, 255, 255};
    led_deco_start(&s_deco, LED_DECO_SNOW, 4, zero_rand);
    led_deco_update(&s_deco, 0, 255, s_out);
    for (int i = 0; i < 4; i++) {
        assert_same(base, s_out[i]);
    }
    // Nach einem Schritt ist die Flocke voll an der letzten LED
    led_deco_update(&s_deco, 400, 255, s_out);
    assert_same(white, s_out[3]);
    assert_same(base, s_out[2]);
    // 200 ms später: Nachleuchten oben, Einblenden darunter
    led_deco_update(&s_deco, 200, 255, s_out);
    assert_same(led_color_mix(base, white, 212), s_out[3]);
    assert_same(led_color_mix(base, white, 127), s_out[2]);
    assert_same(base, s_out[0]);
    // Unten angekommen und nachgeleuchtet (4 * 400 + 1200 ms) -> Pause
    led_deco_update(&s_deco, 2200, 255, s_out);
    TEST_ASSERT_EQUAL_UINT32(2000, s_deco.flake_pause_ms);
    for (int i = 0; i < 4; i++) {
        assert_same(base, s_out[i]);
    }
    led_deco_update(&s_deco, 1999, 255, s_out);
    assert_same(base, s_out[3]);
}

// --- Kaminglut ---

static void test_ember_glows_red_to_orange(void)
{
    s_lcg = 99;
    led_deco_start(&s_deco, LED_DECO_EMBER, 16, lcg_rand);
    for (int step = 0; step < 2000; step++) {
        led_deco_update(&s_deco, STEP_MS, 255, s_out);
        for (int i = 0; i < 16; i++) {
            TEST_ASSERT_EQUAL_UINT8(0, s_out[i].b);
            TEST_ASSERT_GREATER_OR_EQUAL(90, s_out[i].r);
            TEST_ASSERT_LESS_THAN(s_out[i].r / 2, s_out[i].g);  // immer rot bis orange
        }
    }
}

static void test_ember_starts_dark_red(void)
{
    // Zufall 0: Helligkeit 90, reines Glut-Rot
    led_deco_start(&s_deco, LED_DECO_EMBER, 1, zero_rand);
    led_deco_update(&s_deco, 0, 255, s_out);
    assert_color(90, 7, 0, s_out[0]);
}

void run_led_deco_tests(void)
{
    RUN_TEST(test_mix_ends_give_inputs);
    RUN_TEST(test_mix_rounds_between);
    RUN_TEST(test_boot_requested_needs_marker_and_software_reset);
    RUN_TEST(test_next_cycles_through_all_modes);
    RUN_TEST(test_start_limits_count_and_mode);
    RUN_TEST(test_candle_starts_warm);
    RUN_TEST(test_candle_flickers_gently_in_range);
    RUN_TEST(test_brightness_limits_all_modes);
    RUN_TEST(test_all_modes_change_gently);
    RUN_TEST(test_star_fades_in_and_out);
    RUN_TEST(test_string_groups_breathe_offset);
    RUN_TEST(test_fade_runs_red_gold_green_and_back);
    RUN_TEST(test_snow_flake_falls_from_last_led);
    RUN_TEST(test_ember_glows_red_to_orange);
    RUN_TEST(test_ember_starts_dark_red);
}
