// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Theannor
#include <stdio.h>
#include <string.h>
#include "led_deco.h"

// Farben bei voller Helligkeit (vor der Begrenzung auf die Maximalhelligkeit)
#define CANDLE_COLOR      ((led_color_t){.r = 255, .g = 120, .b = 25})   // warmweiß-bernstein
#define STAR_BASE_COLOR   ((led_color_t){.r = 255, .g = 140, .b = 50})   // Grund: Warmweiß
#define STAR_GOLD_COLOR   ((led_color_t){.r = 255, .g = 170, .b = 40})
#define STAR_WHITE_COLOR  ((led_color_t){.r = 255, .g = 230, .b = 180})
#define RED_COLOR         ((led_color_t){.r = 255, .g = 0, .b = 0})
#define GREEN_COLOR       ((led_color_t){.r = 0, .g = 255, .b = 0})
#define GOLD_COLOR        ((led_color_t){.r = 255, .g = 150, .b = 0})
#define BLUE_COLOR        ((led_color_t){.r = 0, .g = 40, .b = 255})
#define SNOW_BASE_COLOR   ((led_color_t){.r = 60, .g = 100, .b = 255})   // kühles Weißblau
#define SNOW_FLAKE_COLOR  ((led_color_t){.r = 255, .g = 255, .b = 255})
#define EMBER_LOW_COLOR   ((led_color_t){.r = 255, .g = 20, .b = 0})     // dunkle Glut: Rot
#define EMBER_HIGH_COLOR  ((led_color_t){.r = 255, .g = 90, .b = 0})     // helle Glut: Orange

// Die LEDs einer Gruppe liegen hinter demselben Lichtkanal, der ihr Licht
// mischt. Schwankt jede LED für sich, gleicht sich das im Kanal aus; Kerze und
// Glut schwanken deshalb vor allem je Gruppe gemeinsam, jede LED weicht nur
// wenig davon ab. Helligkeitsverläufe laufen über die Gammakurve
// (led_level_perceived), damit sie auch im dunklen Bereich sichtbar sind.

// Kerzenschein: Helligkeit der Gruppe wandert zufällig in diesem Bereich (vor
// der Gammakurve; mit der Abweichung je LED etwa 16-100 % LED-Stufe); die
// Mindestdauer hält das Flackern sanft
#define CANDLE_LEVEL_MIN       120
#define CANDLE_LEVEL_MAX       255
#define CANDLE_DUR_MIN_MS      600
#define CANDLE_DUR_MAX_MS      900
#define CANDLE_LED_MIN         215    // Abweichung je LED (bis etwa -15 %)
#define CANDLE_LED_DUR_MIN_MS  600
#define CANDLE_LED_DUR_MAX_MS  1500
// Einbruch wie bei Luftzug: eine Gruppe sinkt kurz auf DIP_LEVEL/255 ab
#define CANDLE_DIP_LEVEL       100
#define CANDLE_DIP_WAIT_MIN_MS 5000
#define CANDLE_DIP_WAIT_MAX_MS 15000
#define CANDLE_DIP_MIN_MS      800
#define CANDLE_DIP_MAX_MS      1200

// Goldene Sterne: wenige gleichzeitig (lange Pause), schnell aufblitzen,
// langsam ausklingen
#define STAR_BASE_LEVEL    40     // Helligkeit des Grundtons
#define STAR_WAIT_MIN_MS   12000  // Pause einer LED zwischen zwei Sternen
#define STAR_WAIT_MAX_MS   30000
#define STAR_RISE_MS       350    // Aufblitzen
#define STAR_FALL_MIN_MS   1500   // Ausklingen
#define STAR_FALL_MAX_MS   3000

// Bunte Lichterkette: jede Gruppe in einer Farbe; die Gruppen atmen
// gleichmäßig versetzt, und im dunkelsten Punkt wechselt eine Gruppe zur
// nächsten Farbe, so wandern die Farben um den Baum
#define STRING_PERIOD_MS   5000
#define STRING_LEVEL_MIN   20     // dunkelster Punkt, nach der Gammakurve

