// SPDX-License-Identifier: MIT
// The 240x135 status screen: a lamp that shows the effect in the chosen color and
// brightness, the green LED state, the settings and the web address. Hardware
// independent: the host simulation renders it into a sprite.
#pragma once

#include <stdbool.h>

#include "led_logic.h"

#ifdef __cplusplus
extern "C" {
#endif

#define LED_UI_WIDTH 240
#define LED_UI_HEIGHT 135

// The lamp and the green LED indicator; redrawn on every animation frame.
#define LED_UI_LAMP_X 0
#define LED_UI_LAMP_Y 0
#define LED_UI_LAMP_W 104
#define LED_UI_LAMP_H 104

typedef enum {
    LED_UI_TUNNEL_OFF,    // eh_tunnel_enable() failed: LAN only
    LED_UI_TUNNEL_READY,  // Enabled, no browser connected
    LED_UI_TUNNEL_LIVE,   // A browser session is open through https://<device-slug>.esphub.sh
} led_ui_tunnel_t;

typedef struct {
    led_settings_t settings;
    led_rgb_t live;      // The effect's color now, before the brightness is applied
    bool green_on;       // The green LED is lit
    char ip[16];         // Empty while Wi-Fi is not connected
    bool hub_connected;  // EspHub session is up
    led_ui_tunnel_t tunnel;
} led_ui_status_t;

// True when anything outside the lamp area changed.
bool led_ui_info_changed(const led_ui_status_t *a, const led_ui_status_t *b);
// True when the lamp area changed.
bool led_ui_lamp_changed(const led_ui_status_t *a, const led_ui_status_t *b);

#ifdef __cplusplus
}

#include <M5GFX.h>

// Both draw at screen coordinates on a 240x135 target: the display or a sprite.
void led_ui_draw_lamp(lgfx::LovyanGFX &gfx, const led_ui_status_t &status);
void led_ui_draw_info(lgfx::LovyanGFX &gfx, const led_ui_status_t &status);
#endif
