// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Theannor
#include <string.h>
#include "unity.h"
#include "led_deco.h"
#include "web_form.h"
#include "web_lang.h"
#include "web_server.h"
#include "Mockesp_http_server.h"

static int s_dummy_server;
#define FAKE_SERVER ((httpd_handle_t)&s_dummy_server)

// --- Modusnamen und JSON ---

static void test_mode_names_round_trip(void)
{
    static const char *const names[] = {"candle", "stars", "string", "fade", "snow", "ember", "rocket", "signal"};
    for (unsigned m = 0; m <= LED_DECO_SIGNAL; m++) {
        TEST_ASSERT_EQUAL_STRING(names[m], led_deco_mode_name((led_deco_mode_t)m));
        TEST_ASSERT_LESS_OR_EQUAL(LED_DECO_NAME_MAX, strlen(names[m]));
        led_deco_mode_t mode = LED_DECO_CANDLE;
        TEST_ASSERT_TRUE(led_deco_mode_from_name(names[m], &mode));
        TEST_ASSERT_EQUAL(m, mode);
    }
    TEST_ASSERT_NULL(led_deco_mode_name((led_deco_mode_t)(LED_DECO_SIGNAL + 1)));
}

static void test_mode_from_name_rejects_unknown(void)
{
    led_deco_mode_t mode = LED_DECO_SNOW;
    TEST_ASSERT_FALSE(led_deco_mode_from_name("Candle", &mode));
    TEST_ASSERT_FALSE(led_deco_mode_from_name("", &mode));
    TEST_ASSERT_FALSE(led_deco_mode_from_name("rainbow", &mode));
    TEST_ASSERT_FALSE(led_deco_mode_from_name(NULL, &mode));
    TEST_ASSERT_FALSE(led_deco_mode_from_name("snow", NULL));
    TEST_ASSERT_EQUAL(LED_DECO_SNOW, mode);
}

static void test_mode_to_json(void)
{
    char buf[LED_DECO_JSON_MAX];
    TEST_ASSERT_EQUAL_INT(17, led_deco_mode_to_json(LED_DECO_SIGNAL, buf, sizeof(buf)));
    TEST_ASSERT_EQUAL_STRING("{\"mode\":\"signal\"}", buf);
    TEST_ASSERT_GREATER_THAN(0, led_deco_mode_to_json(LED_DECO_EMBER, buf, sizeof(buf)));
    TEST_ASSERT_EQUAL_STRING("{\"mode\":\"ember\"}", buf);
    TEST_ASSERT_EQUAL_INT(-1, led_deco_mode_to_json(LED_DECO_SIGNAL, buf, 17));
    TEST_ASSERT_EQUAL_INT(-1, led_deco_mode_to_json((led_deco_mode_t)99, buf, sizeof(buf)));
    TEST_ASSERT_EQUAL_INT(-1, led_deco_mode_to_json(LED_DECO_SNOW, NULL, 10));
}

static void test_mode_from_json(void)
{
    led_deco_mode_t mode = LED_DECO_SIGNAL;
    TEST_ASSERT_TRUE(led_deco_mode_from_json("{\"mode\":\"snow\"}", &mode));
    TEST_ASSERT_EQUAL(LED_DECO_SNOW, mode);
    TEST_ASSERT_TRUE(led_deco_mode_from_json(" { \"mode\" :\n\"signal\" } \n", &mode));
    TEST_ASSERT_EQUAL(LED_DECO_SIGNAL, mode);
}