// Rot-Gold-Grün: Dauer eines Übergangs zwischen zwei Farben; oben läuft der
// Wechsel so viel später als unten, er steigt also langsam nach oben
#define FADE_STEP_MS       20000
#define FADE_RISE_MS       5000

// Schneefall: in jeder Gruppe eine Flocke von oben nach unten
#define SNOW_BASE_LEVEL    50     // Helligkeit des Grundtons
#define SNOW_STEP_MS       400    // Zeit von einer LED zur nächsten
#define SNOW_TAIL_MS       1200   // Nachleuchten hinter der Flocke
#define SNOW_PAUSE_MIN_MS  3000   // Pause bis zur nächsten Flocke derselben Gruppe
#define SNOW_PAUSE_MAX_MS  9000

// Kaminglut: Helligkeit der Gruppe (vor der Gammakurve), Abweichung je LED
#define EMBER_LEVEL_MIN        110
#define EMBER_LEVEL_MAX        255
#define EMBER_DUR_MIN_MS       600
#define EMBER_DUR_MAX_MS       2000
#define EMBER_LED_MIN          215
#define EMBER_LED_DUR_MIN_MS   400
#define EMBER_LED_DUR_MAX_MS   1200
#define EMBER_TOP_DIM          150    // oben so viel dunkler und röter (von 255)
// Auflodern: eine Gruppe wird kurz hell orange
#define EMBER_FLARE_WAIT_MIN_MS 8000
#define EMBER_FLARE_WAIT_MAX_MS 20000
#define EMBER_FLARE_MIN_MS      1000
#define EMBER_FLARE_MAX_MS      1600

// Silvesterrakete: steigt in einer zufälligen Gruppe zügig auf, leuchtet oben
// rundherum in ihrer zufälligen Farbe auf, dann fällt die Farbe langsam nach
// unten und wird dabei dunkler; nach einer zufälligen Pause die nächste
#define ROCKET_RISE_COLOR      ((led_color_t){.r = 255, .g = 120, .b = 0})  // Aufstieg: Gelb-Orange
#define ROCKET_RISE_STEP_MS    120    // Aufstieg: Zeit von einer LED zur nächsten
#define ROCKET_RISE_TAIL_MS    400    // Schweif hinter dem Kopf
#define ROCKET_FLASH_MS        100    // Aufleuchten oben (Einblenden)
#define ROCKET_FALL_STEP_MS    350    // Fallen: Zeit von einer LED zur nächsten
#define ROCKET_FALL_TAIL_MS    1200   // Nachleuchten hinter der fallenden Farbe
#define ROCKET_FALL_END_LEVEL  90     // Helligkeit ganz unten (vor der Gammakurve; oben 255)
#define ROCKET_PAUSE_MIN_MS    2000   // Pause bis zur nächsten Rakete
#define ROCKET_PAUSE_MAX_MS    8000
#define ROCKET_HUES            360    // Farbe: voll gesättigter Farbton 0..359

// Gruppen
#define DEFAULT_GROUPS     4

static const led_color_t STRING_COLORS[] = {RED_COLOR, GREEN_COLOR, GOLD_COLOR, BLUE_COLOR};
#define STRING_GROUPS (sizeof(STRING_COLORS) / sizeof(STRING_COLORS[0]))

// Farbfolge Rot -> Gold -> Grün -> Gold -> Rot
static const led_color_t FADE_COLORS[] = {RED_COLOR, GOLD_COLOR, GREEN_COLOR, GOLD_COLOR};
#define FADE_STOPS (sizeof(FADE_COLORS) / sizeof(FADE_COLORS[0]))

// Höhe einer LED auf 0 (unten) .. 255 (oben); eine Gruppe aus einer LED gilt als unten
static uint8_t height_level(const led_deco_t *d, size_t i)
{
    if (d->length[i] <= 1) {
        return 0;
    }
    return (uint8_t)(d->height[i] * 255u / (d->length[i] - 1u));
}

// Zufallszahl in lo..hi (einschließlich)
static uint32_t rand_range(led_deco_t *d, uint32_t lo, uint32_t hi)
{
    return lo + d->rand_fn() % (hi - lo + 1);
}

// Farbe mit level und danach mit brightness skalieren
static led_color_t dim(led_color_t color, uint8_t level, uint8_t brightness)
{
    return led_color_scale(led_color_scale(color, level), brightness);
}

