// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Theannor
#include <string.h>
#include "unity.h"
#include "system_info.h"
#include "web_form.h"
#include "web_lang.h"
#include "web_server.h"
#include "Mockesp_http_server.h"

static int s_dummy_server;
#define FAKE_SERVER ((httpd_handle_t)&s_dummy_server)
#define PAGE_MAX    6144   // wie WEB_PAGE_MAX in web_server.c

static char s_page[PAGE_MAX];

// Systemdaten eines ESP32-C3 mit 4 MiB Flash, ohne PSRAM
static const web_system_info_t C3 = {
    .chip = "ESP32-C3", .revision = 4, .cores = 1, .cpu_mhz = 160,
    .wifi = true, .ble = true, .bt_classic = false,
    .flash_bytes = 4u * 1024u * 1024u,
    .ram_total = 320u * 1024u, .ram_free = 200000u, .ram_min_free = 1000u, .ram_largest = 0,
    .uptime_s = 86400u + 3600u + 60u + 1u,
    .reset = WEB_RESET_SW,
    .idf_version = "v6.1<x>",
};

// --- Untermenü der Status-Seite ---

static void test_status_page_has_sub_menu(void)
{
    web_page_info_t info = {.ip = "1.2.3.4", .hostname = "h"};
    TEST_ASSERT_GREATER_THAN(0, web_status_page_render(s_page, sizeof(s_page), &info));
    // Hauptmenü: Status markiert; Untermenü: Betrieb markiert
    TEST_ASSERT_NOT_NULL(strstr(s_page, "<a href=\"/status\" class=\"cur\">Status</a>"));
    TEST_ASSERT_NOT_NULL(strstr(s_page, "<nav class=\"sub\"><a href=\"/status\" class=\"cur\">Betrieb</a>"
                                        "<a href=\"/system\">System</a></nav><h1>Status</h1>"));
    TEST_ASSERT_NOT_NULL(strstr(s_page, "<div class=\"card\"><h2>Betrieb</h2><dl>"));

    info.lang = WEB_LANG_EN;
    TEST_ASSERT_GREATER_THAN(0, web_status_page_render(s_page, sizeof(s_page), &info));
    TEST_ASSERT_NOT_NULL(strstr(s_page, "<nav class=\"sub\"><a href=\"/status\" class=\"cur\">Operation</a>"
                                        "<a href=\"/system\">System</a></nav>"));
}

// --- System-Seite ---

static void test_system_page_german(void)
{
    web_page_info_t info = {.system = &C3};
    int n = web_system_page_render(s_page, sizeof(s_page), &info);
    TEST_ASSERT_GREATER_THAN(0, n);
    TEST_ASSERT_EQUAL_size_t((size_t)n, strlen(s_page));
    // Reserve für spätere Änderungen: höchstens 3/4 des Puffers der Webseite
    TEST_ASSERT_LESS_THAN(3 * PAGE_MAX / 4, n);
    TEST_ASSERT_NOT_NULL(strstr(s_page, "<html lang=\"de\">"));
    // Hauptmenü Status, Untermenü System markiert; Sprachschalter lädt /system
    TEST_ASSERT_NOT_NULL(strstr(s_page, "<a href=\"/status\" class=\"cur\">Status</a>"));
    TEST_ASSERT_NOT_NULL(strstr(s_page, "<nav class=\"sub\"><a href=\"/status\">Betrieb</a>"
                                        "<a href=\"/system\" class=\"cur\">System</a></nav><h1>Status</h1>"));
    TEST_ASSERT_NOT_NULL(strstr(s_page, "<a href=\"/system\" title=\"English\""));
    // Chip
    TEST_ASSERT_NOT_NULL(strstr(s_page, "<h2>Chip</h2><dl><dt>Modell</dt><dd>ESP32-C3</dd>"
                                        "<dt>Revision</dt><dd>v0.4</dd>"
                                        "<dt>CPU-Kerne</dt><dd>1</dd>"
                                        "<dt>CPU-Takt</dt><dd>160 MHz</dd>"
                                        "<dt>Funk</dt><dd>WLAN, Bluetooth LE</dd>"
                                        "<dt>Flash</dt><dd>4 MiB</dd>"));
    // Speicher: KiB gerundet, kleine Werte in Bytes, 0 = unbekannt, ohne PSRAM
    TEST_ASSERT_NOT_NULL(strstr(s_page, "<h2>Speicher</h2><dl>"
                                        "<dt>RAM gesamt</dt><dd>320 KiB</dd>"
                                        "<dt>RAM frei</dt><dd>195 KiB</dd>"
                                        "<dt>RAM frei (Minimum seit Start)</dt><dd>1000 B</dd>"
                                        "<dt>Größter freier Block</dt><dd>unbekannt</dd></dl>"));
    TEST_ASSERT_NULL(strstr(s_page, "PSRAM"));
    // Laufzeit, Neustart-Grund, maskierte IDF-Version
    TEST_ASSERT_NOT_NULL(strstr(s_page, "<h2>Laufzeit</h2><dl>"
                                        "<dt>Seit dem Start</dt><dd>1 Tg. 01:01:01</dd>"
                                        "<dt>Letzter Neustart</dt><dd>durch die Firmware</dd>"
                                        "<dt>ESP-IDF</dt><dd>v6.1&lt;x&gt;</dd>"));
    TEST_ASSERT_NULL(strstr(s_page, "<x>"));
}

