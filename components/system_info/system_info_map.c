// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Theannor
#include "system_info.h"

const char *system_info_chip_name(esp_chip_model_t model)
{
    switch (model) {
    case CHIP_ESP32:
        return "ESP32";
    case CHIP_ESP32S2:
        return "ESP32-S2";
    case CHIP_ESP32S3:
        return "ESP32-S3";
    case CHIP_ESP32C3:
        return "ESP32-C3";
    case CHIP_ESP32C2:
        return "ESP32-C2";
    case CHIP_ESP32C6:
        return "ESP32-C6";
    case CHIP_ESP32H2:
        return "ESP32-H2";
    case CHIP_ESP32P4:
        return "ESP32-P4";
    case CHIP_ESP32C61:
        return "ESP32-C61";
    case CHIP_ESP32C5:
        return "ESP32-C5";
    default:
        return "ESP32 (?)";
    }
}

web_reset_t system_info_reset_kind(esp_reset_reason_t reason)
{
    switch (reason) {
    case ESP_RST_POWERON:
        return WEB_RESET_POWERON;
    case ESP_RST_EXT:
        return WEB_RESET_EXT;
    case ESP_RST_SW:
        return WEB_RESET_SW;
    case ESP_RST_PANIC:
    case ESP_RST_CPU_LOCKUP:
        return WEB_RESET_PANIC;
    case ESP_RST_INT_WDT:
    case ESP_RST_TASK_WDT:
    case ESP_RST_WDT:
        return WEB_RESET_WDT;
    case ESP_RST_DEEPSLEEP:
        return WEB_RESET_DEEPSLEEP;
    case ESP_RST_BROWNOUT:
    case ESP_RST_PWR_GLITCH:
        return WEB_RESET_BROWNOUT;
    case ESP_RST_USB:
        return WEB_RESET_USB;
    case ESP_RST_UNKNOWN:
        return WEB_RESET_UNKNOWN;
    default:
        return WEB_RESET_OTHER;
    }
}
