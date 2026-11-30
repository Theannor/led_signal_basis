// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Theannor
#include <string.h>
#include "led_password.h"

// Erlaubte Buchstaben
static const char LETTERS[] = "rgb";

void led_password_generate(char *out, uint32_t (*rand_fn)(void))
{
    if (out == NULL || rand_fn == NULL) {
        return;
    }
    for (size_t i = 0; i < LED_PASSWORD_LEN; i++) {
        out[i] = LETTERS[rand_fn() % 3];
    }
    out[LED_PASSWORD_LEN] = '\0';
}

bool led_password_is_valid(const char *pw)
{
    if (pw == NULL || strlen(pw) != LED_PASSWORD_LEN) {
        return false;
    }
    for (size_t i = 0; i < LED_PASSWORD_LEN; i++) {
        if (pw[i] != 'r' && pw[i] != 'g' && pw[i] != 'b') {
            return false;
        }
    }
    return true;
}

// Farbe zu einem Passwort-Buchstaben; Unbekanntes bleibt dunkel
static led_color_t color_for_letter(char c)
{
    switch (c) {
    case 'r': return (led_color_t){.r = 255, .g = 0,   .b = 0};
    case 'g': return (led_color_t){.r = 0,   .g = 255, .b = 0};
    case 'b': return (led_color_t){.r = 0,   .g = 0,   .b = 255};
    default:  return (led_color_t){0};
    }
}

// Dauer des weißen Blinkens vor Gruppe group (ab 0), ohne anschließende Pause
static uint32_t blinks_ms(size_t group, const led_password_timing_t *timing)
{
    return (uint32_t)(group + 1) * (timing->blink_ms + timing->blink_gap_ms);
}

// Dauer der Buchstaben einer Gruppe samt Pausen dazwischen
static uint32_t letters_ms(const led_password_timing_t *timing)
{
    return LED_PASSWORD_GROUP_LEN * (timing->letter_ms + timing->gap_ms);
}

// Gesamtdauer der Gruppe group (ab 0)
static uint32_t group_ms(size_t group, const led_password_timing_t *timing)
{
    return blinks_ms(group, timing) + timing->pause_ms + letters_ms(timing) + timing->pause_ms;
}

uint32_t led_password_cycle_ms(const led_password_timing_t *timing)
{
    if (timing == NULL) {
        return 0;
    }
    uint32_t total = 0;
    for (size_t group = 0; group < LED_PASSWORD_GROUPS; group++) {
        total += group_ms(group, timing);
    }
    return total;
}

led_color_t led_password_color_at(const char *pw, uint32_t elapsed_ms,
                                  const led_password_timing_t *timing)
{
    const led_color_t black = {.r = 0, .g = 0, .b = 0};
    // Jeder Abschnitt muss sichtbar sein, sonst ist das Passwort nicht lesbar
    if (!led_password_is_valid(pw) || timing == NULL || timing->blink_ms == 0 ||
        timing->blink_gap_ms == 0 || timing->pause_ms == 0 || timing->letter_ms == 0 ||
        timing->gap_ms == 0) {
        return black;
    }
    uint32_t t = elapsed_ms % led_password_cycle_ms(timing);
    size_t group = 0;
    while (t >= group_ms(group, timing)) {
        t -= group_ms(group, timing);
        group++;
    }

    // Gruppennummer: weißes Blinken
    if (t < blinks_ms(group, timing)) {
        bool on = t % (timing->blink_ms + timing->blink_gap_ms) < timing->blink_ms;
        return on ? (led_color_t){.r = 255, .g = 255, .b = 255} : black;
    }
    t -= blinks_ms(group, timing);
    if (t < timing->pause_ms) {
        return black;
    }
    t -= timing->pause_ms;

    // Buchstaben der Gruppe, danach Pause
    uint32_t step_ms = timing->letter_ms + timing->gap_ms;
    if (t >= letters_ms(timing) || t % step_ms >= timing->letter_ms) {
        return black;
    }
    return color_for_letter(pw[group * LED_PASSWORD_GROUP_LEN + t / step_ms]);
}
