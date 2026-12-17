// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Theannor
#include "system_info.h"
#include "esp_clk_tree.h"
#include "esp_flash.h"
#include "esp_heap_caps.h"
#include "esp_idf_version.h"
#include "esp_log.h"
#include "esp_timer.h"

#define SYSTEM_RAM_CAPS   MALLOC_CAP_INTERNAL   // interner RAM (ohne PSRAM)
#define SYSTEM_PSRAM_CAPS MALLOC_CAP_SPIRAM     // externer PSRAM, falls vorhanden

static const char *TAG = "system_info";

void system_info_read(web_system_info_t *out)
{
    if (out == NULL) {
        return;
    }
    esp_chip_info_t chip;
    esp_chip_info(&chip);

    // CPU-Takt aus dem Taktbaum; bei Fehler unbekannt
    uint32_t cpu_hz = 0;
    esp_err_t err = esp_clk_tree_src_get_freq_hz(SOC_MOD_CLK_CPU,
                                                 ESP_CLK_TREE_SRC_FREQ_PRECISION_CACHED, &cpu_hz);
    if (err != ESP_OK) {
        ESP_LOGW(TAG, "CPU-Takt nicht lesbar: %s", esp_err_to_name(err));
        cpu_hz = 0;
    }
    // Tatsächliche Größe des Flash-Chips
    uint32_t flash = 0;
    err = esp_flash_get_physical_size(NULL, &flash);
    if (err != ESP_OK) {
        ESP_LOGW(TAG, "Flash-Größe nicht lesbar: %s", esp_err_to_name(err));
        flash = 0;
    }

    *out = (web_system_info_t){
        .chip = system_info_chip_name(chip.model),
        .revision = chip.revision,
        .cores = chip.cores,
        .cpu_mhz = cpu_hz / 1000000u,
        .wifi = (chip.features & CHIP_FEATURE_WIFI_BGN) != 0,
        .ble = (chip.features & CHIP_FEATURE_BLE) != 0,
        .bt_classic = (chip.features & CHIP_FEATURE_BT) != 0,
        .flash_bytes = flash,
        .ram_total = heap_caps_get_total_size(SYSTEM_RAM_CAPS),
        .ram_free = heap_caps_get_free_size(SYSTEM_RAM_CAPS),
        .ram_min_free = heap_caps_get_minimum_free_size(SYSTEM_RAM_CAPS),
        .ram_largest = heap_caps_get_largest_free_block(SYSTEM_RAM_CAPS),
        .psram_total = heap_caps_get_total_size(SYSTEM_PSRAM_CAPS),
        .psram_free = heap_caps_get_free_size(SYSTEM_PSRAM_CAPS),
        .uptime_s = (uint64_t)esp_timer_get_time() / 1000000u,
        .reset = system_info_reset_kind(esp_reset_reason()),
        .idf_version = esp_get_idf_version(),
    };
}
