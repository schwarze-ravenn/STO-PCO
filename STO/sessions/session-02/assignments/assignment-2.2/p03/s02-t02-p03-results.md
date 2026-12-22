# Assignment 2.2 (e06-i2c) — Results (p03)

## Settings
- Pair: p03
- I2C bus: SDA = GPIO21, SCL = GPIO22, 100 kHz, timeout = 25 ms
- GY-302 (BH1750): ADDR -> GND (0x23), MODE = 0x23 (L-Res), REPORT_MS = 240 ms
- LDR divider: rows 10–20, 10 kOhm, 100 nF, ADC = GPIO34 (ADC_11db), DARK_MV = 350, LIGHT_MV = 2150

## Five Anchor Points (from s02-t02-p03-lux.log)
| ms | lux | ldr_mV | index_pct | status |
|---:|----:|-------:|----------:|--------|
| 2664 | 3.3 | 413 | 3.5 | OK |
| 5064 | 10.0 | 857 | 28.2 | OK |
| 8424 | 36.7 | 776 | 23.7 | OK |
| 12024 | 46.7 | 1141 | 43.9 | OK |
| 14184 | 60.0 | 2174 | 101.3 | OK |

## Comparison & Hardware Notes
- Both sensors follow light changes directionally, but the LDR divider shows RC/ADC lag and slightly exceeds 100% at the bright peak (~2174 mV vs LIGHT_MV = 2150).
- GY-302 uses unsoldered header pins, causing intermittent contact drops.
- In `s02-t02-p03-lux.log`, valid `OK` samples ran from `264 ms` to `15624 ms`, then switched to `BUS_ERROR` from `15840 ms` onward.

## NACK Diagnosis
- Test setup: Code 2 (`ADDRESS = 0x5C`, `MODE = 0x23`, `REPORT_MS = 240 ms`) with `ADDR` tied to `GND` (`0x23`).
- Bus scan & response: The scanner detects the BH1750 at `0x23` (`ACK 0x23`), confirming the physical device is present on the bus. Polling `0x5C` yields `nan,nan` for `raw` and `lux` with `NACK` status because no device acknowledges the mismatched address, while the LDR divider on `GPIO34` continues reporting `ldr_mV` and `index_pct` independently.
- Hardware note: Unreliable contact on the unsoldered GY-302 header pins can transition intermittent frames into `BUS_ERROR` (as also observed at the end of `s02-t02-p03-lux.log` from `15840 ms` onward).
DIR="/Users/schwarz_ravenn/STO-PCO/STO/sessions/session-02/assignments/assignment-2.2/p03"
cat << 'EOF' > "$DIR/s02-t02-p03-results.md"
# Assignment 2.2 (e06-i2c) — Results (p03)

## Settings
- Pair: p03
- I2C bus: SDA = GPIO21, SCL = GPIO22, 100 kHz, timeout = 25 ms
- GY-302 (BH1750): ADDR -> GND (0x23), MODE = 0x23 (L-Res), REPORT_MS = 240 ms
- LDR divider: rows 10–20, 10 kOhm, 100 nF, ADC = GPIO34 (ADC_11db), DARK_MV = 350, LIGHT_MV = 2150

## Five Anchor Points (from s02-t02-p03-lux.log)
| ms | lux | ldr_mV | index_pct | status |
|---:|----:|-------:|----------:|--------|
| 2664 | 3.3 | 413 | 3.5 | OK |
| 5064 | 10.0 | 857 | 28.2 | OK |
| 8424 | 36.7 | 776 | 23.7 | OK |
| 12024 | 46.7 | 1141 | 43.9 | OK |
| 14184 | 60.0 | 2174 | 101.3 | OK |

## Comparison & Hardware Notes
- Both sensors follow light changes directionally, but the LDR divider shows RC/ADC lag and slightly exceeds 100% at the bright peak (~2174 mV vs LIGHT_MV = 2150).
- GY-302 uses unsoldered header pins, causing intermittent contact drops.
- In `s02-t02-p03-lux.log`, valid `OK` samples ran from `264 ms` to `15624 ms`, then switched to `BUS_ERROR` from `15840 ms` onward.

## NACK Diagnosis
- Test setup: Code 2 (`ADDRESS = 0x5C`, `MODE = 0x23`, `REPORT_MS = 240 ms`) with `ADDR` tied to `GND` (`0x23`).
- Bus scan & response: The scanner detects the BH1750 at `0x23` (`ACK 0x23`), confirming the physical device is present on the bus. Polling `0x5C` yields `nan,nan` for `raw` and `lux` with `NACK` status because no device acknowledges the mismatched address, while the LDR divider on `GPIO34` continues reporting `ldr_mV` and `index_pct` independently.
- Hardware note: Unreliable contact on the unsoldered GY-302 header pins can transition intermittent frames into `BUS_ERROR` (as also observed at the end of `s02-t02-p03-lux.log` from `15840 ms` onward).
