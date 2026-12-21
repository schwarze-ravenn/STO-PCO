# Assignment 1.4 – Trusted counter, pair 03

- Pair: `03` (odd)
- Pins: button on `GPIO32` (external pull-up to `3V3`), LED on `GPIO23` (current-limiting resistor to `GND`)
- `STABLE_MS`: `20` ms
- `ALIVE_MS`: `1300` ms (`1000 + 100 * 3`)
- Predicted alive interval: `1300` ms; predicted counts for 10 presses: `10`
- Latest `edges.log` capture: `falling_edges=10,overflow=0` (clean 10-press run)

| Problem | Cause | Hardware / Software Fix |
|---|---|---|
| Ghost presses | Floating input or RF/switching noise on open button | External pull-up resistor to `3V3` (`INPUT_PIN = 32` in `INPUT` mode) + `STABLE_MS = 20` ms debounce window |
| Double counts | Mechanical contact bounce on press/release | Candidate/accepted state-machine debounce (`candidateSince`) + increment/LED toggle only when accepted level is `LOW` |
| Misses | Blocking `delay()` or slow loop polling | Non-blocking `millis()` timing for both debounce and `alive` heartbeat (`ALIVE_MS = 1300`); no `delay()` in `loop()` |
