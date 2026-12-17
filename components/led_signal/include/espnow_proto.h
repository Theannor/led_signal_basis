// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Theannor
#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "led_deco.h"
#include "led_palette.h"

#ifdef __cplusplus
extern "C" {
#endif

// Paket: 'L' 'S', Version, Typ, Prüfsumme (4 Byte, little endian), danach bei
// PALETTE die Farben im Binärformat (je Farbe R, G, B), bei MODE ein Byte
// Lichtmodus (0 = Signal, 1..7 = Deko-Modus in der Reihenfolge von led_deco_mode_t)
#define ESPNOW_PROTO_VERSION     1
#define ESPNOW_PROTO_HEADER_LEN  8
#define ESPNOW_PROTO_MODE_LEN    (ESPNOW_PROTO_HEADER_LEN + 1)
#define ESPNOW_PROTO_MAX_LEN     (ESPNOW_PROTO_HEADER_LEN + 3 * LED_PALETTE_MAX)

typedef enum {
    ESPNOW_MSG_HELLO = 1,    // Empfänger -> Gateway: "ich habe Palette mit dieser Prüfsumme"
    ESPNOW_MSG_PALETTE = 2,  // Gateway -> Empfänger: aktuelle Palette (Lichtmodus danach Signal)
    ESPNOW_MSG_MODE = 3,     // Gateway -> Empfänger: aktueller Lichtmodus (ältere Empfänger ignorieren ihn)
} espnow_msg_type_t;

typedef struct {
    espnow_msg_type_t type;
    uint32_t hash;           // HELLO: espnow_proto_state_hash(), PALETTE: led_palette_hash(), MODE: 0
    led_palette_t palette;   // nur bei ESPNOW_MSG_PALETTE
    led_deco_mode_t mode;    // nur bei ESPNOW_MSG_MODE (LED_DECO_SIGNAL oder ein Deko-Modus)
} espnow_msg_t;

// Prüfsumme des Zustands für HELLO: bei Signal gleich led_palette_hash() (wie
// bei älteren Versionen), sonst zusätzlich vom Lichtmodus abhängig. Ein
// ungültiger Modus zählt als Signal.
uint32_t espnow_proto_state_hash(const led_palette_t *palette, led_deco_mode_t mode);

// HELLO mit der Prüfsumme der eigenen Palette. Länge oder -1 (buf zu klein).
int espnow_proto_encode_hello(uint32_t hash, uint8_t *buf, size_t len);

// PALETTE mit Prüfsumme und Farben. Länge oder -1 (buf zu klein, Palette ungültig).
int espnow_proto_encode_palette(const led_palette_t *palette, uint8_t *buf, size_t len);

// MODE mit dem Lichtmodus. Länge oder -1 (buf zu klein, Modus ungültig).
int espnow_proto_encode_mode(led_deco_mode_t mode, uint8_t *buf, size_t len);

// Liest ein Paket. false bei falscher Kennung, Version, Länge oder wenn die
// Prüfsumme nicht zur Palette passt oder der Lichtmodus unbekannt ist. out wird nur bei Erfolg geändert.
bool espnow_proto_decode(const uint8_t *data, size_t len, espnow_msg_t *out);

#ifdef __cplusplus
}
#endif
