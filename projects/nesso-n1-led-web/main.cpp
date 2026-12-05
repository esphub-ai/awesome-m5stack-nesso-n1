// SPDX-License-Identifier: MIT
#include <M5Unified.h>

#include "eh_agent.h"
#include "esp_log.h"
#include "led_web.h"

static const char *TAG = "main";

extern "C" void app_main(void)
{
    // BOARD_ID (set by the build) fixes M5Unified to the Nesso N1: screen, touch, both
    // IO expanders and the AW32001/BQ27220 power chips. The lamp needs no IMU, RTC,
    // microphone or buzzer.
    auto cfg = M5.config();
    cfg.internal_imu = false;
    cfg.internal_rtc = false;
    cfg.internal_mic = false;
    cfg.internal_spk = false;
    M5.begin(cfg);
    led_web_hardware_init();

    ESP_ERROR_CHECK(eh_agent_start());

    // Serve the web page at https://<device-slug>.esphub.sh as well as on the LAN. The
    // Nesso N1 has no PSRAM, so the tunnel reserves about 47 KiB of internal RAM here.
    eh_tunnel_config_t tunnel = EH_TUNNEL_CONFIG_NO_PSRAM();
    esp_err_t err = eh_tunnel_enable(&tunnel);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "esphub.sh tunnel disabled, LAN only: %s", esp_err_to_name(err));
    }

    ESP_ERROR_CHECK(led_web_start(err == ESP_OK));
    ESP_ERROR_CHECK(eh_manage_wifi());
}