// Wandern: neues Ziel und neue Dauer ab der aktuellen Helligkeit
static void wander_next(led_deco_t *d, led_deco_wander_t *w, uint8_t lo, uint8_t hi,
                        uint32_t dur_min, uint32_t dur_max)
{
    w->from = w->to;
    w->to = (uint8_t)rand_range(d, lo, hi);
    w->dur_ms = rand_range(d, dur_min, dur_max);
    w->elapsed_ms = 0;
}

static void wander_start(led_deco_t *d, led_deco_wander_t *w, uint8_t lo, uint8_t hi,
                         uint32_t dur_min, uint32_t dur_max)
{
    w->to = (uint8_t)rand_range(d, lo, hi);
    wander_next(d, w, lo, hi, dur_min, dur_max);
}

// Zählt weiter und liefert die aktuelle Helligkeit (linear zwischen from und to)
static uint8_t wander_update(led_deco_t *d, led_deco_wander_t *w, uint32_t dt_ms, uint8_t lo,
                             uint8_t hi, uint32_t dur_min, uint32_t dur_max)
{
    w->elapsed_ms += dt_ms;
    if (w->elapsed_ms >= w->dur_ms) {
        wander_next(d, w, lo, hi, dur_min, dur_max);
    }
    int32_t diff = (int32_t)w->to - (int32_t)w->from;
    return (uint8_t)((int32_t)w->from + diff * (int32_t)w->elapsed_ms / (int32_t)w->dur_ms);
}

// Stern: wartet, dann neues Aufleuchten mit zufälliger Farbe und Dauer
static void star_start(led_deco_t *d, led_deco_star_t *s, uint32_t wait_min)
{
    s->wait_ms = rand_range(d, wait_min, STAR_WAIT_MAX_MS);
    s->fall_ms = rand_range(d, STAR_FALL_MIN_MS, STAR_FALL_MAX_MS);
    s->white = (d->rand_fn() & 1) != 0;
    s->elapsed_ms = 0;
}

// Zählt weiter und liefert die Stärke des Sterns (0 = nur Grundton, 255 = voll)
static uint8_t star_update(led_deco_t *d, led_deco_star_t *s, uint32_t dt_ms)
{
    if (s->wait_ms > 0) {
        if (s->wait_ms > dt_ms) {
            s->wait_ms -= dt_ms;
            return 0;
        }
        dt_ms -= s->wait_ms;
        s->wait_ms = 0;
    }
    s->elapsed_ms += dt_ms;
    if (s->elapsed_ms >= STAR_RISE_MS + s->fall_ms) {
        star_start(d, s, STAR_WAIT_MIN_MS);
        return 0;
    }
    if (s->elapsed_ms < STAR_RISE_MS) {
        // Aufblitzen linear: der erste Schritt fällt schon deutlich auf
        return (uint8_t)(s->elapsed_ms * 255 / STAR_RISE_MS);
    }
    // Ausklingen über die Gammakurve: erst schnell, dann lange schwach
    uint32_t rest = STAR_RISE_MS + s->fall_ms - s->elapsed_ms;
    return led_level_perceived((uint8_t)(rest * 255 / s->fall_ms));
}

// Ereignis: wartet zufällig wait_min..wait_max, dauert dur_min..dur_max
static void burst_start(led_deco_t *d, led_deco_burst_t *b, uint32_t wait_min, uint32_t wait_max,
                        uint32_t dur_min, uint32_t dur_max)
{
    b->wait_ms = rand_range(d, wait_min, wait_max);
    b->dur_ms = rand_range(d, dur_min, dur_max);
    b->elapsed_ms = 0;
}

