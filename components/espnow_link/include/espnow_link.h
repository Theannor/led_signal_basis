// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Theannor
#pragma once

#include <stdbool.h>
#include <stdint.h>
#include "esp_err.h"
#include "espnow_config.h"
#include "espnow_scan.h"
#include "led_deco.h"
#include "led_palette.h"

#ifdef __cplusplus
extern "C" {
#endif

// Liefert die aktuelle Palette (wird aus der ESP-NOW-Task aufgerufen)
typedef void (*espnow_link_get_palette_t)(led_palette_t *out);
// Meldet eine per ESP-NOW empfangene, geänderte Palette (aus der ESP-NOW-Task)
typedef void (*espnow_link_on_palette_t)(const led_palette_t *palette);

// Liefert den aktuellen Lichtmodus (aus der ESP-NOW-Task)
typedef led_deco_mode_t (*espnow_link_get_mode_t)(void);
// Empfänger: meldet einen vom Gateway geänderten Lichtmodus (aus der ESP-NOW-Task)
typedef void (*espnow_link_on_mode_t)(led_deco_mode_t mode);

// Einstellungen für den Empfänger
typedef struct {
    espnow_scan_t scan;          // Kanalsuche: nur die Einstellungen werden genutzt
    uint32_t ack_timeout_ms;     // so lange auf die Bestätigung eines HELLO warten
    const char *country;         // Ländercode für erlaubte Kanäle (z. B. "DE"), NULL = unverändert
} espnow_link_receiver_cfg_t;

// Lichtmodus einbinden, vor dem Start aufrufen; gilt bis espnow_link_stop().
// get_mode: aktueller Lichtmodus (NULL = immer Signal). on_mode: nur beim
// Empfänger, neuer Lichtmodus vom Gateway (NULL = ignorieren). Der Modus geht
// in die Prüfsumme des HELLO ein; so holt ein Empfänger, der eine Änderung
// verpasst hat, sie wie eine Palette beim nächsten HELLO nach.
void espnow_link_set_mode_handlers(espnow_link_get_mode_t get_mode, espnow_link_on_mode_t on_mode);

// Gateway: ESP-NOW auf der STA-Schnittstelle starten, alle cfg->peers
// anlegen und HELLOs dieser Empfänger beantworten (aktuelle Palette senden,
// und, falls nicht Signal, den Lichtmodus, wenn deren Prüfsumme abweicht). Läuft das WLAN nur als AP, wird auf AP+STA
// umgeschaltet. Vorher muss das WLAN gestartet sein. Der Modem-Sleep bleibt an
// (Pflicht mit Bluetooth); verpasste HELLOs wiederholt der Empfänger.
esp_err_t espnow_link_gateway_start(const espnow_config_t *cfg,
                                    espnow_link_get_palette_t get_palette);

// Gateway: Palette an alle Empfänger senden. Fehler einzelner Empfänger
// werden nur geloggt (sie holen sich den Stand beim nächsten HELLO).
// ESP_ERR_INVALID_STATE, wenn das Gateway nicht läuft.
esp_err_t espnow_link_gateway_send(const led_palette_t *palette);

// Gateway: Lichtmodus an alle Empfänger senden (nicht gespeichert). Fehler
// einzelner Empfänger werden nur geloggt. ESP_ERR_INVALID_ARG bei ungültigem
// Modus, ESP_ERR_INVALID_STATE, wenn das Gateway nicht läuft.
esp_err_t espnow_link_gateway_send_mode(led_deco_mode_t mode);

// Empfänger: WLAN in den STA-Modus (ohne Verbindung, ohne Stromsparen) umschalten, ESP-NOW
// starten und in einer eigenen Task den Kanal des Gateways suchen, dort
// regelmäßig HELLO senden und empfangene Paletten über on_palette melden.
// Jede Palette vom Gateway setzt den Lichtmodus auf Signal (über on_mode, falls
// er abweicht); ein danach empfangener Lichtmodus kommt ebenfalls über on_mode.
// Vorher muss das WLAN gestartet sein (z. B. als AP).
esp_err_t espnow_link_receiver_start(const espnow_config_t *cfg,
                                     const espnow_link_receiver_cfg_t *rcfg,
                                     espnow_link_get_palette_t get_palette,
                                     espnow_link_on_palette_t on_palette);

// Empfänger: true, solange das Gateway auf HELLOs antwortet
bool espnow_link_receiver_connected(void);

// Beendet Tasks und ESP-NOW wieder (Gateway oder Empfänger)
void espnow_link_stop(void);

#ifdef __cplusplus
}
#endif
