// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Theannor
#pragma once

#include <stddef.h>
#include "esp_err.h"
#include "led_color.h"

#ifdef __cplusplus
extern "C" {
#endif

// Legt den WS2812B-Strip (GRB) an GPIO gpio mit count LEDs an (SPI-Backend mit DMA).
// Gibt ESP_ERR_INVALID_STATE zurück, wenn schon initialisiert.
esp_err_t led_output_init(int gpio, size_t count);

// Schreibt count Farben auf den Strip und aktualisiert ihn.
// Bei einem Fehler wird nicht aktualisiert; der Fehler wird geloggt und zurückgegeben.
esp_err_t led_output_show(const led_color_t *colors, size_t count);

// Gibt den Strip wieder frei (vor allem für Tests).
esp_err_t led_output_deinit(void);

// Vor dem Deep Sleep: schaltet alle LEDs aus, gibt den Strip frei und hält die
// Datenleitung gpio auch im Deep Sleep auf low. Eine offene Leitung könnte die
// LEDs sonst zufällig einschalten. Geht auch ohne initialisierten Strip.
// Gibt den ersten Fehler zurück, macht aber trotzdem weiter.
esp_err_t led_output_park(int gpio);

// Nach dem Start: löst das Halten der Datenleitung aus led_output_park wieder,
// damit der Strip sie ansteuern kann. Vor led_output_init aufrufen.
esp_err_t led_output_unpark(int gpio);

#ifdef __cplusplus
}
#endif
