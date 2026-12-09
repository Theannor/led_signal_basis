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

// Der Strip hängt in senkrechten Gruppen (Strängen) am Baum: die erste Gruppe
// läuft von unten nach oben, die zweite von oben nach unten usw.
#define LED_DECO_MAX_GROUPS   5

// Deko-Modi in der Reihenfolge, in der der Taster sie durchschaltet
typedef enum {
    LED_DECO_CANDLE = 0,  // Kerzenschein: warmweiß, jede LED flackert leicht
    LED_DECO_STARS,       // Goldene Sterne: warmweißer Grund, einzelne LEDs leuchten auf
    LED_DECO_STRING,      // Bunte Lichterkette: Rot, Grün, Gold, Blau schräg versetzt, atmen
    LED_DECO_FADE,        // Rot-Gold-Grün: Farbwechsel steigt langsam von unten nach oben
    LED_DECO_SNOW,        // Schneefall: je Gruppe fällt eine weiße Flocke von oben nach unten
    LED_DECO_EMBER,       // Kaminglut: Rot und Orange glimmen, unten heller als oben
    LED_DECO_MODE_COUNT
} led_deco_mode_t;

// Kein Deko-Modus: normales Signal (Funkeln mit Palette); nur für die Auswahl
// per Webseite, nie an led_deco_start() übergeben
#define LED_DECO_SIGNAL  LED_DECO_MODE_COUNT

// Längster Modusname (ohne Nullbyte) und Puffergröße für led_deco_mode_to_json()
#define LED_DECO_NAME_MAX  6
#define LED_DECO_JSON_MAX  (sizeof("{\"mode\":\"\"}") + LED_DECO_NAME_MAX)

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
    size_t groups;              // Anzahl Gruppen (led_deco_group_count)
    uint32_t t_ms;              // Zeit seit Start des Modus
    uint8_t group[LED_CONFIG_COUNT_MAX];   // Gruppe jeder LED
    uint8_t height[LED_CONFIG_COUNT_MAX];  // Höhe in der Gruppe (0 = unten)
    uint8_t length[LED_CONFIG_COUNT_MAX];  // Anzahl LEDs der Gruppe
    led_deco_wander_t wander[LED_CONFIG_COUNT_MAX];
    led_deco_star_t star[LED_CONFIG_COUNT_MAX];
    uint32_t flake_ms[LED_DECO_MAX_GROUPS];        // Schnee: Zeit seit Start der Flocke
    uint32_t flake_pause_ms[LED_DECO_MAX_GROUPS];  // Schnee: Restpause bis zur nächsten
} led_deco_t;

// true, wenn nach einem Software-Neustart die Markierung gesetzt ist
bool led_deco_boot_requested(uint32_t marker, bool software_reset);

// Anzahl Gruppen für count LEDs: 3, wenn count nur durch 3 (nicht durch 4
// oder 5) teilbar ist, 5, wenn nur durch 5 teilbar, sonst 4
size_t led_deco_group_count(size_t count);

// Lage der LED index bei count LEDs: Gruppe, Höhe in der Gruppe (0 = unten)
// und Anzahl LEDs dieser Gruppe. Geht die Teilung nicht auf, haben die ersten
// Gruppen je eine LED mehr. Gerade Gruppen (0, 2, ...) laufen nach oben,
// ungerade nach unten.
void led_deco_position(size_t count, size_t index, uint8_t *group, uint8_t *height, uint8_t *length);

// Name des Modus für die REST-API: "signal" (LED_DECO_SIGNAL), "candle", "stars",
// "string", "fade", "snow", "ember"; NULL bei ungültigem Wert
const char *led_deco_mode_name(led_deco_mode_t mode);

// Modus zum Namen (genau, Kleinbuchstaben), auch "signal". false bei unbekanntem Namen oder NULL.
bool led_deco_mode_from_name(const char *name, led_deco_mode_t *out);

// Baut {"mode":"<name>"} nach buf. Gibt die Länge zurück, -1 bei ungültigem
// Modus oder zu kleinem buf.
int led_deco_mode_to_json(led_deco_mode_t mode, char *buf, size_t len);

// Liest {"mode":"<name>"} (Leerraum erlaubt, kein weiterer Schlüssel).
// false bei anderem Format oder unbekanntem Namen; out bleibt dann unverändert.
bool led_deco_mode_from_json(const char *json, led_deco_mode_t *out);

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
