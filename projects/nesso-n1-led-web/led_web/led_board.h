// SPDX-License-Identifier: MIT
// Nesso N1 hardware through M5Unified. M5.begin() runs in app_main first.
//
// Sources for the wiring: the Arduino Nesso N1 user manual (docs.arduino.cc,
// "Pinout" and "Built-in LED") and arduino-libraries/Arduino_Nesso_N1 src/expander.cpp.
//   KEY1        PI4IOE5V6408 E0 (I2C 0x43) P0, active low
//   KEY2        PI4IOE5V6408 E0 (I2C 0x43) P1, active low (held at power-on: EspHub Bootloader)
//   LED_BUILTIN PI4IOE5V6408 E1 (I2C 0x44) P7, green, active low, on/off only
//   Backlight   PI4IOE5V6408 E1 (I2C 0x44) P6, on/off only
//   Display     ST7789P3 135x240 on SPI (SCK 20, MOSI 21, DC 16, CS 17)
//   I2C         SDA 10, SCL 8
#pragma once

#include <stdbool.h>

#include "led_ui.h"

#ifdef __cplusplus
extern "C" {
#endif

#define BOARD_NAME "Nesso N1"

// Landscape screen, green LED off. False if M5Unified did not find a Nesso N1.
bool led_board_init(void);
// Reads both keys in one I2C transfer. False when the expander does not answer.
bool led_board_read_keys(bool *key1, bool *key2);
// Writes the green LED only when its state changes.
void led_board_green_led(bool on);
// Draws the screen. full redraws everything, otherwise only the parts that differ
// from the previous call.
void led_board_draw(const led_ui_status_t *status, bool full);

#ifdef __cplusplus
}
#endif
