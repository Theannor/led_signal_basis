// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Theannor
#include <string.h>
#include "ble_api.h"
#include "esp_log.h"
#include "palette_store.h"

static const char *TAG = "ble_api";

static ble_api_ctx_t s_ctx;

esp_err_t ble_api_init(const ble_api_ctx_t *ctx)
{
    if (ctx == NULL || ctx->get_palette == NULL) {
        return ESP_ERR_INVALID_ARG;
    }
    s_ctx = *ctx;
    return ESP_OK;
}

int ble_api_palette_read(uint8_t *buf, size_t len)
{
    if (s_ctx.get_palette == NULL) {
        return -1;
    }
    led_palette_t palette;
    s_ctx.get_palette(&palette);
    return led_palette_to_bytes(&palette, buf, len);
}

esp_err_t ble_api_palette_write(const uint8_t *data, size_t len)
{
    if (s_ctx.get_palette == NULL) {
        return ESP_ERR_INVALID_STATE;
    }
    led_palette_t palette;
    if (!led_palette_from_bytes(data, len, &palette)) {
        ESP_LOGW(TAG, "Palette mit ungültiger Länge %u empfangen", (unsigned)len);
        return ESP_ERR_INVALID_SIZE;
    }
    esp_err_t err = palette_store_save(&palette);
    if (err != ESP_OK) {
        return err;
    }
    ESP_LOGI(TAG, "Palette mit %u Farben per Bluetooth gesetzt", (unsigned)palette.count);
    if (s_ctx.on_palette_changed != NULL) {
        s_ctx.on_palette_changed(&palette);
    }
    return ESP_OK;
}

int ble_api_mode_read(uint8_t *buf, size_t len)
{
    if (s_ctx.get_palette == NULL || buf == NULL) {
        return -1;
    }
    led_deco_mode_t mode = s_ctx.get_mode != NULL ? s_ctx.get_mode() : LED_DECO_SIGNAL;
    const char *name = led_deco_mode_name(mode);
    if (name == NULL) {
        return -1;
    }
    size_t n = strlen(name);
    if (n > len) {
        return -1;
    }
    memcpy(buf, name, n);
    return (int)n;
}

esp_err_t ble_api_mode_write(const uint8_t *data, size_t len)
{
    if (s_ctx.get_palette == NULL || s_ctx.set_mode == NULL) {
        return ESP_ERR_INVALID_STATE;
    }
    if (data == NULL || len == 0 || len > BLE_API_MODE_MAX_LEN || memchr(data, '\0', len) != NULL) {
        ESP_LOGW(TAG, "Lichtmodus mit ungültiger Länge %u empfangen", (unsigned)len);
        return ESP_ERR_INVALID_SIZE;
    }
    char name[BLE_API_MODE_MAX_LEN + 1];
    memcpy(name, data, len);
    name[len] = '\0';
    led_deco_mode_t mode;
    if (!led_deco_mode_from_name(name, &mode)) {
        ESP_LOGW(TAG, "Unbekannter Lichtmodus per Bluetooth");
        return ESP_ERR_NOT_FOUND;
    }
    ESP_LOGI(TAG, "Lichtmodus %s per Bluetooth gesetzt", name);
    s_ctx.set_mode(mode);
    return ESP_OK;
}
