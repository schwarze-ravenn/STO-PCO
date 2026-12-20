# Assignment 1.2 – Divider and LED, pair 03

**Note on measurement method:** No multimeter was available at home. All "ADC" values were measured with the ESP32 ADC on GPIO34 (`analogReadMilliVolts`, 11 dB attenuation). The meter column is marked **Pending – no multimeter available**; we will repeat these measurements with a meter in Session 2.

Settings: REPORT_MS = 200 + 50 × 3 = **350 ms**.

## Divider table (R1 = 22 kΩ, R2 = 10 kΩ, tap on GPIO34)

| Quantity | Predicted | Meter | ADC |
|---|---|---|---|
| 3V3 supply | 3.30 V (nominal) | Pending – no multimeter | not measurable (above ADC range) |
| Tap voltage | 3.30 V × 10 / 32 = **1.031 V** | Pending – no multimeter | **1.124 V** (mean of log, 1.122–1.128 V) |

- Consecutive log timestamps are 350 ms apart (350–30100 ms), matching `REPORT_MS`.
- ADC vs prediction: +0.093 V (+9.0 %).
- ADC − meter (matching units): **Pending** (no multimeter reading available).

**Explanation:** For the nominal `22 kΩ / 10 kΩ` divider, the predicted tap voltage is `1.031 V` (with 5 % resistor tolerance spanning roughly `0.96–1.10 V`). The observed mean **1.124 V** sits **+0.093 V** (+9.0 %) higher, which can reflect resistor tolerance, slight deviation of the `3V3` rail from `3.30 V`, and ESP32 ADC offset/gain error (tens of millivolts). A multimeter reading of `3V3` and row `15 F–J` (pending) is needed to separate supply drift from ADC error.

## LED loop table (GPIO23 → 330 Ω → red LED → GND)

| Quantity | Predicted | Meter | ADC |
|---|---|---|---|
| U_GPIO | 3.30 V | Pending – no multimeter available (meter-only) | N/A (not measured on GPIO34)|
| U_LED | ≈ 2.0 V (typical red LED) | Pending – no multimeter available (meter-only) | N/A (not measured on GPIO34)|
| U_R | 3.30 − 2.0 = **1.30 V** | Pending – no multimeter available (meter-only) | N/A (meter-only loop)|
| LED current I = U_R / 330 Ω | **3.9 mA** | Pending – no multimeter available (meter-only) | N/A (meter-only loop)|
| Resistor power P = I² × R | **5.1 mW** | Pending – no multimeter available (meter-only) | N/A (meter-only loop)|

**Loop residual:** `|U_GPIO − U_R − U_LED|` cannot be evaluated independently because no multimeter was available to measure `U_GPIO`, `U_R`, and `U_LED` on `A–E`. Marked **Pending** until meter measurements are available.

**Explanation:** Nominal predictions assume a 3.30 V supply, a typical ~2.0 V drop across the red LED, and a `330 Ω` series resistor. When a large ADC–meter discrepancy occurs on divider setups, the first checks are the `F–J` side of row `15` and the shared `−` rail.
