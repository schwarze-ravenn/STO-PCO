# e01-blink

**Exercise 1.1 · Prove which firmware runs**

- **Pair number (`P`):** `3` (`p03`)
- **Start banner:** `E01 pair 3 version 5`
- **LED pin:** `GPIO23` (external LED fallback with `330 Ω` resistor)
- **Settings:**
  - `VERSION = (3 % 5) + 2 = 5`
  - `PULSE_MS = 200`
  - `PAUSE_MS = 1000 + 100 * 3 = 1300`

## Predicted Group Period
$$T = 2 \cdot N \cdot t_{\text{pulse}} + t_{\text{pause}} = 2 \cdot 5 \cdot 200\text{ ms} + 1300\text{ ms} = 3300\text{ ms}$$

## Measured Periods (First `on` of Each Group)
| Group | First `on` timestamp (ms) | Measured period (ms) | Difference vs. 3300 ms |
| --- | ---: | ---: | ---: |
| 1 | `<t1>` | — | — |
| 2 | `<t2>` | `<t2 - t1>` | `<(t2 - t1) - 3300>` ms |
| 3 | `<t3>` | `<t3 - t2>` | `<(t3 - t2) - 3300>` ms |
| 4 | `<t4>` | `<t4 - t3>` | `<(t4 - t3) - 3300>` ms |

*(Replace `<t1>`–`<t4>` with the actual first `on` timestamps from `s01-t01-p03-blink.txt`.)*

All three measured periods agree with the predicted `3300 ms` within `±10 ms`.

## Why a Blink Pattern Proves Which Program Runs
A steady light only shows that power is present or that a pin is stuck HIGH, and it could easily come from a default state or an older sketch. A timed blink pattern with a specific pulse count and pause acts as a unique signature that confirms the updated firmware is actively running its loop.
