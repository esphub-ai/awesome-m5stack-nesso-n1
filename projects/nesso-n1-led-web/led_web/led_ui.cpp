// SPDX-License-Identifier: MIT
#include "led_ui.h"

#include <stdio.h>
#include <string.h>

namespace {

constexpr int kLampCx = 52;
constexpr int kLampCy = 46;
constexpr int kLampR = 33;
constexpr int kGlow = 10;

constexpr int kPanelX = 112;
constexpr int kPanelW = LED_UI_WIDTH - kPanelX - 6;
constexpr int kFooterY = LED_UI_LAMP_H;

constexpr uint32_t kBackground = 0x000000;
constexpr uint32_t kText = 0xffffff;
constexpr uint32_t kDim = 0x8a8d96;
constexpr uint32_t kFaint = 0x34373f;
constexpr uint32_t kRule = 0x1e2026;
constexpr uint32_t kOnline = 0x4cd964;
constexpr uint32_t kLampOff = 0x15171c;
constexpr uint32_t kLedOn = 0x39e46a;
constexpr uint32_t kLedOff = 0x1d3324;

uint32_t rgb888(led_rgb_t c)
{
    return ((uint32_t)c.r << 16) | ((uint32_t)c.g << 8) | c.b;
}

led_rgb_t scaled(led_rgb_t c, float k)
{
    return {(uint8_t)(c.r * k + 0.5f), (uint8_t)(c.g * k + 0.5f), (uint8_t)(c.b * k + 0.5f)};
}

bool lamp_dark(const led_ui_status_t &s, led_rgb_t shown)
{
    return s.settings.effect == LED_EFFECT_OFF || (shown.r | shown.g | shown.b) == 0;
}

}  // namespace

bool led_ui_info_changed(const led_ui_status_t *a, const led_ui_status_t *b)
{
    return a->settings.effect != b->settings.effect || a->settings.brightness != b->settings.brightness ||
           a->settings.color.r != b->settings.color.r || a->settings.color.g != b->settings.color.g ||
           a->settings.color.b != b->settings.color.b || strcmp(a->ip, b->ip) != 0 ||
           a->hub_connected != b->hub_connected || a->tunnel != b->tunnel;
}

bool led_ui_lamp_changed(const led_ui_status_t *a, const led_ui_status_t *b)
{
    return a->settings.effect != b->settings.effect || a->settings.brightness != b->settings.brightness ||
           a->live.r != b->live.r || a->live.g != b->live.g || a->live.b != b->live.b ||
           a->green_on != b->green_on;
}

void led_ui_draw_lamp(lgfx::LovyanGFX &gfx, const led_ui_status_t &s)
{
    gfx.fillRect(LED_UI_LAMP_X, LED_UI_LAMP_Y, LED_UI_LAMP_W, LED_UI_LAMP_H, kBackground);

    led_rgb_t shown = led_apply_brightness(s.live, s.settings.brightness);
    if (lamp_dark(s, shown)) {
        gfx.fillSmoothCircle(kLampCx, kLampCy, kLampR, kLampOff);
        gfx.drawCircle(kLampCx, kLampCy, kLampR, kFaint);
    } else {
        // A halo that fades out from the edge of the lamp.
        for (int i = kGlow; i >= 1; --i) {
            float k = 1.0f - (float)i / (kGlow + 1);
            gfx.fillSmoothCircle(kLampCx, kLampCy, kLampR + i, rgb888(scaled(shown, 0.6f * k * k)));
        }
        gfx.fillSmoothCircle(kLampCx, kLampCy, kLampR, rgb888(shown));
    }

    // The physical green LED, which can only be on or off.
    const int y = kLampCy + kLampR + kGlow + 9;
    gfx.fillSmoothCircle(14, y, 4, s.green_on ? kLedOn : kLedOff);
    gfx.setFont(&lgfx::fonts::DejaVu9);
    gfx.setTextDatum(lgfx::middle_left);
    gfx.setTextColor(s.green_on ? kText : kDim);
    gfx.drawString(s.green_on ? "Green LED on" : "Green LED off", 23, y);
}