static void test_system_page_english(void)
{
    web_system_info_t sys = C3;
    sys.chip = "ESP32";
    sys.revision = 301;
    sys.cores = 2;
    sys.cpu_mhz = 240;
    sys.bt_classic = true;
    sys.reset = WEB_RESET_DEEPSLEEP;
    sys.uptime_s = 59;
    web_page_info_t info = {.lang = WEB_LANG_EN, .system = &sys};
    TEST_ASSERT_GREATER_THAN(0, web_system_page_render(s_page, sizeof(s_page), &info));
    TEST_ASSERT_NOT_NULL(strstr(s_page, "<html lang=\"en\">"));
    TEST_ASSERT_NOT_NULL(strstr(s_page, "<nav class=\"sub\"><a href=\"/status\">Operation</a>"
                                        "<a href=\"/system\" class=\"cur\">System</a></nav>"));
    TEST_ASSERT_NOT_NULL(strstr(s_page, "<dt>Model</dt><dd>ESP32</dd><dt>Revision</dt><dd>v3.1</dd>"
                                        "<dt>CPU cores</dt><dd>2</dd><dt>CPU clock</dt><dd>240 MHz</dd>"
                                        "<dt>Radio</dt><dd>Wi-Fi, Bluetooth LE, Bluetooth Classic</dd>"));
    TEST_ASSERT_NOT_NULL(strstr(s_page, "<h2>Memory</h2><dl><dt>RAM total</dt><dd>320 KiB</dd>"
                                        "<dt>RAM free</dt><dd>195 KiB</dd>"
                                        "<dt>RAM free (lowest since start)</dt><dd>1000 B</dd>"
                                        "<dt>Largest free block</dt><dd>unknown</dd>"));
    TEST_ASSERT_NOT_NULL(strstr(s_page, "<h2>Runtime</h2><dl><dt>Since start</dt><dd>0 d 00:00:59</dd>"
                                        "<dt>Last restart</dt><dd>wake-up from deep sleep</dd>"));
    // Kein deutscher Text auf der englischen Seite
    TEST_ASSERT_NULL(strstr(s_page, "Speicher"));
    TEST_ASSERT_NULL(strstr(s_page, "Betrieb"));
    TEST_ASSERT_NULL(strstr(s_page, "unbekannt"));
}