// Zählt weiter und liefert die Stärke des Ereignisses (Dreieck: 0 .. 255 .. 0)
static uint8_t burst_update(led_deco_t *d, led_deco_burst_t *b, uint32_t dt_ms, uint32_t wait_min,
                            uint32_t wait_max, uint32_t dur_min, uint32_t dur_max)
{
    if (b->wait_ms > 0) {
        if (b->wait_ms > dt_ms) {
            b->wait_ms -= dt_ms;
            return 0;
        }
        dt_ms -= b->wait_ms;
        b->wait_ms = 0;
    }
    b->elapsed_ms += dt_ms;
    if (b->elapsed_ms >= b->dur_ms) {
        burst_start(d, b, wait_min, wait_max, dur_min, dur_max);
        return 0;
    }
    uint32_t half = b->dur_ms / 2;
    uint32_t dist = b->elapsed_ms <= half ? b->elapsed_ms : b->dur_ms - b->elapsed_ms;
    return (uint8_t)(dist * 255 / half);
}

// Produkt zweier Stufen (255 = 1)
static uint8_t level_mul(uint8_t a, uint8_t b)
{
    return (uint8_t)(((uint32_t)a * b + 127) / 255);
}

// Lauflicht über eine LED, d = Zeit seit der Ankunft: blendet fade_ms lang bis
// zur Ankunft ein (255) und klingt danach in tail_ms aus
static uint8_t run_intensity(int32_t d, uint32_t fade_ms, uint32_t tail_ms)
{
    if (d < -(int32_t)fade_ms || d >= (int32_t)tail_ms) {
        return 0;
    }
    if (d < 0) {
        return (uint8_t)(((int32_t)fade_ms + d) * 255 / (int32_t)fade_ms);
    }
    return (uint8_t)(((int32_t)tail_ms - d) * 255 / (int32_t)tail_ms);
}

// Stärke der Flocke an LED k (0 = oberste, also die letzte im Strip)
static uint8_t snow_intensity(uint32_t flake_ms, size_t k)
{
    // Ankunft der Flocke an LED k; davor eine Schrittzeit lang Einblenden
    int32_t d = (int32_t)flake_ms - (int32_t)((k + 1) * SNOW_STEP_MS);
    return run_intensity(d, SNOW_STEP_MS, SNOW_TAIL_MS);
}

// Anzahl LEDs der Gruppe g: die ersten (count % groups) Gruppen haben eine LED mehr
static size_t group_length(const led_deco_t *d, size_t g)
{
    return d->count / d->groups + (g < d->count % d->groups ? 1 : 0);
}

// Neue Rakete: zufällige Gruppe (nur Gruppen mit LEDs), zufälliger Farbton
static void rocket_launch(led_deco_t *d)
{
    size_t used = d->count < d->groups ? d->count : d->groups;
    d->rocket_group = (uint8_t)(used > 0 ? d->rand_fn() % used : 0);
    d->rocket_color = led_color_from_hue((uint16_t)(d->rand_fn() % ROCKET_HUES));
    d->rocket_ms = 0;
}

// Dauer des Aufstiegs bis zur obersten LED der Raketengruppe
static uint32_t rocket_rise_ms(const led_deco_t *d)
{
    return (uint32_t)group_length(d, d->rocket_group) * ROCKET_RISE_STEP_MS;
}

// Zählt weiter; ist die Farbe auch in der längsten Gruppe unten ausgeklungen,
// folgt eine zufällige Pause und danach die nächste Rakete
static void rocket_update(led_deco_t *d, uint32_t dt_ms)
{
    if (d->rocket_pause_ms > 0) {
        if (d->rocket_pause_ms > dt_ms) {
            d->rocket_pause_ms -= dt_ms;
            return;
        }
        dt_ms -= d->rocket_pause_ms;
        d->rocket_pause_ms = 0;
    }
    d->rocket_ms += dt_ms;
    size_t longest = group_length(d, 0);
    uint32_t fall_ms = longest > 0 ? (uint32_t)(longest - 1) * ROCKET_FALL_STEP_MS : 0;
    uint32_t end_ms = rocket_rise_ms(d) + ROCKET_FLASH_MS + fall_ms + ROCKET_FALL_TAIL_MS;
    if (d->rocket_ms >= end_ms) {
        d->rocket_pause_ms = rand_range(d, ROCKET_PAUSE_MIN_MS, ROCKET_PAUSE_MAX_MS);
        rocket_launch(d);
    }
}