void led_ui_draw_info(lgfx::LovyanGFX &gfx, const led_ui_status_t &s)
{
    const led_settings_t &set = s.settings;
    gfx.fillRect(LED_UI_LAMP_W, 0, LED_UI_WIDTH - LED_UI_LAMP_W, kFooterY, kBackground);
    gfx.fillRect(0, kFooterY, LED_UI_WIDTH, LED_UI_HEIGHT - kFooterY, kBackground);
    gfx.setTextDatum(lgfx::top_left);

    // Effect name and its position in the click order.
    gfx.setFont(&lgfx::fonts::DejaVu18);
    gfx.setTextColor(kText);
    gfx.drawString(led_effect_label(set.effect), kPanelX, 8);
    for (int i = 0; i < LED_EFFECT_COUNT; ++i) {
        gfx.fillSmoothCircle(kPanelX + 3 + i * 11, 35, 3, i == (int)set.effect ? kText : kFaint);
    }

    // Color.
    gfx.setFont(&lgfx::fonts::DejaVu12);
    if (led_effect_uses_color(set.effect)) {
        char hex[8];
        led_color_to_hex(set.color, hex);
        gfx.fillSmoothRoundRect(kPanelX, 46, 14, 14, 3, rgb888(set.color));
        gfx.setTextColor(kText);
        gfx.drawString(hex, kPanelX + 21, 47);
    } else {
        gfx.setTextColor(kDim);
        gfx.drawString(set.effect == LED_EFFECT_OFF ? "Lamp off" : "Auto color", kPanelX, 47);
    }

    // Brightness.
    char pct[8];
    snprintf(pct, sizeof(pct), "%u%%", (unsigned)set.brightness);
    gfx.setTextColor(kDim);
    gfx.drawString("Brightness", kPanelX, 66);
    gfx.setTextDatum(lgfx::top_right);
    gfx.setTextColor(kText);
    gfx.drawString(pct, kPanelX + kPanelW, 66);
    gfx.setTextDatum(lgfx::top_left);
    gfx.fillSmoothRoundRect(kPanelX, 85, kPanelW, 7, 3, kFaint);
    int fill = (kPanelW * set.brightness + 50) / 100;
    if (fill >= 7) {
        uint32_t bar = led_effect_uses_color(set.effect) ? rgb888(set.color) : kText;
        gfx.fillSmoothRoundRect(kPanelX, 85, fill, 7, 3, bar);
    } else if (fill > 0) {
        gfx.fillSmoothCircle(kPanelX + 3, 88, 3, kText);
    }

    // Where to find the web page.
    gfx.drawFastHLine(6, kFooterY + 1, LED_UI_WIDTH - 12, kRule);
    gfx.setFont(&lgfx::fonts::DejaVu12);
    if (s.ip[0]) {
        char url[32];
        snprintf(url, sizeof(url), "http://%s/", s.ip);
        gfx.setTextColor(kOnline);
        gfx.drawString(url, 6, kFooterY + 5);
    } else {
        gfx.setTextColor(kDim);
        gfx.drawString("Wi-Fi connecting...", 6, kFooterY + 5);
    }
    gfx.setFont(&lgfx::fonts::DejaVu9);
    gfx.setTextColor(s.hub_connected ? kText : kDim);
    const char *hub = s.hub_connected ? "EspHub online" : "EspHub offline";
    const char *tunnel = s.tunnel == LED_UI_TUNNEL_LIVE    ? "  |  esphub.sh in use"
                         : s.tunnel == LED_UI_TUNNEL_READY ? "  |  esphub.sh ready"
                                                           : "  |  LAN only";
    char line[48];
    snprintf(line, sizeof(line), "%s%s", hub, s.hub_connected ? tunnel : "");
    gfx.drawString(line, 6, kFooterY + 20);
}