static void test_mode_from_json_rejects_bad_input(void)
{
    static const char *const bad[] = {
        "", "{}", "\"snow\"", "{\"mode\":snow}", "{\"mode\":\"snow\"", "{\"mode\":\"snow\",\"x\":1}",
        "{\"mode\":\"rainbow\"}", "{\"mode\":\"signals\"}", "{\"Mode\":\"snow\"}", "{\"mode\":\"snow\"}x",
        "{\"mode\":\"sn", "{\"mode\":\"averyverylongname\"}",
    };
    for (size_t i = 0; i < sizeof(bad) / sizeof(bad[0]); i++) {
        led_deco_mode_t mode = LED_DECO_FADE;
        TEST_ASSERT_FALSE_MESSAGE(led_deco_mode_from_json(bad[i], &mode), bad[i]);
        TEST_ASSERT_EQUAL(LED_DECO_FADE, mode);
    }
    TEST_ASSERT_FALSE(led_deco_mode_from_json(NULL, &(led_deco_mode_t){0}));
}

// --- Seite und Texte ---

static char s_page[6144];

static void test_modes_page_german(void)
{
    int n = web_modes_page_render_lang(s_page, sizeof(s_page), WEB_LANG_DE);
    TEST_ASSERT_GREATER_THAN(0, n);
    // Reserve für spätere Änderungen: höchstens 3/4 des Puffers der Webseite
    TEST_ASSERT_LESS_THAN(3 * 6144 / 4, n);
    TEST_ASSERT_NOT_NULL(strstr(s_page, "<html lang=\"de\">"));
    TEST_ASSERT_NOT_NULL(strstr(s_page, "<a href=\"/modes\" class=\"cur\">Lichtmodus</a>"));
    TEST_ASSERT_NOT_NULL(strstr(s_page, "<h1>Lichtmodus</h1>"));
    // Signal zuerst, dann die Deko-Modi
    char *signal = strstr(s_page, "data-m=\"signal\">Signal<small>");
    char *candle = strstr(s_page, "data-m=\"candle\">Kerzenschein<small>");
    char *ember = strstr(s_page, "data-m=\"ember\">Kaminglut<small>");
    TEST_ASSERT_NOT_NULL(signal);
    TEST_ASSERT_NOT_NULL(candle);
    TEST_ASSERT_NOT_NULL(ember);
    TEST_ASSERT_TRUE(signal < candle && candle < ember);
    TEST_ASSERT_NOT_NULL(strstr(s_page, "data-m=\"stars\">Goldene Sterne"));
    TEST_ASSERT_NOT_NULL(strstr(s_page, "data-m=\"string\">Bunte Lichterkette"));
    TEST_ASSERT_NOT_NULL(strstr(s_page, "data-m=\"fade\">Rot-Gold-Grün"));
    TEST_ASSERT_NOT_NULL(strstr(s_page, "data-m=\"snow\">Schneefall"));
    TEST_ASSERT_NOT_NULL(strstr(s_page, "data-m=\"rocket\">Silvesterrakete"));
    TEST_ASSERT_NOT_NULL(strstr(s_page, "fetch('/api/mode'"));
    TEST_ASSERT_NOT_NULL(strstr(s_page, "Umschalten fehlgeschlagen."));
    TEST_ASSERT_NOT_NULL(strstr(s_page, "schaltet zurück auf Signal"));
}

static void test_modes_page_english(void)
{
    TEST_ASSERT_GREATER_THAN(0, web_modes_page_render_lang(s_page, sizeof(s_page), WEB_LANG_EN));
    TEST_ASSERT_NOT_NULL(strstr(s_page, "<html lang=\"en\">"));
    TEST_ASSERT_NOT_NULL(strstr(s_page, "<a href=\"/modes\" class=\"cur\">Light mode</a>"));
    TEST_ASSERT_NOT_NULL(strstr(s_page, "data-m=\"signal\">Signal<small>The palette colors twinkle"));
    TEST_ASSERT_NOT_NULL(strstr(s_page, "data-m=\"candle\">Candlelight"));
    TEST_ASSERT_NOT_NULL(strstr(s_page, "data-m=\"stars\">Golden stars"));
    TEST_ASSERT_NOT_NULL(strstr(s_page, "data-m=\"string\">Colored string"));
    TEST_ASSERT_NOT_NULL(strstr(s_page, "data-m=\"fade\">Red-gold-green"));
    TEST_ASSERT_NOT_NULL(strstr(s_page, "data-m=\"snow\">Snowfall"));
    TEST_ASSERT_NOT_NULL(strstr(s_page, "data-m=\"ember\">Embers"));
    TEST_ASSERT_NOT_NULL(strstr(s_page, "data-m=\"rocket\">Fireworks rocket"));
    TEST_ASSERT_NOT_NULL(strstr(s_page, "Switching failed."));
    TEST_ASSERT_NOT_NULL(strstr(s_page, "switches back to Signal"));
    TEST_ASSERT_NULL(strstr(s_page, "Kerzenschein"));
}