// Farbe der Rakete an LED i, skaliert auf brightness: der Aufstieg in
// Gelb-Orange, das Aufleuchten und Fallen in der Farbe der Rakete; wo sich
// beides überschneidet (oben in der Raketengruppe), gilt das hellere
static led_color_t rocket_color_at(const led_deco_t *d, size_t i, uint8_t brightness)
{
    if (d->rocket_pause_ms > 0) {
        return (led_color_t){0};
    }
    // Fallen: die oberste LED jeder Gruppe blendet nach dem Aufstieg in
    // ROCKET_FLASH_MS ein, jede tiefere ROCKET_FALL_STEP_MS später; nach unten
    // wird die Farbe dunkler bis ROCKET_FALL_END_LEVEL
    size_t from_top = (size_t)d->length[i] - 1 - d->height[i];
    int32_t since_top = (int32_t)d->rocket_ms - (int32_t)rocket_rise_ms(d);
    int32_t arrive = (int32_t)(ROCKET_FLASH_MS + from_top * ROCKET_FALL_STEP_MS);
    uint32_t fade = from_top == 0 ? ROCKET_FLASH_MS : ROCKET_FALL_STEP_MS;
    uint8_t peak = 255;
    if (d->length[i] > 1) {
        peak = (uint8_t)(255 - from_top * (255 - ROCKET_FALL_END_LEVEL) / (d->length[i] - 1u));
    }
    uint8_t level = level_mul(run_intensity(since_top - arrive, fade, ROCKET_FALL_TAIL_MS), peak);
    // Aufstieg: Kopf mit kurzem Schweif von unten nach oben
    if (d->group[i] == d->rocket_group) {
        int32_t rise = (int32_t)d->rocket_ms - (int32_t)((d->height[i] + 1u) * ROCKET_RISE_STEP_MS);
        uint8_t head = run_intensity(rise, ROCKET_RISE_STEP_MS, ROCKET_RISE_TAIL_MS);
        if (head > level) {
            return dim(ROCKET_RISE_COLOR, led_level_perceived(head), brightness);
        }
    }
    return dim(d->rocket_color, led_level_perceived(level), brightness);
}

size_t led_deco_group_count(size_t count)
{
    bool by3 = count % 3 == 0;
    bool by4 = count % 4 == 0;
    bool by5 = count % 5 == 0;
    if (by3 && !by4 && !by5) {
        return 3;
    }
    if (by5 && !by3 && !by4) {
        return 5;
    }
    return DEFAULT_GROUPS;
}

void led_deco_position(size_t count, size_t index, uint8_t *group, uint8_t *height, uint8_t *length)
{
    size_t groups = led_deco_group_count(count);
    size_t base = count / groups;
    size_t extra = count % groups;  // so viele Gruppen haben eine LED mehr
    size_t g = 0;
    size_t first = 0;  // erste LED der Gruppe g
    while (g + 1 < groups) {
        size_t len = base + (g < extra ? 1 : 0);
        if (index < first + len) {
            break;
        }
        first += len;
        g++;
    }
    size_t len = base + (g < extra ? 1 : 0);
    size_t pos = index - first;
    *group = (uint8_t)g;
    *length = (uint8_t)len;
    // Gerade Gruppen von unten nach oben, ungerade von oben nach unten
    *height = (uint8_t)(g % 2 == 0 ? pos : len - 1 - pos);
}

// Namen für die REST-API, Index = led_deco_mode_t (LED_DECO_SIGNAL zuletzt)
static const char *const MODE_NAMES[LED_DECO_MODE_COUNT + 1] = {
    [LED_DECO_CANDLE] = "candle",
    [LED_DECO_STARS] = "stars",
    [LED_DECO_STRING] = "string",
    [LED_DECO_FADE] = "fade",
    [LED_DECO_SNOW] = "snow",
    [LED_DECO_EMBER] = "ember",
    [LED_DECO_ROCKET] = "rocket",
    [LED_DECO_SIGNAL] = "signal",
};

const char *led_deco_mode_name(led_deco_mode_t mode)
{
    if ((unsigned)mode > LED_DECO_SIGNAL) {
        return NULL;
    }
    return MODE_NAMES[mode];
}