static void test_system_page_psram(void)
{
    web_system_info_t sys = C3;
    sys.psram_total = 8u * 1024u * 1024u;
    sys.psram_free = 1536u * 1024u;
    web_page_info_t info = {.system = &sys};
    TEST_ASSERT_GREATER_THAN(0, web_system_page_render(s_page, sizeof(s_page), &info));
    TEST_ASSERT_NOT_NULL(strstr(s_page, "<dt>PSRAM gesamt</dt><dd>8 MiB</dd>"
                                        "<dt>PSRAM frei</dt><dd>1536 KiB</dd></dl>"));
    info.lang = WEB_LANG_EN;
    TEST_ASSERT_GREATER_THAN(0, web_system_page_render(s_page, sizeof(s_page), &info));
    TEST_ASSERT_NOT_NULL(strstr(s_page, "<dt>PSRAM total</dt><dd>8 MiB</dd>"
                                        "<dt>PSRAM free</dt><dd>1536 KiB</dd></dl>"));
}

static void test_system_page_without_data(void)
{
    // Ohne Systemdaten: alles unbekannt, keine Revision, kein Funk
    web_page_info_t info = {.receiver_mode = true, .system = NULL};
    TEST_ASSERT_GREATER_THAN(0, web_system_page_render(s_page, sizeof(s_page), &info));
    TEST_ASSERT_NOT_NULL(strstr(s_page, "<dt>Modell</dt><dd>unbekannt</dd><dt>CPU-Kerne</dt><dd>unbekannt</dd>"
                                        "<dt>CPU-Takt</dt><dd>unbekannt</dd><dt>Funk</dt><dd>-</dd>"
                                        "<dt>Flash</dt><dd>unbekannt</dd>"));
    TEST_ASSERT_NULL(strstr(s_page, "Revision"));
    TEST_ASSERT_NOT_NULL(strstr(s_page, "<dd>0 Tg. 00:00:00</dd><dt>Letzter Neustart</dt><dd>unbekannt</dd>"
                                        "<dt>ESP-IDF</dt><dd>unbekannt</dd>"));
    // Empfänger-Modus: Menü ohne Farben
    TEST_ASSERT_NULL(strstr(s_page, "/colors"));
}

static void test_system_page_reset_names(void)
{
    // Jeder Grund hat in beiden Sprachen einen eigenen, verschiedenen Text
    web_system_info_t sys = C3;
    web_page_info_t info = {.system = &sys};
    char de[64];
    for (int r = 0; r < WEB_RESET_COUNT; r++) {
        sys.reset = (web_reset_t)r;
        info.lang = WEB_LANG_DE;
        TEST_ASSERT_GREATER_THAN(0, web_system_page_render(s_page, sizeof(s_page), &info));
        const char *p = strstr(s_page, "<dt>Letzter Neustart</dt><dd>");
        TEST_ASSERT_NOT_NULL(p);
        p += strlen("<dt>Letzter Neustart</dt><dd>");
        size_t n = strcspn(p, "<");
        TEST_ASSERT_GREATER_THAN(0, n);
        TEST_ASSERT_LESS_THAN(sizeof(de), n);
        memcpy(de, p, n);
        de[n] = '\0';

        info.lang = WEB_LANG_EN;
        TEST_ASSERT_GREATER_THAN(0, web_system_page_render(s_page, sizeof(s_page), &info));
        p = strstr(s_page, "<dt>Last restart</dt><dd>");
        TEST_ASSERT_NOT_NULL(p);
        p += strlen("<dt>Last restart</dt><dd>");
        n = strcspn(p, "<");
        TEST_ASSERT_GREATER_THAN(0, n);
        TEST_ASSERT_FALSE_MESSAGE(strncmp(de, p, n) == 0 && de[n] == '\0', de);
    }
    // Ungültiger Wert -> unbekannt
    sys.reset = (web_reset_t)99;
    info.lang = WEB_LANG_DE;
    TEST_ASSERT_GREATER_THAN(0, web_system_page_render(s_page, sizeof(s_page), &info));
    TEST_ASSERT_NOT_NULL(strstr(s_page, "<dt>Letzter Neustart</dt><dd>unbekannt</dd>"));
}

