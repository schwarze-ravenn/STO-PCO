#include <Arduino.h>

constexpr uint8_t PAIR_NUM = 3;
constexpr uint8_t LED_PIN = 23; // External LED on GPIO23 (change to 2 if using on-board LED).
constexpr uint8_t VERSION = (PAIR_NUM % 5) + 2; // 5 for pair 3.
constexpr uint32_t PULSE_MS = 200;
constexpr uint32_t PAUSE_MS = 1000 + 100 * PAIR_NUM; // 1300 ms for pair 3.

void setup() {
    pinMode(LED_PIN, OUTPUT);
    Serial.begin(115200);
    Serial.printf("E01 pair %u version %u\n", PAIR_NUM, VERSION);
}

void loop() {
    for (uint8_t pulse = 0; pulse < VERSION; ++pulse) {
        digitalWrite(LED_PIN, HIGH);
        Serial.printf("%lu,on\n", static_cast<unsigned long>(millis()));
        delay(PULSE_MS); // Hold the LED on.
        digitalWrite(LED_PIN, LOW);
        Serial.printf("%lu,off\n", static_cast<unsigned long>(millis()));
        delay(PULSE_MS);
    }
    delay(PAUSE_MS);
}