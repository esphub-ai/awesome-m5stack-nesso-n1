// SPDX-License-Identifier: MIT
#include "led_board.h"

#include <M5Unified.h>

#include "esp_log.h"

static const char *TAG = "led_board";

#define KEY_EXPANDER 0  // E0, I2C 0x43
#define LED_EXPANDER 1  // E1, I2C 0x44
#define PI4IO_INPUT_STATUS 0x0f
#define KEY1_BIT 0x01
#define KEY2_BIT 0x02
#define LED_PIN 7

static bool s_ready;
static bool s_led_known;
static bool s_led_on;
static LGFX_Sprite *s_frame;  // Whole screen, so updates never flicker
static led_ui_status_t s_shown;
static bool s_drawn;

bool led_board_init(void)
{
    s_ready = M5.getBoard() == m5::board_t::board_ArduinoNessoN1;
    if (!s_ready) {
        ESP_LOGE(TAG, "M5Unified did not detect a Nesso N1 (board %d)", (int)M5.getBoard());
        return false;
    }
    M5.Display.setRotation(1);  // 240x135, as in the Arduino factory sketch
    M5.Display.fillScreen(TFT_BLACK);
    led_board_green_led(false);

    s_frame = new LGFX_Sprite(&M5.Display);
    s_frame->setColorDepth(16);
    if (!s_frame->createSprite(LED_UI_WIDTH, LED_UI_HEIGHT)) {
        // Draw straight to the display instead; parts may flicker while they redraw.
        ESP_LOGE(TAG, "No RAM for the %dx%d frame buffer", LED_UI_WIDTH, LED_UI_HEIGHT);
        delete s_frame;
        s_frame = nullptr;
    }
    return true;
}

bool led_board_read_keys(bool *key1, bool *key2)
{
    uint8_t bits;
    if (!s_ready || !M5.getIOExpander(KEY_EXPANDER).readRegister(PI4IO_INPUT_STATUS, &bits, 1)) return false;
    *key1 = (bits & KEY1_BIT) == 0;
    *key2 = (bits & KEY2_BIT) == 0;
    return true;
}

void led_board_green_led(bool on)
{
    if (!s_ready || (s_led_known && on == s_led_on)) return;
    // LED_BUILTIN is active low.
    if (M5.getIOExpander(LED_EXPANDER).digitalWrite(LED_PIN, !on)) {
        s_led_on = on;
        s_led_known = true;
    }
}

void led_board_draw(const led_ui_status_t *status, bool full)
{
    if (!s_ready) return;
    full = full || !s_drawn;
    bool info = full || led_ui_info_changed(status, &s_shown);
    bool lamp = full || led_ui_lamp_changed(status, &s_shown);
    if (!info && !lamp) return;

    lgfx::LovyanGFX &target = s_frame ? static_cast<lgfx::LovyanGFX &>(*s_frame) : M5.Display;
    if (lamp) led_ui_draw_lamp(target, *status);
    if (info) led_ui_draw_info(target, *status);
    if (s_frame) {
        if (!info) M5.Display.setClipRect(LED_UI_LAMP_X, LED_UI_LAMP_Y, LED_UI_LAMP_W, LED_UI_LAMP_H);
        s_frame->pushSprite(0, 0);
        M5.Display.clearClipRect();
    }
    s_shown = *status;
    s_drawn = true;
}
