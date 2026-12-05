# Nesso N1 LED Web

A lamp for the **Arduino Nesso N1** (`m5stack/nesso-n1`, ESP32-C6, 16 MB flash, no PSRAM) that you control from its keys, a web page or EspHub.

The Nesso N1 has no RGB LED. Its only programmable LED is a green LED (`LED_BUILTIN`) on an I/O expander, which can only be on or off. So the 1.14" screen is the lamp: it shows the effect in the chosen color and brightness, and the green LED blinks in step with the effect.

## Hardware

| Part | Connection | Use here |
|---|---|---|
| Green LED (`LED_BUILTIN`) | PI4IOE5V6408 E1 (I2C `0x44`) P7, active low | On for Rainbow and Solid, blinks with Blink, lit in the bright half of each breath and on bright Candle flickers, off for Off and at 0% |
| KEY1 | PI4IOE5V6408 E0 (I2C `0x43`) P0, active low | Click: next effect. Hold 0.7 s: next color |
| KEY2 | PI4IOE5V6408 E0 (I2C `0x43`) P1, active low | Click: next brightness (10, 25, 50, 75, 100%). Held at power-on: EspHub Bootloader |
| 1.14" 135x240 ST7789P3 screen | SPI SCK 20, MOSI 21, DC 16, CS 17; backlight E1 P6 (on/off) | The lamp and the status, landscape |
| I2C bus | SDA 10, SCL 8 | Both expanders |

Sources: the [Arduino Nesso N1 user manual](https://docs.arduino.cc/tutorials/nesso-n1/user-manual/) (pinout table, "Built-in LED": `LED_BUILTIN` is E1.P7 and uses inverted logic), [arduino-libraries/Arduino_Nesso_N1](https://github.com/arduino-libraries/Arduino_Nesso_N1/blob/e357a41d955ae257fff2ca28f8a8e161067e1ed5/src/expander.cpp) `src/expander.cpp` (expander pins), and M5Unified/M5GFX, which drive the screen, the expanders and the power chips for `board_ArduinoNessoN1`. No vendor source is copied.

## Keys

| Action | Result |
|---|---|
| KEY1 click | Next effect: Rainbow, Breathe, Solid, Blink, Candle, Off |
| KEY1 hold for 0.7 s | Next palette color. Rainbow, Candle and Off switch to Solid so the color shows. |
| KEY2 click | Next brightness: 10, 25, 50, 75, 100% |

The screen shows the lamp, the green LED state, the effect, the color, the brightness, the web address and whether EspHub and the esphub.sh tunnel are up. Brightness is the lamp's light output; the screen applies a 2.2 gamma, and the backlight stays on. Settings are saved 2 s after the last change and restored at boot.

## Web page

- LAN: `http://<device-ip>/`, shown on the screen once Wi-Fi is up.
- Anywhere: `https://<device-slug>.esphub.sh` through the EspHub tunnel, signed in with the EspHub account that owns the device. The Nesso N1 has no PSRAM, so the tunnel reserves about 47 KiB of internal RAM at boot (`EH_TUNNEL_CONFIG_NO_PSRAM()`). If that fails, the screen shows "LAN only".

The page polls the device every 2 s, so key presses show up in the browser.

### API

| Method | Path | Body | Response |
|---|---|---|---|
| `GET` | `/api/state` | | Status JSON |
| `POST` | `/api/state` | `{"effect":"solid","color":"#00ff88","brightness":50}` or `{"next":"effect"}` / `{"next":"color"}` / `{"next":"brightness"}`. Absent fields are kept. | Status JSON, or `400` with `{"ok":false,"error":...}` |

Status JSON: `{"board":"Nesso N1","effect":"solid","effects":[...],"palette":[...],"color":"#00ff88","brightness":50,"ip":"192.168.1.42","hub":true,"tunnel":true}`.

## EspHub

- `devices_send` payloads: `"status"`, `"next"`, or the same object as `POST /api/state`. A message with an ID gets the status JSON as its reply.
- Console command: `led [status|next|effect <name>|color <#rrggbb|next>|brightness <0..100|next>]`.
- Every change is logged with `ESP_LOGI` and sent as an `led_state` event with its source (`button`, `web`, `esphub` or `command`).
