// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Theannor
#include "led_output.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "led_strip.h"

// SPI-Bus für den Strip. SPI statt RMT, weil SPI den ganzen Frame per DMA
// sendet; RMT muss ohne DMA per Interrupt nachfüllen und flackert unter Funklast.
#define LED_OUTPUT_SPI_HOST  SPI2_HOST

static const char *TAG = "led_output";

static led_strip_handle_t s_strip = NULL;
static size_t s_count = 0;

esp_err_t led_output_init(int gpio, size_t count)
{
    if (s_strip != NULL) {
        return ESP_ERR_INVALID_STATE;
    }
    if (count == 0) {
        return ESP_ERR_INVALID_ARG;
    }

    led_strip_config_t strip_config = {
        .strip_gpio_num = gpio,
        .max_leds = count,
        .led_model = LED_MODEL_WS2812,
        .color_component_format = LED_STRIP_COLOR_COMPONENT_FMT_GRB,
    };
    // clk_src bleibt 0: der Treiber nimmt dann den Standard-Takt
    led_strip_spi_config_t spi_config = {
        .spi_bus = LED_OUTPUT_SPI_HOST,
        .flags.with_dma = 1,
    };

    esp_err_t err = led_strip_new_spi_device(&strip_config, &spi_config, &s_strip);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Strip anlegen fehlgeschlagen: %s", esp_err_to_name(err));
        s_strip = NULL;
        return err;
    }
    s_count = count;
    ESP_LOGI(TAG, "Strip an GPIO %d mit %u LEDs bereit (SPI/DMA)", gpio, (unsigned)count);
    return ESP_OK;
}

esp_err_t led_output_show(const led_color_t *colors, size_t count)
{
    if (s_strip == NULL) {
        return ESP_ERR_INVALID_STATE;
    }
    if (colors == NULL || count > s_count) {
        return ESP_ERR_INVALID_ARG;
    }

    for (size_t i = 0; i < count; i++) {
        esp_err_t err = led_strip_set_pixel(s_strip, i, colors[i].r, colors[i].g, colors[i].b);
        if (err != ESP_OK) {
            ESP_LOGE(TAG, "Pixel %u setzen fehlgeschlagen: %s", (unsigned)i, esp_err_to_name(err));
            return err;
        }
    }

    esp_err_t err = led_strip_refresh(s_strip);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Strip aktualisieren fehlgeschlagen: %s", esp_err_to_name(err));
    }
    return err;
}

esp_err_t led_output_deinit(void)
{
    if (s_strip == NULL) {
        return ESP_ERR_INVALID_STATE;
    }
    esp_err_t err = led_strip_del(s_strip);
    s_strip = NULL;
    s_count = 0;
    return err;
}

// Merkt sich den ersten Fehler
static void keep_first(esp_err_t *first, esp_err_t err)
{
    if (*first == ESP_OK && err != ESP_OK) {
        *first = err;
    }
}

esp_err_t led_output_park(int gpio)
{
    esp_err_t first = ESP_OK;
    if (s_strip != NULL) {
        esp_err_t err = led_strip_clear(s_strip);
        if (err != ESP_OK) {
            ESP_LOGE(TAG, "LEDs ausschalten fehlgeschlagen: %s", esp_err_to_name(err));
        }
        keep_first(&first, err);
        keep_first(&first, led_output_deinit());
    }

    // Datenleitung als Ausgang auf low und im Deep Sleep so halten
    const gpio_config_t cfg = {
        .pin_bit_mask = 1ULL << gpio,
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    esp_err_t err = gpio_config(&cfg);
    if (err == ESP_OK) {
        err = gpio_set_level(gpio, 0);
    }
    if (err == ESP_OK) {
        err = gpio_hold_en(gpio);
    }
    if (err == ESP_OK) {
#if !SOC_GPIO_SUPPORT_HOLD_SINGLE_IO_IN_DSLP
        // ESP32/C3: Halten im Deep Sleep zusätzlich global einschalten; beim C6
        // gilt gpio_hold_en() schon für den Deep Sleep
        gpio_deep_sleep_hold_en();
#endif
    } else {
        ESP_LOGE(TAG, "Datenleitung GPIO %d halten fehlgeschlagen: %s", gpio, esp_err_to_name(err));
    }
    keep_first(&first, err);
    return first;
}

esp_err_t led_output_unpark(int gpio)
{
    esp_err_t err = gpio_hold_dis(gpio);
    if (err != ESP_OK) {
        ESP_LOGW(TAG, "Halten der Datenleitung GPIO %d lösen fehlgeschlagen: %s", gpio, esp_err_to_name(err));
    }
    return err;
}
