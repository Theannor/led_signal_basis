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
    TEST_ASSERT_EQUAL(LED_DECO_ROCKET, led_deco_next(LED_DECO_EMBER));
    // Nach dem letzten wieder der erste
    TEST_ASSERT_EQUAL(LED_DECO_CANDLE, led_deco_next(LED_DECO_ROCKET));
    led_deco_mode_t mode = LED_DECO_CANDLE;
    for (int i = 0; i < LED_DECO_MODE_COUNT; i++) {
        mode = led_deco_next(mode);
    }
    TEST_ASSERT_EQUAL(LED_DECO_CANDLE, mode);
    TEST_ASSERT_EQUAL(7, LED_DECO_MODE_COUNT);
}

static void test_start_limits_count_and_mode(void)
{
    led_deco_start(&s_deco, LED_DECO_MODE_COUNT, 100, zero_rand);
    TEST_ASSERT_EQUAL(LED_DECO_CANDLE, s_deco.mode);
    TEST_ASSERT_EQUAL(LED_CONFIG_COUNT_MAX, s_deco.count);
    TEST_ASSERT_EQUAL_UINT32(0, s_deco.t_ms);
}

// --- Gruppen ---

static void test_group_count_follows_divisors(void)
{
    // Nur durch 3 bzw. nur durch 5 teilbar
    TEST_ASSERT_EQUAL(3, led_deco_group_count(3));
    TEST_ASSERT_EQUAL(3, led_deco_group_count(9));
    TEST_ASSERT_EQUAL(3, led_deco_group_count(21));
    TEST_ASSERT_EQUAL(5, led_deco_group_count(5));
    TEST_ASSERT_EQUAL(5, led_deco_group_count(10));
    TEST_ASSERT_EQUAL(5, led_deco_group_count(25));
    // Durch 4, durch mehrere oder durch keinen teilbar: 4
    TEST_ASSERT_EQUAL(4, led_deco_group_count(16));
    TEST_ASSERT_EQUAL(4, led_deco_group_count(12));
    TEST_ASSERT_EQUAL(4, led_deco_group_count(20));
    TEST_ASSERT_EQUAL(4, led_deco_group_count(15));
    TEST_ASSERT_EQUAL(4, led_deco_group_count(24));
    TEST_ASSERT_EQUAL(4, led_deco_group_count(7));
    TEST_ASSERT_EQUAL(4, led_deco_group_count(1));
}

static void assert_position(size_t count, size_t index, uint8_t group, uint8_t height, uint8_t length)
{
    uint8_t g, h, len;
    led_deco_position(count, index, &g, &h, &len);
    TEST_ASSERT_EQUAL_UINT8(group, g);
    TEST_ASSERT_EQUAL_UINT8(height, h);
    TEST_ASSERT_EQUAL_UINT8(length, len);
}

static void test_position_alternates_up_and_down(void)
{
    // 16 LEDs: 4 Gruppen zu 4; Gruppe 0 und 2 nach oben, 1 und 3 nach unten
    assert_position(16, 0, 0, 0, 4);
    assert_position(16, 3, 0, 3, 4);
    assert_position(16, 4, 1, 3, 4);
    assert_position(16, 7, 1, 0, 4);
    assert_position(16, 8, 2, 0, 4);
    assert_position(16, 15, 3, 0, 4);
    // 9 LEDs: 3 Gruppen zu 3
    assert_position(9, 3, 1, 2, 3);
    assert_position(9, 8, 2, 2, 3);
    // 10 LEDs: 5 Gruppen zu 2
    assert_position(10, 9, 4, 1, 2);
}

static void test_position_uneven_gives_first_groups_more(void)
{
    // 7 LEDs: Gruppen zu 2, 2, 2, 1
    assert_position(7, 1, 0, 1, 2);
    assert_position(7, 2, 1, 1, 2);
    assert_position(7, 3, 1, 0, 2);
    assert_position(7, 5, 2, 1, 2);
    assert_position(7, 6, 3, 0, 1);
    // 15 LEDs: 4, 4, 4, 3
    assert_position(15, 12, 3, 2, 3);
    assert_position(15, 14, 3, 0, 3);
}

// --- Kerzenschein ---

