// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Theannor
#pragma once

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// Ereignis aus dem entprellten Tasterzustand
typedef enum {
    BUTTON_EVENT_NONE = 0,
    BUTTON_EVENT_SHORT,  // losgelassen, bevor die Langdruck-Zeit um war
    BUTTON_EVENT_LONG,   // Langdruck-Zeit erreicht, Taster noch gedrückt
} button_event_t;

// Unterscheidet kurzen und langen Druck
typedef struct {
    bool pressed;        // zuletzt gesehener entprellter Zustand
    bool ignore;         // dieser Druck zählt nicht (schon beim Start gedrückt
                         // oder Langdruck schon gemeldet)
    uint32_t press_ms;   // Beginn des aktuellen Drucks
} button_press_t;

// Beginnt mit dem entprellten Zustand. Ein beim Start schon gedrückter Taster
// (z. B. der Druck, der aus dem Deep Sleep geweckt hat) zählt nicht.
void button_press_init(button_press_t *p, bool pressed, uint32_t now_ms);

// Nimmt den entprellten Zustand auf. BUTTON_EVENT_SHORT beim Loslassen vor
// long_ms, BUTTON_EVENT_LONG genau einmal, sobald der Taster long_ms lang
// gedrückt ist (das spätere Loslassen meldet dann nichts mehr).
button_event_t button_press_update(button_press_t *p, bool pressed, uint32_t now_ms, uint32_t long_ms);

#ifdef __cplusplus
}
#endif
