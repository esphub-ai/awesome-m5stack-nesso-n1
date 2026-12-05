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
// Only the animated lamp goes through a frame buffer (21.6 KB), so it never flickers.
// A whole-screen buffer would take 65 KB of the ESP32-C6's RAM, which Wi-Fi, TLS and
// the esphub.sh tunnel need; the text redraws straight to the screen when it changes.
static LGFX_Sprite *s_lamp;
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

    // The lamp sprite's origin is the screen's: LED_UI_LAMP_X and LED_UI_LAMP_Y are 0.
    s_lamp = new LGFX_Sprite(&M5.Display);
    s_lamp->setColorDepth(16);
    if (!s_lamp->createSprite(LED_UI_LAMP_W, LED_UI_LAMP_H)) {
        // Draw straight to the display instead; the lamp may flicker while it redraws.
        ESP_LOGE(TAG, "No RAM for the %dx%d lamp buffer", LED_UI_LAMP_W, LED_UI_LAMP_H);
        delete s_lamp;
        s_lamp = nullptr;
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

    M5.Display.startWrite();
    if (lamp) {
        if (s_lamp) {
            led_ui_draw_lamp(*s_lamp, *status);
            s_lamp->pushSprite(LED_UI_LAMP_X, LED_UI_LAMP_Y);
        } else {
            led_ui_draw_lamp(M5.Display, *status);
        }
    }
    if (info) led_ui_draw_info(M5.Display, *status);
    M5.Display.endWrite();
    s_shown = *status;
    s_drawn = true;
}