static void test_candle_starts_warm(void)
{
    // Zufall 0: Gruppe 120, LED 215 -> 101 -> Gammakurve 40 von 255
    led_deco_start(&s_deco, LED_DECO_CANDLE, 3, zero_rand);
    led_deco_update(&s_deco, 0, 255, s_out);
    for (int i = 0; i < 3; i++) {
        assert_color(40, 19, 4, s_out[i]);
    }
}

static void test_candle_dips_briefly(void)
{
    // Zufall 0: Einbruch ohne Wartezeit, 800 ms lang, Tiefpunkt nach 400 ms
    led_deco_start(&s_deco, LED_DECO_CANDLE, 4, zero_rand);
    led_deco_update(&s_deco, 400, 255, s_out);
    assert_color(16, 8, 2, s_out[0]);  // 40 * 100 / 255
    led_deco_update(&s_deco, 400, 255, s_out);
    assert_color(40, 19, 4, s_out[0]);  // vorbei, nächster Einbruch frühestens in 5 s
    TEST_ASSERT_EQUAL_UINT32(5000, s_deco.burst[0].wait_ms);
}

static void test_candle_groups_flicker_together(void)
{
    // Die LEDs einer Gruppe schwanken gemeinsam (höchstens die Abweichung je
    // LED), die Gruppen aber verschieden
    s_lcg = 4711;
    // 16 LEDs: 4 Gruppen zu 4
    led_deco_start(&s_deco, LED_DECO_CANDLE, 16, lcg_rand);
    int max_group_diff = 0;
    for (int step = 0; step < 3000; step++) {
        led_deco_update(&s_deco, STEP_MS, 255, s_out);
        for (int g = 0; g < 4; g++) {
            uint8_t lo = 255;
            uint8_t hi = 0;
            for (int k = 0; k < 4; k++) {
                int i = g * 4 + k;
                lo = s_out[i].r < lo ? s_out[i].r : lo;
                hi = s_out[i].r > hi ? s_out[i].r : hi;
            }
            // Abweichung je LED bis etwa -15 %, nach der Gammakurve etwa -30 %
            TEST_ASSERT_GREATER_OR_EQUAL(hi * 65 / 100, lo);
        }
        int diff = abs(s_out[0].r - s_out[4 + 3].r);
        max_group_diff = diff > max_group_diff ? diff : max_group_diff;
    }
    // Gruppe 0 und 1 laufen deutlich auseinander
    TEST_ASSERT_GREATER_THAN(60, max_group_diff);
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
            // Dunkelster Punkt: 40 im Einbruch auf 100/255
            TEST_ASSERT_GREATER_OR_EQUAL(15, s_out[i].r);
        }
    }
    assert_gentle(LED_DECO_CANDLE, 255, 20);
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
        // Die Rakete steigt bewusst zügig auf und leuchtet oben schnell auf
        if (mode == LED_DECO_ROCKET) {
            continue;
        }
        // Schnee: Flocke blendet je LED in 400 ms ein, Sterne blitzen in 350 ms
        // auf -> höchstens 20 Stufen je 30 ms
        assert_gentle((led_deco_mode_t)mode, 255, 20);
    }
}

// --- Goldene Sterne ---

static void test_star_flashes_and_fades_out(void)
{
    // Zufall 0: keine Wartezeit, 350 ms Aufblitzen, 1500 ms Ausklingen, goldener Stern
    const led_color_t base = {40, 22, 8};  // Grundton: Warmweiß mit 40/255
    const led_color_t gold = {255, 170, 40};
    led_deco_start(&s_deco, LED_DECO_STARS, 2, zero_rand);
    led_deco_update(&s_deco, 0, 255, s_out);
    assert_same(base, s_out[0]);
    led_deco_update(&s_deco, 350, 255, s_out);
    assert_same(gold, s_out[0]);  // Stern voll
    // Halb ausgeklungen: 127 über die Gammakurve -> 63
    led_deco_update(&s_deco, 750, 255, s_out);
    assert_same(led_color_mix(base, gold, 63), s_out[0]);
    led_deco_update(&s_deco, 750, 255, s_out);
    assert_same(base, s_out[1]);  // wieder Grundton, jetzt Pause
    TEST_ASSERT_EQUAL_UINT32(12000, s_deco.star[1].wait_ms);
}

// --- Bunte Lichterkette ---

