// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Theannor
#pragma once

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// Entprellen eines Tasters durch regelmäßiges Abfragen
typedef struct {
    bool stable;              // entprellter Zustand (true = gedrückt)
    bool last_raw;            // zuletzt gelesener Rohzustand
    uint32_t last_change_ms;  // Zeitpunkt der letzten Änderung des Rohzustands
} button_debounce_t;

// Beginnt mit dem aktuellen Rohzustand als entprelltem Zustand. Ein beim Start
// schon gedrückter Taster zählt so erst nach Loslassen und erneutem Drücken.
void button_debounce_init(button_debounce_t *b, bool pressed, uint32_t now_ms);

// Nimmt den Rohzustand auf; true genau einmal je Druck, sobald der Taster
// debounce_ms lang ununterbrochen gedrückt ist
bool button_debounce_update(button_debounce_t *b, bool pressed, uint32_t now_ms, uint32_t debounce_ms);

#ifdef __cplusplus
}
#endif
