// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Theannor
#include "button_press.h"

void button_press_init(button_press_t *p, bool pressed, uint32_t now_ms)
{
    p->pressed = pressed;
    p->ignore = pressed;
    p->press_ms = now_ms;
}

button_event_t button_press_update(button_press_t *p, bool pressed, uint32_t now_ms, uint32_t long_ms)
{
    if (pressed && !p->pressed) {
        // Neuer Druck beginnt
        p->pressed = true;
        p->ignore = false;
        p->press_ms = now_ms;
        return BUTTON_EVENT_NONE;
    }
    if (!pressed && p->pressed) {
        // Losgelassen: kurzer Druck, falls noch nichts gemeldet wurde
        p->pressed = false;
        bool was_ignored = p->ignore;
        p->ignore = false;
        return was_ignored ? BUTTON_EVENT_NONE : BUTTON_EVENT_SHORT;
    }
    if (pressed && !p->ignore && now_ms - p->press_ms >= long_ms) {
        p->ignore = true;
        return BUTTON_EVENT_LONG;
    }
    return BUTTON_EVENT_NONE;
}
