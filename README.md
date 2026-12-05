# awesome-m5stack-nesso-n1

EspHub projects and firmware examples for **Arduino Nesso N1** (`m5stack/nesso-n1`).

## On EspHub

[EspHub](https://esphub.ai) gives coding agents such as Claude Code, Codex, and Cursor MCP tools to build, wirelessly OTA-flash, roll back, and remotely access ESP32 boards. The projects in this repository are published to the EspHub catalog and can be installed over the air.

- **Board pages:** [Arduino Nesso N1](https://esphub.ai/boards/m5stack/nesso-n1)
- **Project pages:** [Nesso N1 LED Web](https://esphub.ai/projects/nesso-n1-led-web)
- **Compare:** [Battery-powered ESP32 boards](https://esphub.ai/boards/best/esp32-battery) · [Wi-Fi 6 / Thread / Zigbee boards](https://esphub.ai/boards/best/esp32-wifi6-thread)
- **Browse:** [All M5Stack boards](https://esphub.ai/boards/m5stack) · [All ESP32 boards](https://esphub.ai/boards) · [All projects](https://esphub.ai/projects)

## Supported Boards

| Board ID | Model | SoC | Flash | `m5_board_id` |
|---|---|---|---|---|
| `m5stack/nesso-n1` | Arduino Nesso N1 | `esp32c6` | 16 MB (Quad) | `23` |

## Projects (1)

Native ESP-IDF projects only. Arduino and UiFlow examples are not carried in this repository.

| Slug | Name | Boards | EspHub Project ID |
|---|---|---|---|
| [`nesso-n1-led-web`](projects/nesso-n1-led-web) | Nesso N1 LED Web | `m5stack/nesso-n1` | `7f29cdef-c81a-46e9-930f-be7e05041574` |

## Local Validation & Build

```bash
npm run validate
npm test
python3 scripts/build.py --all --out dist
```

## Return to EspHub Bootloader

Hold the listed button while powering on the board. Keep it pressed until the application samples it at startup.

| Board | Button |
|---|---|
| `m5stack/nesso-n1` | BtnB |

For an in-app **Return to EspHub Bootloader** action, include `eh_agent.h` and call `eh_enter_bootloader()` after `eh_agent_start()` succeeds. The device restarts on success. If the call returns an error, report it in the application.
