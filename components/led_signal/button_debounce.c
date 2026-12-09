// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Theannor
#include "button_debounce.h"

void button_debounce_init(button_debounce_t *b, bool pressed, uint32_t now_ms)
{
    b->stable = pressed;
    b->last_raw = pressed;
    b->last_change_ms = now_ms;
}

bool button_debounce_update(button_debounce_t *b, bool pressed, uint32_t now_ms, uint32_t debounce_ms)
{
    if (pressed != b->last_raw) {
        // Prellen: Zeit neu starten
        b->last_raw = pressed;
        b->last_change_ms = now_ms;
        return false;
    }
    if (pressed != b->stable && now_ms - b->last_change_ms >= debounce_ms) {
        b->stable = pressed;
        return pressed;
    }
    return false;
}