bool led_deco_mode_from_name(const char *name, led_deco_mode_t *out)
{
    if (name == NULL || out == NULL) {
        return false;
    }
    for (unsigned m = 0; m <= LED_DECO_SIGNAL; m++) {
        if (strcmp(name, MODE_NAMES[m]) == 0) {
            *out = (led_deco_mode_t)m;
            return true;
        }
    }
    return false;
}

int led_deco_mode_to_json(led_deco_mode_t mode, char *buf, size_t len)
{
    const char *name = led_deco_mode_name(mode);
    if (name == NULL || buf == NULL || len == 0) {
        return -1;
    }
    int n = snprintf(buf, len, "{\"mode\":\"%s\"}", name);
    return (n < 0 || (size_t)n >= len) ? -1 : n;
}

// Überspringt Leerraum (Leerzeichen, Tab, Zeilenumbruch)
static const char *skip_ws(const char *p)
{
    while (*p == ' ' || *p == '\t' || *p == '\n' || *p == '\r') {
        p++;
    }
    return p;
}

bool led_deco_mode_from_json(const char *json, led_deco_mode_t *out)
{
    if (json == NULL || out == NULL) {
        return false;
    }
    static const char key[] = "\"mode\"";
    const char *p = skip_ws(json);
    if (*p != '{') {
        return false;
    }
    p = skip_ws(p + 1);
    if (strncmp(p, key, sizeof(key) - 1) != 0) {
        return false;
    }
    p = skip_ws(p + sizeof(key) - 1);
    if (*p != ':') {
        return false;
    }
    p = skip_ws(p + 1);
    if (*p != '"') {
        return false;
    }
    p++;
    // Name bis zum schließenden Anführungszeichen; längere Namen gibt es nicht
    char name[LED_DECO_NAME_MAX + 1];
    size_t n = 0;
    while (*p != '"') {
        if (*p == '\0' || n >= LED_DECO_NAME_MAX) {
            return false;
        }
        name[n++] = *p++;
    }
    name[n] = '\0';
    p = skip_ws(p + 1);
    if (*p != '}' || *skip_ws(p + 1) != '\0') {
        return false;
    }
    return led_deco_mode_from_name(name, out);
}

bool led_deco_boot_requested(uint32_t marker, bool software_reset)
{
    return software_reset && marker == LED_DECO_BOOT_MARKER;
}

led_deco_mode_t led_deco_next(led_deco_mode_t mode)
{
    return (led_deco_mode_t)(((unsigned)mode + 1) % LED_DECO_MODE_COUNT);
}

void led_deco_start(led_deco_t *d, led_deco_mode_t mode, size_t count, uint32_t (*rand_fn)(void))
{
    if ((unsigned)mode >= LED_DECO_MODE_COUNT) {
        mode = LED_DECO_CANDLE;
    }
    d->mode = mode;
    d->rand_fn = rand_fn;
    d->count = count > LED_CONFIG_COUNT_MAX ? LED_CONFIG_COUNT_MAX : count;
    d->t_ms = 0;
    d->groups = led_deco_group_count(d->count);
    for (size_t g = 0; g < LED_DECO_MAX_GROUPS; g++) {
        d->flake_ms[g] = 0;
        // Erste Flocken der Gruppen zeitlich verteilt
        d->flake_pause_ms[g] = (mode == LED_DECO_SNOW && g < d->groups) ? rand_range(d, 0, SNOW_PAUSE_MAX_MS) : 0;
    }
    for (size_t i = 0; i < d->count; i++) {
        led_deco_position(d->count, i, &d->group[i], &d->height[i], &d->length[i]);
    }
    // Rakete: die erste startet sofort
    d->rocket_pause_ms = 0;
    if (mode == LED_DECO_ROCKET) {
        rocket_launch(d);
    }
    for (size_t g = 0; g < d->groups; g++) {
        // Erste Ereignisse der Gruppen zeitlich verteilt
        switch (mode) {
        case LED_DECO_CANDLE:
            wander_start(d, &d->group_wander[g], CANDLE_LEVEL_MIN, CANDLE_LEVEL_MAX,
                         CANDLE_DUR_MIN_MS, CANDLE_DUR_MAX_MS);
            burst_start(d, &d->burst[g], 0, CANDLE_DIP_WAIT_MAX_MS, CANDLE_DIP_MIN_MS, CANDLE_DIP_MAX_MS);
            break;
        case LED_DECO_EMBER:
            wander_start(d, &d->group_wander[g], EMBER_LEVEL_MIN, EMBER_LEVEL_MAX,
                         EMBER_DUR_MIN_MS, EMBER_DUR_MAX_MS);
            burst_start(d, &d->burst[g], 0, EMBER_FLARE_WAIT_MAX_MS, EMBER_FLARE_MIN_MS, EMBER_FLARE_MAX_MS);
            break;
        default:
            break;
        }
    }
    for (size_t i = 0; i < d->count; i++) {
        switch (mode) {
        case LED_DECO_CANDLE:
            wander_start(d, &d->wander[i], CANDLE_LED_MIN, 255, CANDLE_LED_DUR_MIN_MS, CANDLE_LED_DUR_MAX_MS);
            break;
        case LED_DECO_EMBER:
            wander_start(d, &d->wander[i], EMBER_LED_MIN, 255, EMBER_LED_DUR_MIN_MS, EMBER_LED_DUR_MAX_MS);
            break;
        case LED_DECO_STARS:
            // Erste Sterne über die Wartezeit verteilt, nicht alle gleichzeitig
            star_start(d, &d->star[i], 0);
            break;
        default:
            break;
        }
    }
}