static void test_modes_page_too_small(void)
{
    TEST_ASSERT_EQUAL_INT(-1, web_modes_page_render_lang(s_page, 300, WEB_LANG_DE));
    TEST_ASSERT_EQUAL_INT(-1, web_modes_page_render_lang(NULL, 10, WEB_LANG_DE));
}

static void test_colors_page_links_modes(void)
{
    TEST_ASSERT_GREATER_THAN(0, web_colors_page_render_lang(s_page, sizeof(s_page), WEB_LANG_EN));
    TEST_ASSERT_NOT_NULL(strstr(s_page, "<a href=\"/colors\" class=\"cur\">Colors</a>"
                                        "<a href=\"/modes\">Light mode</a>"));
}

static void test_mode_error_in_both_languages(void)
{
    const char *de = web_msg(WEB_LANG_DE, WEB_MSG_MODE);
    const char *en = web_msg(WEB_LANG_EN, WEB_MSG_MODE);
    TEST_ASSERT_NOT_NULL(de);
    TEST_ASSERT_NOT_NULL(en);
    TEST_ASSERT_NOT_NULL(strstr(de, "Erwartet"));
    TEST_ASSERT_NOT_NULL(strstr(en, "Expected"));
    // Jeder Modusname steht in beiden Meldungen
    for (unsigned m = 0; m <= LED_DECO_SIGNAL; m++) {
        TEST_ASSERT_NOT_NULL(strstr(de, led_deco_mode_name((led_deco_mode_t)m)));
        TEST_ASSERT_NOT_NULL(strstr(en, led_deco_mode_name((led_deco_mode_t)m)));
    }
    // Passt als {"error":"..."} in den JSON-Puffer des Servers (256)
    char json[256];
    TEST_ASSERT_GREATER_THAN(0, web_error_json(de, json, sizeof(json)));
    TEST_ASSERT_GREATER_THAN(0, web_error_json(en, json, sizeof(json)));
}

// --- HTTP ---

static esp_err_t (*s_modes_page)(httpd_req_t *req);
static esp_err_t (*s_mode_get)(httpd_req_t *req);
static esp_err_t (*s_mode_put)(httpd_req_t *req);
static const char *s_body;
static char s_sent[6144];
static char s_status[40];
static char s_type[40];
static led_deco_mode_t s_mode;
static int s_sets;

static esp_err_t start_stub(httpd_handle_t *handle, const httpd_config_t *config, int cmock_num_calls)
{
    *handle = FAKE_SERVER;
    return ESP_OK;
}

static esp_err_t register_stub(httpd_handle_t handle, const httpd_uri_t *uri, int cmock_num_calls)
{
    if (strcmp(uri->uri, "/modes") == 0 && uri->method == HTTP_GET) {
        s_modes_page = uri->handler;
    } else if (strcmp(uri->uri, "/api/mode") == 0 && uri->method == HTTP_GET) {
        s_mode_get = uri->handler;
    } else if (strcmp(uri->uri, "/api/mode") == 0 && uri->method == HTTP_PUT) {
        s_mode_put = uri->handler;
    }
    return ESP_OK;
}

