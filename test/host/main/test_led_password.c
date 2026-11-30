// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Theannor
#include <string.h>
#include "unity.h"
#include "led_password.h"

// Feste "Zufallsfolge" 0, 1, 2, 3, ... für reproduzierbare Tests
static uint32_t s_next;
static uint32_t fake_rand(void)
{
    return s_next++;
}

static void test_generate_follows_rng(void)
{
    char pw[LED_PASSWORD_LEN + 1];
    s_next = 0;
    led_password_generate(pw, fake_rand);
    TEST_ASSERT_EQUAL_STRING("rgbrgbrgbrgbrgbr", pw);
}

static void test_generate_gives_valid_password(void)
{
    char pw[LED_PASSWORD_LEN + 1];
    s_next = 12345;
    led_password_generate(pw, fake_rand);
    TEST_ASSERT_EQUAL_size_t(LED_PASSWORD_LEN, strlen(pw));
    TEST_ASSERT_TRUE(led_password_is_valid(pw));
}

static void test_is_valid_rejects_bad_input(void)
{
    TEST_ASSERT_FALSE(led_password_is_valid(NULL));
    TEST_ASSERT_FALSE(led_password_is_valid(""));
    TEST_ASSERT_FALSE(led_password_is_valid("rgbrgbrgbrgbrgb"));    // 15
    TEST_ASSERT_FALSE(led_password_is_valid("rgbrgbrgbrgbrgbrg"));  // 17
    TEST_ASSERT_FALSE(led_password_is_valid("rgbrgbrgbrgbrgbX"));
    TEST_ASSERT_FALSE(led_password_is_valid("RGBRGBRGBRGBRGBR"));
    TEST_ASSERT_TRUE(led_password_is_valid("bbbbbbbbbbbbbbbb"));
}

// Kurze Zeiten; Gruppe n (ab 1) dauert n * (4 + 3) + 20 + 4 * (10 + 5) + 20 ms,
// ein Durchlauf also 107 + 114 + 121 + 128 = 470 ms
static const led_password_timing_t s_timing = {
    .blink_ms = 4, .blink_gap_ms = 3, .pause_ms = 20, .letter_ms = 10, .gap_ms = 5,
};
#define CYCLE_MS  470
#define PW        "rgbbgrrgbrgbrgbb"

// Beginn der Gruppen im Durchlauf
static const uint32_t s_group_start[LED_PASSWORD_GROUPS] = {0, 107, 221, 342};

// Beginn des Buchstabens i im Durchlauf
static uint32_t letter_start(uint32_t i)
{
    uint32_t group = i / 4;
    return s_group_start[group] + (group + 1) * 7 + 20 + (i % 4) * 15;
}

static void expect_color(uint8_t r, uint8_t g, uint8_t b, led_color_t c)
{
    TEST_ASSERT_EQUAL_UINT8(r, c.r);
    TEST_ASSERT_EQUAL_UINT8(g, c.g);
    TEST_ASSERT_EQUAL_UINT8(b, c.b);
}

static void test_cycle_length(void)
{
    TEST_ASSERT_EQUAL_UINT32(CYCLE_MS, led_password_cycle_ms(&s_timing));
    TEST_ASSERT_EQUAL_UINT32(0, led_password_cycle_ms(NULL));
}

// Gruppe n beginnt mit n-mal weißem Blinken, danach Pause
static void test_color_blinks_group_number(void)
{
    for (uint32_t group = 0; group < LED_PASSWORD_GROUPS; group++) {
        uint32_t t = s_group_start[group];
        for (uint32_t blink = 0; blink <= group; blink++) {
            expect_color(255, 255, 255, led_password_color_at(PW, t, &s_timing));
            expect_color(255, 255, 255, led_password_color_at(PW, t + 3, &s_timing));
            expect_color(0, 0, 0, led_password_color_at(PW, t + 4, &s_timing));
            expect_color(0, 0, 0, led_password_color_at(PW, t + 6, &s_timing));
            t += 7;
        }
        for (uint32_t i = 0; i < 20; i++) {
            expect_color(0, 0, 0, led_password_color_at(PW, t + i, &s_timing));
        }
    }
}