static void test_string_colors_per_group_and_wander(void)
{
    // 8 LEDs: 4 Gruppen zu 2; Gruppe g beginnt mit Farbe g, eine Viertelperiode
    // weiter; im dunkelsten Punkt übernimmt sie die Farbe der Gruppe g + 1
    led_deco_start(&s_deco, LED_DECO_STRING, 8, zero_rand);
    led_deco_update(&s_deco, 0, 255, s_out);
    assert_color(20, 0, 0, s_out[0]);    // Gruppe 0: Rot, dunkelster Punkt
    assert_same(s_out[0], s_out[1]);     // ganze Gruppe gleich
    // Gruppe 1: Grün, halb hell: 127 über die Gammakurve -> 63 -> 20 + 235 * 63 / 255
    assert_color(0, 78, 0, s_out[2]);
    assert_same(s_out[2], s_out[3]);
    TEST_ASSERT_EQUAL_UINT8(0, s_out[4].b);  // Gruppe 2: Gold
    TEST_ASSERT_GREATER_THAN(0, s_out[4].g);
    TEST_ASSERT_EQUAL_UINT8(0, s_out[6].r);  // Gruppe 3: Blau
    led_deco_update(&s_deco, 1250, 255, s_out);
    assert_color(20, 0, 0, s_out[6]);    // Gruppe 3 ganz unten: wechselt zu Rot
    led_deco_update(&s_deco, 1250, 255, s_out);
    assert_color(255, 0, 0, s_out[0]);   // halbe Periode: Rot voll
    assert_color(0, 3, 20, s_out[4]);    // Gruppe 2 ganz unten: wechselt zu Blau
    led_deco_update(&s_deco, 1250, 255, s_out);
    assert_color(20, 12, 0, s_out[2]);   // Gruppe 1 ganz unten: wechselt zu Gold
    led_deco_update(&s_deco, 1250, 255, s_out);
    assert_color(0, 20, 0, s_out[0]);    // nach einer Periode: Gruppe 0 Grün
}

// --- Rot-Gold-Grün ---

