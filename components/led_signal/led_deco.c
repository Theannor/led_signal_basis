// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Theannor
#include "led_deco.h"

// Farben bei voller Helligkeit (vor der Begrenzung auf die Maximalhelligkeit)
#define CANDLE_COLOR      ((led_color_t){.r = 255, .g = 120, .b = 25})   // warmweiß-bernstein
#define STAR_BASE_COLOR   ((led_color_t){.r = 255, .g = 140, .b = 50})   // Grund: Warmweiß
#define STAR_GOLD_COLOR   ((led_color_t){.r = 255, .g = 170, .b = 40})
#define STAR_WHITE_COLOR  ((led_color_t){.r = 255, .g = 230, .b = 180})
#define RED_COLOR         ((led_color_t){.r = 255, .g = 0, .b = 0})
#define GREEN_COLOR       ((led_color_t){.r = 0, .g = 255, .b = 0})
#define GOLD_COLOR        ((led_color_t){.r = 255, .g = 150, .b = 0})
#define BLUE_COLOR        ((led_color_t){.r = 0, .g = 40, .b = 255})
#define SNOW_BASE_COLOR   ((led_color_t){.r = 60, .g = 100, .b = 255})   // kühles Weißblau
#define SNOW_FLAKE_COLOR  ((led_color_t){.r = 255, .g = 255, .b = 255})
#define EMBER_LOW_COLOR   ((led_color_t){.r = 255, .g = 20, .b = 0})     // dunkle Glut: Rot
#define EMBER_HIGH_COLOR  ((led_color_t){.r = 255, .g = 90, .b = 0})     // helle Glut: Orange

// Kerzenschein: Helligkeit wandert zufällig in diesem Bereich (etwa ±15 %)
#define CANDLE_LEVEL_MIN   190
#define CANDLE_LEVEL_MAX   255
#define CANDLE_DUR_MIN_MS  250
#define CANDLE_DUR_MAX_MS  900

// Goldene Sterne
#define STAR_BASE_LEVEL    110    // Helligkeit des Grundtons
#define STAR_WAIT_MIN_MS   4000   // Pause einer LED zwischen zwei Sternen
#define STAR_WAIT_MAX_MS   15000
#define STAR_FADE_MIN_MS   2000   // Auf- und Abblenden eines Sterns (je)
#define STAR_FADE_MAX_MS   4000

// Bunte Lichterkette: vier Farbgruppen atmen um eine Viertelperiode versetzt
#define STRING_PERIOD_MS   8000
#define STRING_LEVEL_MIN   153    // nie dunkler als 60 %

// Rot-Gold-Grün: Dauer eines Übergangs zwischen zwei Farben
#define FADE_STEP_MS       20000

// Schneefall: Flocke von der letzten zur ersten LED
#define SNOW_BASE_LEVEL    70     // Helligkeit des Grundtons
#define SNOW_STEP_MS       400    // Zeit von einer LED zur nächsten
#define SNOW_TAIL_MS       1200   // Nachleuchten hinter der Flocke
#define SNOW_PAUSE_MIN_MS  2000   // Pause bis zur nächsten Flocke
#define SNOW_PAUSE_MAX_MS  6000

// Kaminglut
#define EMBER_LEVEL_MIN    90
#define EMBER_LEVEL_MAX    255
#define EMBER_DUR_MIN_MS   600
#define EMBER_DUR_MAX_MS   2000

static const led_color_t STRING_COLORS[] = {RED_COLOR, GREEN_COLOR, GOLD_COLOR, BLUE_COLOR};
#define STRING_GROUPS (sizeof(STRING_COLORS) / sizeof(STRING_COLORS[0]))

// Farbfolge Rot -> Gold -> Grün -> Gold -> Rot
static const led_color_t FADE_COLORS[] = {RED_COLOR, GOLD_COLOR, GREEN_COLOR, GOLD_COLOR};
#define FADE_STOPS (sizeof(FADE_COLORS) / sizeof(FADE_COLORS[0]))

// Zufallszahl in lo..hi (einschließlich)
static uint32_t rand_range(led_deco_t *d, uint32_t lo, uint32_t hi)
{
    return lo + d->rand_fn() % (hi - lo + 1);
}

// Farbe mit level und danach mit brightness skalieren
static led_color_t dim(led_color_t color, uint8_t level, uint8_t brightness)
{
    return led_color_scale(led_color_scale(color, level), brightness);
}

