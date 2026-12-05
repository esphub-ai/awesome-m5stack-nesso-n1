// SPDX-License-Identifier: MIT
// Hardware-independent part of Nesso N1 LED Web: the lamp effects, the green LED
// pattern, the KEY1/KEY2 state machine and the JSON state API. The host simulation
// compiles this file unchanged.
#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    LED_EFFECT_RAINBOW,
    LED_EFFECT_BREATHE,
    LED_EFFECT_SOLID,
    LED_EFFECT_BLINK,
    LED_EFFECT_CANDLE,
    LED_EFFECT_OFF,
    LED_EFFECT_COUNT,
} led_effect_t;

typedef struct {
    uint8_t r;
    uint8_t g;
    uint8_t b;
} led_rgb_t;

// What the user chooses. The color and brightness drive the lamp on the screen; the
// green LED can only be on or off and follows the effect.
typedef struct {
    led_effect_t effect;
    led_rgb_t color; // Used by the breathe, solid and blink effects
    uint8_t brightness;
} led_settings_t;

#define LED_DEFAULT_BRIGHTNESS 60
#define LED_SETTINGS_DEFAULT() \
    ((led_settings_t){.effect = LED_EFFECT_RAINBOW, .color = {0xff, 0x40, 0x00}, .brightness = LED_DEFAULT_BRIGHTNESS})

// "rainbow", "breathe", ...: the names used by the web API and the led command.
const char *led_effect_id(led_effect_t effect);
// "Rainbow", "Breathe", ...: the names shown on the screen and in the web page.
const char *led_effect_label(led_effect_t effect);
bool led_effect_parse(const char *id, led_effect_t *out);
bool led_effect_uses_color(led_effect_t effect);

// Holding KEY1 steps through these colors.
#define LED_PALETTE_SIZE 8
#define LED_STATUS_JSON_MAX 768
extern const led_rgb_t led_palette[LED_PALETTE_SIZE];
// The palette color after the first palette entry equal to current, or the first entry.
led_rgb_t led_palette_next(led_rgb_t current);

// Clicking KEY2 steps through these brightness levels.
#define LED_BRIGHTNESS_STEPS 5
extern const uint8_t led_brightness_steps[LED_BRIGHTNESS_STEPS];
// The first step above current, or the first step.
uint8_t led_brightness_next(uint8_t current);

void led_color_to_hex(led_rgb_t color, char out[8]);
// Accepts "#rrggbb" or "rrggbb".
bool led_color_parse(const char *text, led_rgb_t *out);

// The 8-bit color the effect shows at now_ms, before the brightness is applied.
led_rgb_t led_effect_color(const led_settings_t *settings, uint64_t now_ms);
// The color scaled for a brightness percentage on the screen (gamma 2.2).
led_rgb_t led_apply_brightness(led_rgb_t color, uint8_t brightness);

// The green LED (on/off only): steady for Rainbow and Solid, in step with Blink,
// lit during the bright half of each breath and on the bright Candle flickers. Off
// for the Off effect and at brightness 0.
bool led_green_on(const led_settings_t *settings, uint64_t now_ms);

// KEY1/KEY2: debounced, a short press is a click, holding it is a long press.
typedef enum {
    LED_BTN_NONE,
    LED_BTN_CLICK,
    LED_BTN_LONG_PRESS,
} led_btn_event_t;

#define LED_BTN_DEBOUNCE_MS 30
#define LED_BTN_LONG_PRESS_MS 700

typedef struct {
    bool raw;            // Last sampled level, true while pressed
    bool pressed;        // Debounced level
    bool long_reported;  // The current press already fired LED_BTN_LONG_PRESS
    uint64_t raw_since;  // When raw last changed
    uint64_t press_at;   // When the debounced press started
} led_button_t;

void led_button_init(led_button_t *button, bool pressed, uint64_t now_ms);
led_btn_event_t led_button_update(led_button_t *button, bool pressed, uint64_t now_ms);

// What the buttons do: KEY1 click, KEY1 hold, KEY2 click.
void led_settings_next_effect(led_settings_t *settings);
void led_settings_next_color(led_settings_t *settings);
void led_settings_next_brightness(led_settings_t *settings);

// Applies a JSON object such as {"effect":"solid","color":"#00ff88","brightness":50}
// or {"next":"effect"|"color"|"brightness"}. Fields that are absent keep their value.
// On error the settings are unchanged and err holds a message.
bool led_settings_apply_json(led_settings_t *settings, const char *json, char *err, size_t err_len);

typedef struct {
    const char *board;   // "Nesso N1"
    const char *ip;      // "" while offline
    bool hub_connected;
    bool tunnel;         // The esphub.sh tunnel is enabled
} led_status_info_t;

// {"board":...,"effect":...,"effects":[...],"palette":[...],"color":"#rrggbb","brightness":60,
//  "ip":...,"hub":true,"tunnel":true}. Returns the length like snprintf.
int led_status_json(const led_settings_t *settings, const led_status_info_t *info, char *buf, size_t len);

#ifdef __cplusplus
}
#endif