void led_deco_update(led_deco_t *d, uint32_t dt_ms, uint8_t brightness, led_color_t *out)
{
    d->t_ms += dt_ms;
    const size_t count = d->count;
    uint8_t group_level[LED_DECO_MAX_GROUPS] = {0};
    uint8_t group_burst[LED_DECO_MAX_GROUPS] = {0};

    switch (d->mode) {
    case LED_DECO_CANDLE:
        for (size_t g = 0; g < d->groups; g++) {
            group_level[g] = wander_update(d, &d->group_wander[g], dt_ms, CANDLE_LEVEL_MIN,
                                           CANDLE_LEVEL_MAX, CANDLE_DUR_MIN_MS, CANDLE_DUR_MAX_MS);
            group_burst[g] = burst_update(d, &d->burst[g], dt_ms, CANDLE_DIP_WAIT_MIN_MS, CANDLE_DIP_WAIT_MAX_MS,
                                          CANDLE_DIP_MIN_MS, CANDLE_DIP_MAX_MS);
        }
        for (size_t i = 0; i < count; i++) {
            size_t g = d->group[i];
            uint8_t led = wander_update(d, &d->wander[i], dt_ms, CANDLE_LED_MIN, 255,
                                        CANDLE_LED_DUR_MIN_MS, CANDLE_LED_DUR_MAX_MS);
            uint8_t level = led_level_perceived(level_mul(group_level[g], led));
            // Einbruch: bis auf CANDLE_DIP_LEVEL/255 der Helligkeit
            uint8_t dip = (uint8_t)(255 - (255 - CANDLE_DIP_LEVEL) * group_burst[g] / 255);
            out[i] = dim(CANDLE_COLOR, level_mul(level, dip), brightness);
        }
        break;

    case LED_DECO_STARS:
        for (size_t i = 0; i < count; i++) {
            uint8_t amount = star_update(d, &d->star[i], dt_ms);
            led_color_t star = d->star[i].white ? STAR_WHITE_COLOR : STAR_GOLD_COLOR;
            led_color_t base = led_color_scale(STAR_BASE_COLOR, STAR_BASE_LEVEL);
            out[i] = led_color_scale(led_color_mix(base, star, amount), brightness);
        }
        break;

    case LED_DECO_STRING:
        for (size_t i = 0; i < count; i++) {
            // Gruppen gleichmäßig über die Periode versetzt; nach jeder Periode
            // (im dunkelsten Punkt) eine Farbe weiter
            size_t g = d->group[i];
            uint32_t phase = d->t_ms + (uint32_t)(g * STRING_PERIOD_MS / d->groups);
            size_t color = (g + phase / STRING_PERIOD_MS) % STRING_GROUPS;
            uint8_t pulse = led_level_perceived(led_pulse_level(phase, STRING_PERIOD_MS));
            uint8_t level = (uint8_t)(STRING_LEVEL_MIN + (255 - STRING_LEVEL_MIN) * pulse / 255);
            out[i] = dim(STRING_COLORS[color], level, brightness);
        }
        break;

    case LED_DECO_FADE: {
        const uint32_t period = FADE_STEP_MS * FADE_STOPS;
        for (size_t i = 0; i < count; i++) {
            // Oben läuft der Wechsel bis zu FADE_RISE_MS hinterher
            uint32_t lag = (uint32_t)height_level(d, i) * FADE_RISE_MS / 255;
            uint32_t t = (d->t_ms % period + period - lag) % period;
            uint32_t step = t / FADE_STEP_MS;
            uint8_t amount = (uint8_t)((t % FADE_STEP_MS) * 255 / FADE_STEP_MS);
            led_color_t color = led_color_mix(FADE_COLORS[step], FADE_COLORS[(step + 1) % FADE_STOPS], amount);
            out[i] = led_color_scale(color, brightness);
        }
        break;
    }

    case LED_DECO_SNOW: {
        for (size_t g = 0; g < d->groups; g++) {
            size_t len = group_length(d, g);
            if (d->flake_pause_ms[g] > 0) {
                d->flake_pause_ms[g] = d->flake_pause_ms[g] > dt_ms ? d->flake_pause_ms[g] - dt_ms : 0;
            } else {
                d->flake_ms[g] += dt_ms;
                // Flocke ist unten angekommen und nachgeleuchtet -> Pause
                if (d->flake_ms[g] >= len * SNOW_STEP_MS + SNOW_TAIL_MS) {
                    d->flake_ms[g] = 0;
                    d->flake_pause_ms[g] = rand_range(d, SNOW_PAUSE_MIN_MS, SNOW_PAUSE_MAX_MS);
                }
            }
        }
        led_color_t base = led_color_scale(SNOW_BASE_COLOR, SNOW_BASE_LEVEL);
        for (size_t i = 0; i < count; i++) {
            size_t g = d->group[i];
            // Schritte von oben: oberste LED der Gruppe ist 0
            size_t from_top = (size_t)d->length[i] - 1 - d->height[i];
            uint8_t amount = d->flake_pause_ms[g] > 0 ? 0 : snow_intensity(d->flake_ms[g], from_top);
            out[i] = led_color_scale(led_color_mix(base, SNOW_FLAKE_COLOR, amount), brightness);
        }
        break;
    }

    case LED_DECO_ROCKET:
        rocket_update(d, dt_ms);
        for (size_t i = 0; i < count; i++) {
            out[i] = rocket_color_at(d, i, brightness);
        }
        break;

    case LED_DECO_EMBER:
    default:
        for (size_t g = 0; g < d->groups; g++) {
            group_level[g] = wander_update(d, &d->group_wander[g], dt_ms, EMBER_LEVEL_MIN,
                                           EMBER_LEVEL_MAX, EMBER_DUR_MIN_MS, EMBER_DUR_MAX_MS);
            group_burst[g] = burst_update(d, &d->burst[g], dt_ms, EMBER_FLARE_WAIT_MIN_MS,
                                          EMBER_FLARE_WAIT_MAX_MS, EMBER_FLARE_MIN_MS, EMBER_FLARE_MAX_MS);
        }
        for (size_t i = 0; i < count; i++) {
            size_t g = d->group[i];
            uint8_t led = wander_update(d, &d->wander[i], dt_ms, EMBER_LED_MIN, 255,
                                        EMBER_LED_DUR_MIN_MS, EMBER_LED_DUR_MAX_MS);
            uint8_t glow = level_mul(group_level[g], led);
            // Auflodern hebt die Glut zum vollen Orange
            glow = (uint8_t)(glow + (255 - glow) * group_burst[g] / 255);
            // Je heller, desto mehr Orange; nach oben dunkler und röter
            uint8_t top = (uint8_t)(255 - height_level(d, i) * EMBER_TOP_DIM / 255);
            uint8_t amount = level_mul(glow, top);
            uint8_t level = level_mul(led_level_perceived(glow), top);
            out[i] = dim(led_color_mix(EMBER_LOW_COLOR, EMBER_HIGH_COLOR, amount), level, brightness);
        }
        break;
    }
}