static void test_fade_runs_red_gold_green_and_back(void)
{
    // 4 LEDs: 4 Gruppen zu einer LED, alle gelten als unten
    led_deco_start(&s_deco, LED_DECO_FADE, 4, zero_rand);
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

static void test_fade_rises_from_bottom(void)
{
    // 8 LEDs: 4 Gruppen zu 2; oben 5 s hinter unten
    led_deco_start(&s_deco, LED_DECO_FADE, 8, zero_rand);
    led_deco_update(&s_deco, 0, 255, s_out);
    assert_color(255, 0, 0, s_out[0]);     // unten: Rot
    assert_color(255, 38, 0, s_out[1]);    // oben, 5 s zurück: zwischen Gold und Rot (Ende der Periode)
    led_deco_update(&s_deco, 25000, 255, s_out);
    assert_color(255, 150, 0, s_out[1]);   // oben: Gold erreicht, wenn unten schon 5 s weiter ist
    assert_same(s_out[1], s_out[2]);       // Gruppe 1 oben
    assert_same(s_out[0], s_out[3]);       // Gruppe 1 unten
}

// --- Schneefall ---

static void test_snow_falls_down_in_every_group(void)
{
    const led_color_t base = led_color_scale((led_color_t){60, 100, 255}, 50);
    const led_color_t white = {255, 255, 255};
    // 12 LEDs: 4 Gruppen zu 3; oben sind LED 2, 3, 8 und 9
    led_deco_start(&s_deco, LED_DECO_SNOW, 12, zero_rand);
    led_deco_update(&s_deco, 0, 255, s_out);
    for (int i = 0; i < 12; i++) {
        assert_same(base, s_out[i]);
    }
    // Nach einem Schritt ist die Flocke jeder Gruppe voll an der obersten LED
    led_deco_update(&s_deco, 400, 255, s_out);
    assert_same(white, s_out[2]);
    assert_same(white, s_out[3]);
    assert_same(white, s_out[8]);
    assert_same(white, s_out[9]);
    assert_same(base, s_out[1]);
    assert_same(base, s_out[4]);
    // 200 ms später: Nachleuchten oben, Einblenden darunter
    led_deco_update(&s_deco, 200, 255, s_out);
    assert_same(led_color_mix(base, white, 212), s_out[2]);
    assert_same(led_color_mix(base, white, 127), s_out[1]);
    assert_same(led_color_mix(base, white, 127), s_out[4]);
    assert_same(base, s_out[0]);
    assert_same(base, s_out[5]);
    // Unten angekommen und nachgeleuchtet (3 * 400 + 1200 ms) -> Pause
    led_deco_update(&s_deco, 1800, 255, s_out);
    TEST_ASSERT_EQUAL_UINT32(3000, s_deco.flake_pause_ms[0]);
    TEST_ASSERT_EQUAL_UINT32(3000, s_deco.flake_pause_ms[3]);
    for (int i = 0; i < 12; i++) {
        assert_same(base, s_out[i]);
    }
    led_deco_update(&s_deco, 2999, 255, s_out);
    assert_same(base, s_out[2]);
}

// --- Kaminglut ---

static void test_ember_glows_red_to_orange(void)
{
    s_lcg = 99;
    // 16 LEDs: 4 Gruppen zu 4; LED 0 unten, LED 3 oben
    led_deco_start(&s_deco, LED_DECO_EMBER, 16, lcg_rand);
    uint8_t max_bottom = 0;
    uint8_t max_top = 0;
    for (int step = 0; step < 2000; step++) {
        led_deco_update(&s_deco, STEP_MS, 255, s_out);
        for (int i = 0; i < 16; i++) {
            TEST_ASSERT_EQUAL_UINT8(0, s_out[i].b);
            TEST_ASSERT_LESS_THAN(s_out[i].r / 2, s_out[i].g);  // immer rot bis orange
        }
        TEST_ASSERT_GREATER_OR_EQUAL(30, s_out[0].r);
        max_bottom = s_out[0].r > max_bottom ? s_out[0].r : max_bottom;
        max_top = s_out[3].r > max_top ? s_out[3].r : max_top;
    }
    // Oben höchstens 105/255 der vollen Glut
    TEST_ASSERT_LESS_OR_EQUAL(105, max_top);
    TEST_ASSERT_GREATER_THAN(max_top, max_bottom);
}

static void test_ember_starts_dark_red(void)
{
    // Zufall 0: Gruppe 110, LED 215 -> 93 -> Gammakurve 34, wenig Orange
    led_deco_start(&s_deco, LED_DECO_EMBER, 1, zero_rand);
    led_deco_update(&s_deco, 0, 255, s_out);
    assert_color(34, 6, 0, s_out[0]);
}

static void test_ember_flares_up(void)
{
    // Zufall 0: Auflodern ohne Wartezeit, 1000 ms lang, Höhepunkt nach 500 ms
    led_deco_start(&s_deco, LED_DECO_EMBER, 1, zero_rand);
    led_deco_update(&s_deco, 500, 255, s_out);
    assert_color(255, 90, 0, s_out[0]);  // volles Orange
    led_deco_update(&s_deco, 500, 255, s_out);
    assert_color(34, 6, 0, s_out[0]);
    TEST_ASSERT_EQUAL_UINT32(8000, s_deco.burst[0].wait_ms);
}

// --- Silvesterrakete ---

// Feste Zufallsfolge für die Rakete: Gruppe, Farbton, Pause, Gruppe, Farbton, ...
static const uint32_t *s_seq;
static size_t s_seq_len;
static size_t s_seq_pos;
static uint32_t seq_rand(void)
{
    uint32_t v = s_seq[s_seq_pos % s_seq_len];
    s_seq_pos++;
    return v;
}

static void use_seq(const uint32_t *seq, size_t len)
{
    s_seq = seq;
    s_seq_len = len;
    s_seq_pos = 0;
}

static void assert_dark_except(const bool *lit, size_t count)
{
    for (size_t i = 0; i < count; i++) {
        if (!lit[i]) {
            assert_color(0, 0, 0, s_out[i]);
        }
    }
}

// Aufstieg der Rakete in Gelb-Orange
static const led_color_t ROCKET_RISE = {255, 120, 0};

static void test_rocket_rises_in_random_group(void)
{
    // Gruppe 1 (läuft von oben nach unten: LED 5 unten, LED 3 oben), Farbton 120 = Grün
    static const uint32_t seq[] = {1, 120};
    use_seq(seq, 2);
    // 12 LEDs: 4 Gruppen zu 3
    led_deco_start(&s_deco, LED_DECO_ROCKET, 12, seq_rand);
    led_deco_update(&s_deco, 0, 255, s_out);
    for (int i = 0; i < 12; i++) {
        assert_color(0, 0, 0, s_out[i]);
    }
    // Nach einem Schritt (120 ms) ist der Kopf voll an der untersten LED, in
    // Gelb-Orange statt in der Farbe der Rakete
    led_deco_update(&s_deco, 120, 255, s_out);
    assert_same(ROCKET_RISE, s_out[5]);
    bool lit[12] = {false};
    lit[5] = true;
    assert_dark_except(lit, 12);
    // 60 ms später: Schweif unten (340 / 400 -> 216 -> Gammakurve 183), Kopf
    // halb an der nächsten LED (127 -> 63), oben noch dunkel
    led_deco_update(&s_deco, 60, 255, s_out);
    assert_same(led_color_scale(ROCKET_RISE, 183), s_out[5]);
    assert_same(led_color_scale(ROCKET_RISE, 63), s_out[4]);
    lit[4] = true;
    assert_dark_except(lit, 12);
    // Oben angekommen (3 * 120 ms): oberste LED voll, die anderen Gruppen noch dunkel
    led_deco_update(&s_deco, 180, 255, s_out);
    assert_same(ROCKET_RISE, s_out[3]);
    assert_color(0, 0, 0, s_out[2]);
    assert_color(0, 0, 0, s_out[8]);
    assert_color(0, 0, 0, s_out[9]);
}

static void test_rocket_bursts_at_top_all_around(void)
{
    // Zufall 0: Gruppe 0 (LED 0 unten, LED 2 oben), Farbton 0 = Rot
    led_deco_start(&s_deco, LED_DECO_ROCKET, 12, zero_rand);
    led_deco_update(&s_deco, 360, 255, s_out);  // oben angekommen
    // Halb eingeblendet: oben in den anderen Gruppen 127 -> 63; in Gruppe 0
    // ist der Schweif der Rakete noch heller
    led_deco_update(&s_deco, 50, 255, s_out);
    assert_same(led_color_scale(ROCKET_RISE, led_level_perceived(223)), s_out[2]);
    assert_color(63, 0, 0, s_out[3]);
    assert_color(63, 0, 0, s_out[8]);
    assert_color(63, 0, 0, s_out[9]);
    // Nach 0,1 s leuchtet oben rundherum alles voll, darunter (außer dem
    // Schweif der Rakete in Gruppe 0) ist es dunkel
    led_deco_update(&s_deco, 50, 255, s_out);
    const int top[] = {2, 3, 8, 9};
    for (int k = 0; k < 4; k++) {
        assert_color(255, 0, 0, s_out[top[k]]);
    }
    const int below[] = {4, 5, 6, 7, 10, 11};
    for (int k = 0; k < 6; k++) {
        assert_color(0, 0, 0, s_out[below[k]]);
    }
}

static void test_rocket_color_falls_and_darkens(void)
{
    led_deco_start(&s_deco, LED_DECO_ROCKET, 12, zero_rand);
    // Oben voll 0,1 s nach dem Aufstieg (360 + 100 ms)
    led_deco_update(&s_deco, 460, 255, s_out);
    assert_color(255, 0, 0, s_out[9]);
    // 0,35 s später voll an der mittleren LED, dunkler: 255 - 165 / 2 = 173
    // -> Gammakurve 117; oben klingt es schon ab (180 -> 127)
    led_deco_update(&s_deco, 350, 255, s_out);
    assert_color(117, 0, 0, s_out[10]);
    assert_color(127, 0, 0, s_out[9]);
    assert_same(s_out[10], s_out[1]);
    // Noch 0,35 s später unten am dunkelsten: 90 -> 32
    led_deco_update(&s_deco, 350, 255, s_out);
    assert_color(32, 0, 0, s_out[11]);
    assert_color(32, 0, 0, s_out[0]);
    assert_color(32, 0, 0, s_out[5]);
    assert_color(32, 0, 0, s_out[6]);
    TEST_ASSERT_LESS_THAN(s_out[10].r, s_out[11].r);
}

static void test_rocket_pauses_then_starts_again(void)
{
    // Gruppe 0, Rot; Pause 2000 + 3000 ms; dann Gruppe 2, Farbton 240 = Blau
    static const uint32_t seq[] = {0, 0, 3000, 2, 240};
    use_seq(seq, 5);
    led_deco_start(&s_deco, LED_DECO_ROCKET, 12, seq_rand);
    // Aufstieg 360 ms, Aufleuchten 100 ms, Fallen 2 * 350 ms, Nachleuchten 1200 ms
    led_deco_update(&s_deco, 2359, 255, s_out);
    TEST_ASSERT_EQUAL_UINT32(0, s_deco.rocket_pause_ms);
    led_deco_update(&s_deco, 1, 255, s_out);
    TEST_ASSERT_EQUAL_UINT32(5000, s_deco.rocket_pause_ms);
    TEST_ASSERT_EQUAL_UINT8(2, s_deco.rocket_group);
    for (int i = 0; i < 12; i++) {
        assert_color(0, 0, 0, s_out[i]);
    }
    led_deco_update(&s_deco, 4999, 255, s_out);
    for (int i = 0; i < 12; i++) {
        assert_color(0, 0, 0, s_out[i]);
    }
    // Pause vorbei, ein Schritt später: Gruppe 2 beginnt bei LED 6 unten; oben
    // leuchtet sie später in Blau auf
    led_deco_update(&s_deco, 1, 255, s_out);
    led_deco_update(&s_deco, 120, 255, s_out);
    assert_same(ROCKET_RISE, s_out[6]);
    assert_color(0, 0, 0, s_out[0]);
    assert_color(0, 0, 255, s_deco.rocket_color);
}

static void test_rocket_varies_group_and_color(void)
{
    s_lcg = 42;
    led_deco_start(&s_deco, LED_DECO_ROCKET, 24, lcg_rand);
    bool groups[LED_DECO_MAX_GROUPS] = {false};
    led_color_t first = s_deco.rocket_color;
    bool other_color = false;
    for (int step = 0; step < 20000; step++) {
        led_deco_update(&s_deco, STEP_MS, 255, s_out);
        TEST_ASSERT_LESS_THAN(s_deco.groups, s_deco.rocket_group);
        groups[s_deco.rocket_group] = true;
        led_color_t c = s_deco.rocket_color;
        other_color |= c.r != first.r || c.g != first.g || c.b != first.b;
    }
    for (size_t g = 0; g < s_deco.groups; g++) {
        TEST_ASSERT_TRUE(groups[g]);
    }
    TEST_ASSERT_TRUE(other_color);
}

static void test_rocket_fewer_leds_than_groups(void)
{
    // 2 LEDs, 4 Gruppen: die Rakete wählt nur Gruppen mit LEDs
    static const uint32_t seq[] = {3, 0};
    use_seq(seq, 2);
    led_deco_start(&s_deco, LED_DECO_ROCKET, 2, seq_rand);
    TEST_ASSERT_EQUAL_UINT8(1, s_deco.rocket_group);
    led_deco_update(&s_deco, 120, 255, s_out);
    assert_same(ROCKET_RISE, s_out[1]);
}

void run_led_deco_tests(void)
{
    RUN_TEST(test_mix_ends_give_inputs);
    RUN_TEST(test_mix_rounds_between);
    RUN_TEST(test_boot_requested_needs_marker_and_software_reset);
    RUN_TEST(test_next_cycles_through_all_modes);
    RUN_TEST(test_start_limits_count_and_mode);
    RUN_TEST(test_group_count_follows_divisors);
    RUN_TEST(test_position_alternates_up_and_down);
    RUN_TEST(test_position_uneven_gives_first_groups_more);
    RUN_TEST(test_candle_starts_warm);
    RUN_TEST(test_candle_dips_briefly);
    RUN_TEST(test_candle_groups_flicker_together);
    RUN_TEST(test_candle_flickers_gently_in_range);
    RUN_TEST(test_brightness_limits_all_modes);
    RUN_TEST(test_all_modes_change_gently);
    RUN_TEST(test_star_flashes_and_fades_out);
    RUN_TEST(test_string_colors_per_group_and_wander);
    RUN_TEST(test_fade_runs_red_gold_green_and_back);
    RUN_TEST(test_fade_rises_from_bottom);
    RUN_TEST(test_snow_falls_down_in_every_group);
    RUN_TEST(test_ember_glows_red_to_orange);
    RUN_TEST(test_ember_starts_dark_red);
    RUN_TEST(test_ember_flares_up);
    RUN_TEST(test_rocket_rises_in_random_group);
    RUN_TEST(test_rocket_bursts_at_top_all_around);
    RUN_TEST(test_rocket_color_falls_and_darkens);
    RUN_TEST(test_rocket_pauses_then_starts_again);
    RUN_TEST(test_rocket_varies_group_and_color);
    RUN_TEST(test_rocket_fewer_leds_than_groups);
}