static void test_system_page_bad_args(void)
{
    web_page_info_t info = {.system = &C3};
    TEST_ASSERT_EQUAL_INT(-1, web_system_page_render(s_page, 200, &info));
    TEST_ASSERT_EQUAL_INT(-1, web_system_page_render(NULL, 10, &info));
    TEST_ASSERT_EQUAL_INT(-1, web_system_page_render(s_page, 0, &info));
    TEST_ASSERT_EQUAL_INT(-1, web_system_page_render(s_page, sizeof(s_page), NULL));
}

// --- Zuordnungen von system_info ---

static void test_chip_names(void)
{
    TEST_ASSERT_EQUAL_STRING("ESP32", system_info_chip_name(CHIP_ESP32));
    TEST_ASSERT_EQUAL_STRING("ESP32-C3", system_info_chip_name(CHIP_ESP32C3));
    TEST_ASSERT_EQUAL_STRING("ESP32-S3", system_info_chip_name(CHIP_ESP32S3));
    TEST_ASSERT_EQUAL_STRING("ESP32-C6", system_info_chip_name(CHIP_ESP32C6));
    TEST_ASSERT_EQUAL_STRING("ESP32 (?)", system_info_chip_name((esp_chip_model_t)999));
}

static void test_reset_kinds(void)
{
    TEST_ASSERT_EQUAL(WEB_RESET_UNKNOWN, system_info_reset_kind(ESP_RST_UNKNOWN));
    TEST_ASSERT_EQUAL(WEB_RESET_POWERON, system_info_reset_kind(ESP_RST_POWERON));
    TEST_ASSERT_EQUAL(WEB_RESET_EXT, system_info_reset_kind(ESP_RST_EXT));
    TEST_ASSERT_EQUAL(WEB_RESET_SW, system_info_reset_kind(ESP_RST_SW));
    TEST_ASSERT_EQUAL(WEB_RESET_PANIC, system_info_reset_kind(ESP_RST_PANIC));
    TEST_ASSERT_EQUAL(WEB_RESET_PANIC, system_info_reset_kind(ESP_RST_CPU_LOCKUP));
    TEST_ASSERT_EQUAL(WEB_RESET_WDT, system_info_reset_kind(ESP_RST_INT_WDT));
    TEST_ASSERT_EQUAL(WEB_RESET_WDT, system_info_reset_kind(ESP_RST_TASK_WDT));
    TEST_ASSERT_EQUAL(WEB_RESET_WDT, system_info_reset_kind(ESP_RST_WDT));
    TEST_ASSERT_EQUAL(WEB_RESET_DEEPSLEEP, system_info_reset_kind(ESP_RST_DEEPSLEEP));
    TEST_ASSERT_EQUAL(WEB_RESET_BROWNOUT, system_info_reset_kind(ESP_RST_BROWNOUT));
    TEST_ASSERT_EQUAL(WEB_RESET_BROWNOUT, system_info_reset_kind(ESP_RST_PWR_GLITCH));
    TEST_ASSERT_EQUAL(WEB_RESET_USB, system_info_reset_kind(ESP_RST_USB));
    TEST_ASSERT_EQUAL(WEB_RESET_OTHER, system_info_reset_kind(ESP_RST_SDIO));
    TEST_ASSERT_EQUAL(WEB_RESET_OTHER, system_info_reset_kind(ESP_RST_JTAG));
    TEST_ASSERT_EQUAL(WEB_RESET_OTHER, system_info_reset_kind(ESP_RST_EFUSE));
}

// --- Webserver: GET /system ---

static esp_err_t (*s_get_system)(httpd_req_t *req);
static char s_sent[PAGE_MAX];
static char s_status[40];
static int s_system_calls;

static esp_err_t start_stub(httpd_handle_t *handle, const httpd_config_t *config, int cmock_num_calls)
{
    *handle = FAKE_SERVER;
    return ESP_OK;
}

static esp_err_t register_stub(httpd_handle_t handle, const httpd_uri_t *uri, int cmock_num_calls)
{
    if (strcmp(uri->uri, "/system") == 0 && uri->method == HTTP_GET) {
        s_get_system = uri->handler;
    }
    return ESP_OK;
}

