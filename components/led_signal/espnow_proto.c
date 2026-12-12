// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Theannor
#include <string.h>
#include "espnow_proto.h"

#define MAGIC0  'L'
#define MAGIC1  'S'
// Signal und Deko-Modi im Paket: 0 = Signal, danach die Deko-Modi ab 1
#define MODE_WIRE_SIGNAL  0
// Streut den Lichtmodus in die Prüfsumme (goldener Schnitt, ungerade)
#define MODE_HASH_MIX     0x9E3779B1UL

// Lichtmodus -> Byte im Paket; -1 bei ungültigem Modus
static int mode_to_wire(led_deco_mode_t mode)
{
    if (mode == LED_DECO_SIGNAL) {
        return MODE_WIRE_SIGNAL;
    }
    if ((unsigned)mode < LED_DECO_MODE_COUNT) {
        return (int)mode + 1;
    }
    return -1;
}

static void write_header(uint8_t *buf, espnow_msg_type_t type, uint32_t hash)
{
    buf[0] = MAGIC0;
    buf[1] = MAGIC1;
    buf[2] = ESPNOW_PROTO_VERSION;
    buf[3] = (uint8_t)type;
    buf[4] = (uint8_t)(hash & 0xff);
    buf[5] = (uint8_t)((hash >> 8) & 0xff);
    buf[6] = (uint8_t)((hash >> 16) & 0xff);
    buf[7] = (uint8_t)((hash >> 24) & 0xff);
}

uint32_t espnow_proto_state_hash(const led_palette_t *palette, led_deco_mode_t mode)
{
    uint32_t hash = led_palette_hash(palette);
    int wire = mode_to_wire(mode);
    if (wire > MODE_WIRE_SIGNAL) {
        hash ^= (uint32_t)wire * MODE_HASH_MIX;
    }
    return hash;
}

int espnow_proto_encode_hello(uint32_t hash, uint8_t *buf, size_t len)
{
    if (buf == NULL || len < ESPNOW_PROTO_HEADER_LEN) {
        return -1;
    }
    write_header(buf, ESPNOW_MSG_HELLO, hash);
    return ESPNOW_PROTO_HEADER_LEN;
}

int espnow_proto_encode_palette(const led_palette_t *palette, uint8_t *buf, size_t len)
{
    if (palette == NULL || buf == NULL || len < ESPNOW_PROTO_HEADER_LEN) {
        return -1;
    }
    int n = led_palette_to_bytes(palette, buf + ESPNOW_PROTO_HEADER_LEN,
                                 len - ESPNOW_PROTO_HEADER_LEN);
    if (n < 0) {
        return -1;
    }
    write_header(buf, ESPNOW_MSG_PALETTE, led_palette_hash(palette));
    return ESPNOW_PROTO_HEADER_LEN + n;
}

int espnow_proto_encode_mode(led_deco_mode_t mode, uint8_t *buf, size_t len)
{
    int wire = mode_to_wire(mode);
    if (wire < 0 || buf == NULL || len < ESPNOW_PROTO_MODE_LEN) {
        return -1;
    }
    write_header(buf, ESPNOW_MSG_MODE, 0);
    buf[ESPNOW_PROTO_HEADER_LEN] = (uint8_t)wire;
    return ESPNOW_PROTO_MODE_LEN;
}

bool espnow_proto_decode(const uint8_t *data, size_t len, espnow_msg_t *out)
{
    if (data == NULL || out == NULL || len < ESPNOW_PROTO_HEADER_LEN ||
        data[0] != MAGIC0 || data[1] != MAGIC1 || data[2] != ESPNOW_PROTO_VERSION) {
        return false;
    }
    uint32_t hash = (uint32_t)data[4] | ((uint32_t)data[5] << 8) |
                    ((uint32_t)data[6] << 16) | ((uint32_t)data[7] << 24);
    espnow_msg_t msg = {.hash = hash, .mode = LED_DECO_SIGNAL};
    switch (data[3]) {
    case ESPNOW_MSG_HELLO:
        if (len != ESPNOW_PROTO_HEADER_LEN) {
            return false;
        }
        msg.type = ESPNOW_MSG_HELLO;
        break;
    case ESPNOW_MSG_PALETTE:
        if (!led_palette_from_bytes(data + ESPNOW_PROTO_HEADER_LEN,
                                    len - ESPNOW_PROTO_HEADER_LEN, &msg.palette) ||
            led_palette_hash(&msg.palette) != hash) {
            return false;
        }
        msg.type = ESPNOW_MSG_PALETTE;
        break;
    case ESPNOW_MSG_MODE: {
        if (len != ESPNOW_PROTO_MODE_LEN) {
            return false;
        }
        uint8_t wire = data[ESPNOW_PROTO_HEADER_LEN];
        if (wire > LED_DECO_MODE_COUNT) {
            return false;
        }
        msg.mode = wire == MODE_WIRE_SIGNAL ? LED_DECO_SIGNAL : (led_deco_mode_t)(wire - 1);
        msg.type = ESPNOW_MSG_MODE;
        break;
    }
    default:
        return false;
    }
    *out = msg;
    return true;
}
