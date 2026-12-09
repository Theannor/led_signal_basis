// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Theannor
#include "button_input.h"
#include "driver/gpio.h"
#include "esp_log.h"

static const char *TAG = "button_input";

esp_err_t button_input_init(int gpio)
{
    if (gpio < 0 || gpio >= 64) {
        return ESP_ERR_INVALID_ARG;
    }
    const gpio_config_t cfg = {
        .pin_bit_mask = 1ULL << gpio,
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    esp_err_t err = gpio_config(&cfg);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "GPIO %d als Taster-Eingang einrichten fehlgeschlagen: %s", gpio, esp_err_to_name(err));
        return err;
    }
    ESP_LOGI(TAG, "Taster an GPIO %d (Pull-up, nach GND)", gpio);
    return ESP_OK;
}

bool button_input_is_pressed(int gpio)
{
    return gpio_get_level(gpio) == 0;
}
