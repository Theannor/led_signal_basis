// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Theannor
#pragma once

#include <stdbool.h>
#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

// Richtet gpio als Eingang mit internem Pull-up ein (Taster nach GND)
esp_err_t button_input_init(int gpio);

// true, wenn der Taster an gpio gerade gedrückt ist (Pegel low)
bool button_input_is_pressed(int gpio);

#ifdef __cplusplus
}
#endif
