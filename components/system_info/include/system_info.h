// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Theannor
#pragma once

#include "esp_chip_info.h"
#include "esp_system.h"
#include "web_form.h"

#ifdef __cplusplus
extern "C" {
#endif

// Name des Chip-Modells, z. B. "ESP32-C3"; unbekannte Modelle als "ESP32 (?)"
const char *system_info_chip_name(esp_chip_model_t model);

// Fasst den Neustart-Grund von ESP-IDF für die System-Seite zusammen
web_reset_t system_info_reset_kind(esp_reset_reason_t reason);

// Liest Chip, Takt, Flash, RAM, Laufzeit und Neustart-Grund nach out
// (nur auf dem Chip, nicht im Host-Test). Nicht lesbare Werte bleiben 0.
void system_info_read(web_system_info_t *out);

#ifdef __cplusplus
}
#endif