// Lesestelle im Body; put() setzt sie für jede Anfrage zurück
static size_t s_offset;
static int recv_stub(httpd_req_t *req, char *buf, size_t len, int cmock_num_calls)
{
    size_t rest = strlen(s_body) - s_offset;
    size_t n = rest < len ? rest : len;
    memcpy(buf, s_body + s_offset, n);
    s_offset += n;
    return (int)n;
}

static esp_err_t send_stub(httpd_req_t *req, const char *buf, ssize_t len, int cmock_num_calls)
{
    memcpy(s_sent, buf, (size_t)len);
    s_sent[len] = '\0';
    return ESP_OK;
}

static esp_err_t set_status_stub(httpd_req_t *req, const char *status, int cmock_num_calls)
{
    strlcpy(s_status, status, sizeof(s_status));
    return ESP_OK;
}

static esp_err_t set_type_stub(httpd_req_t *req, const char *type, int cmock_num_calls)
{
    strlcpy(s_type, type, sizeof(s_type));
    return ESP_OK;
}

static led_deco_mode_t get_mode(void)
{
    return s_mode;
}

static void set_mode(led_deco_mode_t mode)
{
    s_mode = mode;
    s_sets++;
}

static void start_server(bool receiver, bool with_callbacks)
{
    web_server_ctx_t ctx = {
        .client_mode = true,
        .port = 80,
        .config = {.ssid = "Heim", .hostname = "lampe"},
        .receiver_mode = receiver,
        .get_mode = with_callbacks ? get_mode : NULL,
        .set_mode = with_callbacks ? set_mode : NULL,
    };
    s_mode = LED_DECO_SIGNAL;
    s_sets = 0;
    s_sent[0] = s_status[0] = s_type[0] = '\0';
    s_modes_page = s_mode_get = s_mode_put = NULL;
    httpd_start_Stub(start_stub);
    httpd_register_uri_handler_Stub(register_stub);
    // Keine Cookie- und Accept-Language-Header -> deutsche Seiten
    httpd_req_get_hdr_value_str_IgnoreAndReturn(ESP_ERR_NOT_FOUND);
    TEST_ASSERT_EQUAL(ESP_OK, web_server_start(&ctx));
    TEST_ASSERT_NOT_NULL(s_modes_page);
    TEST_ASSERT_NOT_NULL(s_mode_get);
    TEST_ASSERT_NOT_NULL(s_mode_put);
    httpd_resp_set_status_Stub(set_status_stub);
    httpd_resp_set_type_Stub(set_type_stub);
    httpd_resp_send_Stub(send_stub);
}

static void stop_server(void)
{
    httpd_stop_ExpectAndReturn(FAKE_SERVER, ESP_OK);
    TEST_ASSERT_EQUAL(ESP_OK, web_server_stop());
}

static void put(const char *body)
{
    httpd_req_t req = {0};
    s_body = body;
    s_offset = 0;
    req.content_len = strlen(body);
    httpd_req_recv_Stub(recv_stub);
    TEST_ASSERT_EQUAL(ESP_OK, s_mode_put(&req));
}

static void test_http_modes_page_is_served(void)
{
    start_server(false, true);
    httpd_req_t req = {0};
    TEST_ASSERT_EQUAL(ESP_OK, s_modes_page(&req));
    TEST_ASSERT_EQUAL_STRING("200 OK", s_status);
    TEST_ASSERT_NOT_NULL(strstr(s_type, "text/html"));
    TEST_ASSERT_NOT_NULL(strstr(s_sent, "<h1>Lichtmodus</h1>"));
    stop_server();
}

