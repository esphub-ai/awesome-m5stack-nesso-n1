# awesome-m5stack-nesso-n1

EspHub projects and firmware examples for **Arduino Nesso N1** (`m5stack/nesso-n1`).

## Supported Boards

| Board ID | Model | SoC | Flash | `m5_board_id` |
|---|---|---|---|---|
| `m5stack/nesso-n1` | Arduino Nesso N1 | `esp32c6` | 16 MB (Quad) | `23` |

## Projects

| Slug | Name | Boards | EspHub Project ID |
|---|---|---|---|
| `bar-graph` | Nesso N1 Bar Graph | `m5stack/nesso-n1` | `996e55fa-41a0-46ef-9cbc-f71d01af0dc0` |

## Local Validation & Build

```bash
npm run validate
npm test
python3 scripts/build.py --all --out dist
```
