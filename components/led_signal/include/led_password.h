// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Theannor
#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "led_color.h"

#ifdef __cplusplus
extern "C" {
#endif

// Passwortlänge = ein Farbimpuls pro Buchstabe
#define LED_PASSWORD_LEN 16

// Anzeige in Gruppen zu gleich vielen Buchstaben
#define LED_PASSWORD_GROUPS     4
#define LED_PASSWORD_GROUP_LEN  (LED_PASSWORD_LEN / LED_PASSWORD_GROUPS)

// Erzeugt LED_PASSWORD_LEN zufällige Buchstaben aus "rgb" plus '\0'.
// out muss LED_PASSWORD_LEN + 1 Zeichen fassen. rand_fn liefert Zufallszahlen
// (auf dem Board esp_random, im Test eine feste Folge).
void led_password_generate(char *out, uint32_t (*rand_fn)(void));

// true, wenn pw genau LED_PASSWORD_LEN Zeichen hat und nur r, g, b enthält
bool led_password_is_valid(const char *pw);

// Zeiten der Passwort-Anzeige in ms
typedef struct {
    uint32_t blink_ms;      // weißes Blinken (Gruppennummer): an
    uint32_t blink_gap_ms;  // weißes Blinken: aus, nach jedem Blinken
    uint32_t pause_ms;      // zusätzliche Pause vor und nach den Buchstaben einer Gruppe
    uint32_t letter_ms;     // Farbimpuls je Buchstabe
    uint32_t gap_ms;        // dunkle Pause nach jedem Buchstaben
} led_password_timing_t;

// Dauer eines Durchlaufs über alle Gruppen
uint32_t led_password_cycle_ms(const led_password_timing_t *timing);

// Farbe, die alle LEDs elapsed_ms nach Beginn der Anzeige zeigen. Jede Gruppe
// beginnt mit ihrer Nummer als weißem Blinken (Gruppe 1 einmal ... Gruppe 4
// viermal), dann folgen ihre Buchstaben: r = Rot, g = Grün, b = Blau.
// Dazwischen Schwarz. Nach der letzten Gruppe beginnt der Durchlauf von vorn.
// Nicht auf eine Helligkeit skaliert. Schwarz bei ungültigen Argumenten oder
// Zeiten von 0 ms.
led_color_t led_password_color_at(const char *pw, uint32_t elapsed_ms,
                                  const led_password_timing_t *timing);

#ifdef __cplusplus
}
#endif