static void test_http_get_and_put_mode(void)
{
    start_server(false, true);
    httpd_req_t req = {0};
    TEST_ASSERT_EQUAL(ESP_OK, s_mode_get(&req));
    TEST_ASSERT_EQUAL_STRING("200 OK", s_status);
    TEST_ASSERT_EQUAL_STRING("application/json", s_type);
    TEST_ASSERT_EQUAL_STRING("{\"mode\":\"signal\"}", s_sent);

    put("{\"mode\":\"snow\"}");
    TEST_ASSERT_EQUAL_STRING("200 OK", s_status);
    TEST_ASSERT_EQUAL_STRING("{\"mode\":\"snow\"}", s_sent);
    TEST_ASSERT_EQUAL(LED_DECO_SNOW, s_mode);
    TEST_ASSERT_EQUAL_INT(1, s_sets);

    TEST_ASSERT_EQUAL(ESP_OK, s_mode_get(&req));
    TEST_ASSERT_EQUAL_STRING("{\"mode\":\"snow\"}", s_sent);

    put("{\"mode\":\"signal\"}");
    TEST_ASSERT_EQUAL(LED_DECO_SIGNAL, s_mode);
    stop_server();
}

static void test_http_put_rejects_unknown_mode(void)
{
    start_server(false, true);
    put("{\"mode\":\"rainbow\"}");
    TEST_ASSERT_EQUAL_STRING("400 Bad Request", s_status);
    TEST_ASSERT_NOT_NULL(strstr(s_sent, "\"error\":\"Erwartet"));
    TEST_ASSERT_EQUAL_INT(0, s_sets);
    TEST_ASSERT_EQUAL(LED_DECO_SIGNAL, s_mode);
    stop_server();
}

static void test_http_put_rejects_too_large_body(void)
{
    start_server(false, true);
    httpd_req_t req = {.content_len = 5000};
    TEST_ASSERT_EQUAL(ESP_OK, s_mode_put(&req));
    TEST_ASSERT_EQUAL_STRING("400 Bad Request", s_status);
    TEST_ASSERT_EQUAL_INT(0, s_sets);
    stop_server();
}

static void test_http_receiver_gets_403(void)
{
    start_server(true, true);
    httpd_req_t req = {0};
    TEST_ASSERT_EQUAL(ESP_OK, s_mode_get(&req));
    TEST_ASSERT_EQUAL_STRING("403 Forbidden", s_status);
    TEST_ASSERT_NOT_NULL(strstr(s_sent, "ESP-NOW-Empfänger"));
    put("{\"mode\":\"snow\"}");
    TEST_ASSERT_EQUAL_STRING("403 Forbidden", s_status);
    TEST_ASSERT_EQUAL_INT(0, s_sets);
    TEST_ASSERT_EQUAL(ESP_OK, s_modes_page(&req));
    TEST_ASSERT_EQUAL_STRING("403 Forbidden", s_status);
    TEST_ASSERT_NULL(strstr(s_sent, "/api/mode"));
    stop_server();
}

static void test_http_without_callbacks_is_signal(void)
{
    start_server(false, false);
    put("{\"mode\":\"ember\"}");
    TEST_ASSERT_EQUAL_STRING("200 OK", s_status);
    TEST_ASSERT_EQUAL_STRING("{\"mode\":\"signal\"}", s_sent);
    stop_server();
}

void run_web_modes_tests(void)
{
    RUN_TEST(test_mode_names_round_trip);
    RUN_TEST(test_mode_from_name_rejects_unknown);
    RUN_TEST(test_mode_to_json);
    RUN_TEST(test_mode_from_json);
    RUN_TEST(test_mode_from_json_rejects_bad_input);
    RUN_TEST(test_modes_page_german);
    RUN_TEST(test_modes_page_english);
    RUN_TEST(test_modes_page_too_small);
    RUN_TEST(test_colors_page_links_modes);
    RUN_TEST(test_mode_error_in_both_languages);
    RUN_TEST(test_http_modes_page_is_served);
    RUN_TEST(test_http_get_and_put_mode);
    RUN_TEST(test_http_put_rejects_unknown_mode);
    RUN_TEST(test_http_put_rejects_too_large_body);
    RUN_TEST(test_http_receiver_gets_403);
    RUN_TEST(test_http_without_callbacks_is_signal);
}
