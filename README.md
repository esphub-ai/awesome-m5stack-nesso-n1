# awesome-m5stack-nesso-n1

EspHub projects and firmware examples for **Arduino Nesso N1** (`m5stack/nesso-n1`).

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
