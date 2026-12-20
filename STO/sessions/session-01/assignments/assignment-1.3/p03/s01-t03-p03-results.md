# Assignment 1.3 – RC time constant, pair 03

## Circuit and settings
- Pair 03 is odd, so the two 10 kΩ resistors are in **series**: R = 20 kΩ (rows 10–12 and 12–15 on A–E).
- C = 100 µF electrolytic (+ to the GPIO34 node, − to GND).
- Drive pin GPIO18, measurement pin GPIO34 (ESP32 ADC, 11 dB attenuation).
- **SAMPLE_MS = 50 ms**, **PHASE_MS = 12000 ms**.

## HIGH drive voltage
No multimeter was available at home, so the 3V3 rail could not be measured. We used the **nominal 3.30 V** as the HIGH drive voltage. The ADC cannot measure it either, because it saturates at 3.155 V. **Meter measurement of the 3V3 rail: Pending – no multimeter available**, to be repeated in Session 2.

## Prediction
τ = R × C = 20 kΩ × 100 µF = **2.000 s = 2000 ms**

## Measured τ (phase 1, charging)
Target = 63.2 % × 3.30 V = **2.086 V (2086 mV)**

The two consecutive phase 1 samples that bracket the target are:

| t (ms) | ADC (mV) |
|---|---|
| 2050 | 2064 |
| 2100 | 2093 |

Neither sample equals the target, so we interpolate:

- fraction = (2086 − 2064) / (2093 − 2064) = 22 / 29 ≈ 0.759
- 0.759 × 50 ms ≈ 37.9 ms
- **τ ≈ 2050 + 37.9 = 2087.9 ms** (about **2.088 s**)

Deviation = 100 × (2087.9 − 2000) / 2000 = **+4.4 %**, which is well within ±20 %.

Cross-check from the discharge (phase 2): the voltage falls to 36.8 % of 3.30 V (1214 mV) at about **2300 ms** (2250–2300 ms: 1238 → 1213 mV), which agrees reasonably with the charging result given the lower floor and ADC offset.

## Clipped samples
- Phase 1 from **t = 6750 ms to 11950 ms** and phase 2 at **t = 50–100 ms** read 3155 mV: the ADC is saturated (upper limit), so the real voltage is higher.
- Phase 2 from **t = 7750 ms to 11950 ms** reads 142 mV: this is the ADC's lower floor, the capacitor is effectively discharged.
- Neither clipped region is used for the τ calculation (the 63.2 % point is at about 2.09 V, well inside the valid range).

## Choice of SAMPLE_MS = 50 ms
The sample spacing must be at most τ/10 = 200 ms. With 50 ms we get 40 samples per τ, so the 63.2 % point is bracketed by two samples 50 ms apart. The interpolation error is therefore small compared to τ (under 1 %).

## Choice of PHASE_MS = 12000 ms
Each phase must last at least 5τ = 10000 ms so the capacitor is practically fully charged (99.3 %) and fully discharged before the next phase starts. 12000 ms = 6τ leaves margin, and the log confirms the voltage settles at both ends (ceiling in phase 1, floor in phase 2) before the phase ends.

## Explanation of the deviation
- **Component tolerance:** electrolytic capacitors often have a tolerance of ±20 %, and the resistors ±5 %. A small tolerance shift easily explains the +4.4 % deviation.
- **Drive voltage:** the real 3V3 rail may differ slightly from the nominal 3.30 V, which shifts the 63.2 % target voltage. A meter reading (pending) would remove this uncertainty.
- **ADC accuracy:** the ESP32 ADC has offset and gain errors of tens of millivolts, which move the measured crossing time by a few tens of milliseconds.
- **Sample spacing:** with 50 ms samples, linear interpolation between two consecutive points adds only a small error because the curve is nearly straight over 50 ms.