// Wandern: neues Ziel und neue Dauer ab der aktuellen Helligkeit
static void wander_next(led_deco_t *d, led_deco_wander_t *w, uint8_t lo, uint8_t hi,
                        uint32_t dur_min, uint32_t dur_max)
{
    w->from = w->to;
    w->to = (uint8_t)rand_range(d, lo, hi);
    w->dur_ms = rand_range(d, dur_min, dur_max);
    w->elapsed_ms = 0;
}

static void wander_start(led_deco_t *d, led_deco_wander_t *w, uint8_t lo, uint8_t hi,
                         uint32_t dur_min, uint32_t dur_max)
{
    w->to = (uint8_t)rand_range(d, lo, hi);
    wander_next(d, w, lo, hi, dur_min, dur_max);
}

// Zählt weiter und liefert die aktuelle Helligkeit (linear zwischen from und to)
static uint8_t wander_update(led_deco_t *d, led_deco_wander_t *w, uint32_t dt_ms, uint8_t lo,
                             uint8_t hi, uint32_t dur_min, uint32_t dur_max)
{
    w->elapsed_ms += dt_ms;
    if (w->elapsed_ms >= w->dur_ms) {
        wander_next(d, w, lo, hi, dur_min, dur_max);
    }
    int32_t diff = (int32_t)w->to - (int32_t)w->from;
    return (uint8_t)((int32_t)w->from + diff * (int32_t)w->elapsed_ms / (int32_t)w->dur_ms);
}

// Stern: wartet, dann neues Aufleuchten mit zufälliger Farbe und Dauer
static void star_start(led_deco_t *d, led_deco_star_t *s, uint32_t wait_min)
{
    s->wait_ms = rand_range(d, wait_min, STAR_WAIT_MAX_MS);
    s->fade_ms = rand_range(d, STAR_FADE_MIN_MS, STAR_FADE_MAX_MS);
    s->white = (d->rand_fn() & 1) != 0;
    s->elapsed_ms = 0;
}

// Zählt weiter und liefert die Stärke des Sterns (0 = nur Grundton, 255 = voll)
static uint8_t star_update(led_deco_t *d, led_deco_star_t *s, uint32_t dt_ms)
{
    if (s->wait_ms > 0) {
        if (s->wait_ms > dt_ms) {
            s->wait_ms -= dt_ms;
            return 0;
        }
        dt_ms -= s->wait_ms;
        s->wait_ms = 0;
    }
    s->elapsed_ms += dt_ms;
    if (s->elapsed_ms >= 2 * s->fade_ms) {
        star_start(d, s, STAR_WAIT_MIN_MS);
        return 0;
    }
    uint32_t dist = s->elapsed_ms <= s->fade_ms ? s->elapsed_ms : 2 * s->fade_ms - s->elapsed_ms;
    return (uint8_t)(dist * 255 / s->fade_ms);
}

// Stärke der Flocke an LED k (0 = oberste, also die letzte im Strip)
static uint8_t snow_intensity(uint32_t flake_ms, size_t k)
{
    // Ankunft der Flocke an LED k; davor eine Schrittzeit lang Einblenden
    int32_t d = (int32_t)flake_ms - (int32_t)((k + 1) * SNOW_STEP_MS);
    if (d < -SNOW_STEP_MS) {
        return 0;
    }
    if (d < 0) {
        return (uint8_t)((SNOW_STEP_MS + d) * 255 / SNOW_STEP_MS);
    }
    if (d < SNOW_TAIL_MS) {
        return (uint8_t)((SNOW_TAIL_MS - d) * 255 / SNOW_TAIL_MS);
    }
    return 0;
}

bool led_deco_boot_requested(uint32_t marker, bool software_reset)
{
    return software_reset && marker == LED_DECO_BOOT_MARKER;
}

led_deco_mode_t led_deco_next(led_deco_mode_t mode)
{
    return (led_deco_mode_t)(((unsigned)mode + 1) % LED_DECO_MODE_COUNT);
}

void led_deco_start(led_deco_t *d, led_deco_mode_t mode, size_t count, uint32_t (*rand_fn)(void))
{
    if ((unsigned)mode >= LED_DECO_MODE_COUNT) {
        mode = LED_DECO_CANDLE;
    }
    d->mode = mode;
    d->rand_fn = rand_fn;
    d->count = count > LED_CONFIG_COUNT_MAX ? LED_CONFIG_COUNT_MAX : count;
    d->t_ms = 0;
    d->flake_ms = 0;
    d->flake_pause_ms = 0;
    for (size_t i = 0; i < d->count; i++) {
        switch (mode) {
        case LED_DECO_CANDLE:
            wander_start(d, &d->wander[i], CANDLE_LEVEL_MIN, CANDLE_LEVEL_MAX,
                         CANDLE_DUR_MIN_MS, CANDLE_DUR_MAX_MS);
            break;
        case LED_DECO_EMBER:
            wander_start(d, &d->wander[i], EMBER_LEVEL_MIN, EMBER_LEVEL_MAX,
                         EMBER_DUR_MIN_MS, EMBER_DUR_MAX_MS);
            break;
        case LED_DECO_STARS:
            // Erste Sterne über die Wartezeit verteilt, nicht alle gleichzeitig
            star_start(d, &d->star[i], 0);
            break;
        default:
            break;
        }
    }
}