static esp_err_t send_stub(httpd_req_t *req, const char *buf, ssize_t len, int cmock_num_calls)
{
    TEST_ASSERT_LESS_THAN(sizeof(s_sent), (size_t)len);
    memcpy(s_sent, buf, (size_t)len);
    s_sent[len] = '\0';
    return ESP_OK;
}

static esp_err_t set_status_stub(httpd_req_t *req, const char *status, int cmock_num_calls)
{
    strlcpy(s_status, status, sizeof(s_status));
    return ESP_OK;
}

static void fake_system(web_system_info_t *out)
{
    s_system_calls++;
    *out = C3;
}

static void start_server(void (*get_system)(web_system_info_t *out), bool receiver)
{
    web_server_ctx_t ctx = {
        .client_mode = true,
        .port = 80,
        .config = {.ssid = "Heim", .hostname = "lampe"},
        .receiver_mode = receiver,
        .get_system = get_system,
    };
    s_get_system = NULL;
    s_system_calls = 0;
    s_sent[0] = s_status[0] = '\0';
    httpd_start_Stub(start_stub);
    httpd_register_uri_handler_Stub(register_stub);
    TEST_ASSERT_EQUAL(ESP_OK, web_server_start(&ctx));
    TEST_ASSERT_NOT_NULL(s_get_system);
    // Keine Cookie- und Accept-Language-Header -> deutsche Seiten
    httpd_req_get_hdr_value_str_IgnoreAndReturn(ESP_ERR_NOT_FOUND);
    httpd_resp_set_status_Stub(set_status_stub);
    httpd_resp_set_type_IgnoreAndReturn(ESP_OK);
    httpd_resp_send_Stub(send_stub);
}

static void stop_server(void)
{
    httpd_stop_ExpectAndReturn(FAKE_SERVER, ESP_OK);
    TEST_ASSERT_EQUAL(ESP_OK, web_server_stop());
}

static void test_server_system_page(void)
{
    start_server(fake_system, false);
    httpd_req_t req = {0};
    TEST_ASSERT_EQUAL(ESP_OK, s_get_system(&req));
    TEST_ASSERT_EQUAL_STRING("200 OK", s_status);
    // Daten werden bei jedem Aufruf frisch gelesen
    TEST_ASSERT_EQUAL_INT(1, s_system_calls);
    TEST_ASSERT_NOT_NULL(strstr(s_sent, "<dt>Modell</dt><dd>ESP32-C3</dd>"));
    TEST_ASSERT_NOT_NULL(strstr(s_sent, "<a href=\"/system\" class=\"cur\">System</a>"));
    TEST_ASSERT_EQUAL(ESP_OK, s_get_system(&req));
    TEST_ASSERT_EQUAL_INT(2, s_system_calls);
    stop_server();
}

static void test_server_system_page_without_callback(void)
{
    // Ohne get_system und im Empfänger-Modus: Seite trotzdem, Werte unbekannt
    start_server(NULL, true);
    httpd_req_t req = {0};
    TEST_ASSERT_EQUAL(ESP_OK, s_get_system(&req));
    TEST_ASSERT_EQUAL_STRING("200 OK", s_status);
    TEST_ASSERT_NOT_NULL(strstr(s_sent, "<dt>Modell</dt><dd>unbekannt</dd>"));
    TEST_ASSERT_NULL(strstr(s_sent, "/colors"));
    stop_server();
}

// Wird von test_main.c aufgerufen
void run_web_system_tests(void)
{
    RUN_TEST(test_status_page_has_sub_menu);
    RUN_TEST(test_system_page_german);
    RUN_TEST(test_system_page_english);
    RUN_TEST(test_system_page_psram);
    RUN_TEST(test_system_page_without_data);
    RUN_TEST(test_system_page_reset_names);
    RUN_TEST(test_system_page_bad_args);
    RUN_TEST(test_chip_names);
    RUN_TEST(test_reset_kinds);
    RUN_TEST(test_server_system_page);
    RUN_TEST(test_server_system_page_without_callback);
}
