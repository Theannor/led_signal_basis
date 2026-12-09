// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Theannor
#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "led_color.h"
#include "led_config.h"

#ifdef __cplusplus
extern "C" {
#endif

// Markierung im RTC-RAM: "nach dem Software-Neustart in den Deko-Modus"
#define LED_DECO_BOOT_MARKER  0x4445434FUL  // "DECO"

// Deko-Modi in der Reihenfolge, in der der Taster sie durchschaltet
typedef enum {
    LED_DECO_CANDLE = 0,  // Kerzenschein: warmweiß, jede LED flackert leicht
    LED_DECO_STARS,       // Goldene Sterne: warmweißer Grund, einzelne LEDs leuchten auf
    LED_DECO_STRING,      // Bunte Lichterkette: Rot, Grün, Gold, Blau atmen versetzt
    LED_DECO_FADE,        // Rot-Gold-Grün: der ganze Baum wechselt langsam die Farbe
    LED_DECO_SNOW,        // Schneefall: weiße Flocke wandert über kühlblauen Grund
    LED_DECO_EMBER,       // Kaminglut: Rot und Orange glimmen unregelmäßig
    LED_DECO_MODE_COUNT
} led_deco_mode_t;

// Langsames Wandern der Helligkeit einer LED von from nach to (Kerze, Glut)
typedef struct {
    uint8_t from;
    uint8_t to;
    uint32_t dur_ms;
    uint32_t elapsed_ms;
} led_deco_wander_t;

// Ein Stern: wartet wait_ms, blendet in fade_ms auf und in fade_ms ab
typedef struct {
    uint32_t wait_ms;
    uint32_t fade_ms;
    uint32_t elapsed_ms;
    bool white;  // weißer statt goldener Stern
} led_deco_star_t;

// Zustand der Deko-Anzeige
typedef struct {
    led_deco_mode_t mode;
    uint32_t (*rand_fn)(void);  // auf dem Board esp_random, im Test eine feste Folge
    size_t count;               // Anzahl LEDs (höchstens LED_CONFIG_COUNT_MAX)
    uint32_t t_ms;              // Zeit seit Start des Modus
    led_deco_wander_t wander[LED_CONFIG_COUNT_MAX];
    led_deco_star_t star[LED_CONFIG_COUNT_MAX];
    uint32_t flake_ms;          // Schnee: Zeit seit Start der aktuellen Flocke
    uint32_t flake_pause_ms;    // Schnee: Restpause bis zur nächsten Flocke
} led_deco_t;

// true, wenn nach einem Software-Neustart die Markierung gesetzt ist
bool led_deco_boot_requested(uint32_t marker, bool software_reset);

// Nächster Modus; nach dem letzten wieder der erste
led_deco_mode_t led_deco_next(led_deco_mode_t mode);

// Startet mode für count LEDs (mehr als LED_CONFIG_COUNT_MAX werden begrenzt);
// ein ungültiger Modus gilt als LED_DECO_CANDLE
void led_deco_start(led_deco_t *d, led_deco_mode_t mode, size_t count, uint32_t (*rand_fn)(void));

// Zählt dt_ms weiter und schreibt d->count Farben, skaliert auf brightness, nach out
void led_deco_update(led_deco_t *d, uint32_t dt_ms, uint8_t brightness, led_color_t *out);

#ifdef __cplusplus
}
#endif
