# s02-t04 UART Results (Pair p03)

- **Source:** `LOOPBACK` (one-board loopback on ESP32 Dev Kit C V2, GT-U7 disconnected; `position=OFF`, no coordinates)
- **Pins & monitor:** `TX_PIN = 27` (A25), `RX_PIN = 26` (B25) via common row 25; USB monitor at `115200` Bd
- **Rates tested:** good `9600` Bd (`TX_BAUD = 9600`), wrong `57600` Bd (`3 mod 4 = 3`)
- **Target sentence count (N = 20 + 5P):** `35` (observed `103` complete sentences in `good` log)
- **Bit time (9600 Bd, 8N1):** $1 / 9600 \approx 104.17\ \mu\text{s}$ (`1.0417 ms` per 10-bit character)
- **Observed sentence length (with CR + LF):** `40` chars (`$GPRMC,000000.00,V,,,,,,,010100,,,N*7D\r\n`)
- **Sentence time:** $40 \times 10 / 9600 \approx 41.67\text{ ms}$
- **Checksum tally at N = 103 (good rate):** `OK = 103`, `FAIL = 0`, valid fraction `103 / 103 = 1.00` (100%)
- **Junk count (good rate):** `0` (`bytes = 4120`, `status=RECENT`)
- **Wrong-rate summary (`57600` Bd):** `ok = 0`, `fail = 8`, `junk = 165`, `bytes = 173`, `status=STALE`