void led_deco_update(led_deco_t *d, uint32_t dt_ms, uint8_t brightness, led_color_t *out)
{
    d->t_ms += dt_ms;
    const size_t count = d->count;

    switch (d->mode) {
    case LED_DECO_CANDLE:
        for (size_t i = 0; i < count; i++) {
            uint8_t level = wander_update(d, &d->wander[i], dt_ms, CANDLE_LEVEL_MIN,
                                          CANDLE_LEVEL_MAX, CANDLE_DUR_MIN_MS, CANDLE_DUR_MAX_MS);
            out[i] = dim(CANDLE_COLOR, level, brightness);
        }
        break;

    case LED_DECO_STARS:
        for (size_t i = 0; i < count; i++) {
            uint8_t amount = star_update(d, &d->star[i], dt_ms);
            led_color_t star = d->star[i].white ? STAR_WHITE_COLOR : STAR_GOLD_COLOR;
            led_color_t base = led_color_scale(STAR_BASE_COLOR, STAR_BASE_LEVEL);
            out[i] = led_color_scale(led_color_mix(base, star, amount), brightness);
        }
        break;

    case LED_DECO_STRING:
        for (size_t i = 0; i < count; i++) {
            size_t group = i % STRING_GROUPS;
            uint32_t phase = d->t_ms + group * (STRING_PERIOD_MS / STRING_GROUPS);
            uint8_t pulse = led_pulse_level(phase, STRING_PERIOD_MS);
            uint8_t level = (uint8_t)(STRING_LEVEL_MIN + (255 - STRING_LEVEL_MIN) * pulse / 255);
            out[i] = dim(STRING_COLORS[group], level, brightness);
        }
        break;

    case LED_DECO_FADE: {
        uint32_t step = (d->t_ms / FADE_STEP_MS) % FADE_STOPS;
        uint8_t amount = (uint8_t)((d->t_ms % FADE_STEP_MS) * 255 / FADE_STEP_MS);
        led_color_t color = led_color_mix(FADE_COLORS[step], FADE_COLORS[(step + 1) % FADE_STOPS], amount);
        for (size_t i = 0; i < count; i++) {
            out[i] = led_color_scale(color, brightness);
        }
        break;
    }

    case LED_DECO_SNOW: {
        if (d->flake_pause_ms > 0) {
            d->flake_pause_ms = d->flake_pause_ms > dt_ms ? d->flake_pause_ms - dt_ms : 0;
        } else {
            d->flake_ms += dt_ms;
            // Flocke ist unten angekommen und nachgeleuchtet -> Pause
            if (d->flake_ms >= count * SNOW_STEP_MS + SNOW_TAIL_MS) {
                d->flake_ms = 0;
                d->flake_pause_ms = rand_range(d, SNOW_PAUSE_MIN_MS, SNOW_PAUSE_MAX_MS);
            }
        }
        led_color_t base = led_color_scale(SNOW_BASE_COLOR, SNOW_BASE_LEVEL);
        for (size_t i = 0; i < count; i++) {
            uint8_t amount = d->flake_pause_ms > 0 ? 0 : snow_intensity(d->flake_ms, count - 1 - i);
            out[i] = led_color_scale(led_color_mix(base, SNOW_FLAKE_COLOR, amount), brightness);
        }
        break;
    }

    case LED_DECO_EMBER:
    default:
        for (size_t i = 0; i < count; i++) {
            uint8_t level = wander_update(d, &d->wander[i], dt_ms, EMBER_LEVEL_MIN,
                                          EMBER_LEVEL_MAX, EMBER_DUR_MIN_MS, EMBER_DUR_MAX_MS);
            // Je heller, desto mehr Orange
            uint8_t amount = (uint8_t)((level - EMBER_LEVEL_MIN) * 255 / (EMBER_LEVEL_MAX - EMBER_LEVEL_MIN));
            out[i] = dim(led_color_mix(EMBER_LOW_COLOR, EMBER_HIGH_COLOR, amount), level, brightness);
        }
        break;
    }
}