static void test_color_shows_every_letter(void)
{
    for (uint32_t i = 0; i < LED_PASSWORD_LEN; i++) {
        uint32_t begin = letter_start(i);
        uint8_t r = PW[i] == 'r' ? 255 : 0;
        uint8_t g = PW[i] == 'g' ? 255 : 0;
        uint8_t b = PW[i] == 'b' ? 255 : 0;
        expect_color(r, g, b, led_password_color_at(PW, begin, &s_timing));
        expect_color(r, g, b, led_password_color_at(PW, begin + 9, &s_timing));
    }
}

// Gleiche Buchstaben hintereinander bleiben durch die Pause unterscheidbar
static void test_color_is_dark_after_every_letter(void)
{
    for (uint32_t i = 0; i < LED_PASSWORD_LEN; i++) {
        uint32_t end = letter_start(i) + 10;
        expect_color(0, 0, 0, led_password_color_at("rrrrrrrrrrrrrrrr", end, &s_timing));
        expect_color(0, 0, 0, led_password_color_at("rrrrrrrrrrrrrrrr", end + 4, &s_timing));
    }
}

// Nach dem letzten Buchstaben jeder Gruppe bleibt es bis zur nächsten dunkel
static void test_color_is_dark_after_every_group(void)
{
    for (uint32_t group = 0; group < LED_PASSWORD_GROUPS; group++) {
        uint32_t begin = letter_start(group * 4 + 3) + 10;
        for (uint32_t i = 0; i < 25; i++) {
            expect_color(0, 0, 0, led_password_color_at(PW, begin + i, &s_timing));
        }
        expect_color(255, 255, 255, led_password_color_at(PW, begin + 25, &s_timing));
    }
}

static void test_color_repeats_after_cycle(void)
{
    expect_color(0, 0, 0, led_password_color_at(PW, CYCLE_MS - 1, &s_timing));
    expect_color(255, 255, 255, led_password_color_at(PW, CYCLE_MS, &s_timing));
    expect_color(255, 0, 0, led_password_color_at(PW, 3 * CYCLE_MS + letter_start(0), &s_timing));
}

static void test_color_rejects_bad_input(void)
{
    led_password_timing_t zero = {0};
    expect_color(0, 0, 0, led_password_color_at(NULL, 0, &s_timing));
    expect_color(0, 0, 0, led_password_color_at("rgb", 0, &s_timing));
    expect_color(0, 0, 0, led_password_color_at(PW, 0, NULL));
    expect_color(0, 0, 0, led_password_color_at(PW, 0, &zero));
    // Jede einzelne Zeit von 0 ms ist ungültig; geprüft zu Zeiten, die sonst
    // sichtbar wären: über einen ganzen Durchlauf muss alles dunkel bleiben
    uint32_t *fields[5];
    led_password_timing_t t;
    fields[0] = &t.blink_ms;
    fields[1] = &t.blink_gap_ms;
    fields[2] = &t.pause_ms;
    fields[3] = &t.letter_ms;
    fields[4] = &t.gap_ms;
    for (size_t i = 0; i < 5; i++) {
        t = s_timing;
        *fields[i] = 0;
        for (uint32_t ms = 0; ms < CYCLE_MS; ms++) {
            expect_color(0, 0, 0, led_password_color_at(PW, ms, &t));
        }
    }
}

// Wird von test_main.c aufgerufen
void run_led_password_tests(void)
{
    RUN_TEST(test_generate_follows_rng);
    RUN_TEST(test_generate_gives_valid_password);
    RUN_TEST(test_is_valid_rejects_bad_input);
    RUN_TEST(test_cycle_length);
    RUN_TEST(test_color_blinks_group_number);
    RUN_TEST(test_color_shows_every_letter);
    RUN_TEST(test_color_is_dark_after_every_letter);
    RUN_TEST(test_color_is_dark_after_every_group);
    RUN_TEST(test_color_repeats_after_cycle);
    RUN_TEST(test_color_rejects_bad_input);
}
