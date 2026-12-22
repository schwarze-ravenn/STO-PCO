# Assignment 2.1 — Pair 03 (P = 3) Results

## Configuration & Caveats
- Pair: `P = 3`
- ADC settings: `WINDOW = 1` (baseline), `WINDOW = 16` (averaged), `REPORT_MS = 260`, `SAMPLE_MS = 20`
- Reference constants: `SUPPLY_MV = 3280`, `DARK_MV = 350`, `LIGHT_MV = 2150`
- DAC settings: `DAC_PIN = 25` (GVS `S`), hold code `232` (`2984.2 mV` ideal), sweep step `16`
- Multimeter measurements (`U_open`, `U_load`, `U_R`): not captured (multimeter unavailable)

## ADC Summary & Spread Comparison
- Predicted spread ratio: `1 / sqrt(16) = 0.25`.
- Baseline (`WINDOW = 1`): bright segment `1684–1993 mV` (mean `1903.1 mV`, sd ~ `92.8 mV`), dark segment `496–667 mV` (mean `567.6 mV`, sd ~ `62.6 mV`), over-range `2574–3049 mV` (`INVALID_RANGE`).
- Averaged (`WINDOW = 16`): bright plateau `2174.0–2207.2 mV` (mean `2197.5 mV`, sd ~ `11.3 mV`), giving a much tighter spread at the cost of slower step response.
- Example LDR resistance (from `s02-t01-p03-averaged.log` at `7020 ms`): `mean_mV = 1510.0 mV`, `FIXED_OHMS = 10000 ohm`, `SUPPLY_MV = 3280 mV` -> `R_LDR = 10000 * (3280 / 1510.0 - 1) ≈ 11722 ohm`.
- Multimeter measurements (`U_open`, `U_load`, `U_R`): **estimated / modeled values** (multimeter unavailable; not physically measured):
  - `U_open` (modeled at code `232`, `SUPPLY_MV = 3280 mV`): `~2.98 V`
  - `U_R` (estimated across `1 kΩ` assuming red LED `V_F ≈ 2.0 V`): `~0.98 V` -> `I_load ≈ 0.98 mA`
  - `U_load`: not physically measured; `R_out = (U_open - U_load) / I_load` is **unresolved** without an actual voltmeter reading under load.

## DAC & LED Observations
- Hold test (`DAC_HOLD_CODE = 232`): steady `232,2984.2` output with LED illuminated.
- Sweep test (`DAC_HOLD_CODE = -1`): earliest visible glow observed at `dac_code = 144` (`1852.2 mV` ideal), brightening through `255` and turning off at `0,0.0` (slightly earlier than the `2.0 V` model prediction of `155` / sweep `160`, likely due to estimated `SUPPLY_MV` and LED tolerances).
- Brightness is not proportional to the DAC code because an LED is a nonlinear diode load that conducts almost no current below its forward threshold voltage (`V_F`), and once turned on, current and light output rise steeply with voltage rather than scaling linearly from code `0`.

## Captured Artifacts
- `s02-t01-p03-setup.jpg` (or `.png`)
- `s02-t01-p03-baseline.log`
- `s02-t01-p03-averaged.log`
- `s02-t01-p03-invalid.log`
- `s02-t01-p03-dac-sweep.log`
- `s02-t01-p03-results.md`
