// SPDX-License-Identifier: MIT
#pragma once

#include <stdbool.h>

#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

// Screen and green LED. Call right after M5.begin() so the LED is dark during start-up.
void led_web_hardware_init(void);
// Restores the saved settings, then starts the screen and button task, the web server
// on port 80, the led command and EspHub messages. Needs eh_agent_start(). tunnel tells
// whether eh_tunnel_enable() succeeded, for the screen and the status JSON.
esp_err_t led_web_start(bool tunnel);

#ifdef __cplusplus
}
#endif
