/**
 * @file Blink.ino
 * @brief Blinks the onboard LED of an ESP32-S3 SuperMini without blocking.
 *
 * The LED is on GPIO48 (shared with the WS2812 data line). Timing uses
 * millis() with rollover-safe unsigned subtraction.
 */

#include <Arduino.h>

namespace
{

    constexpr uint8_t kLedPin = 48;
    constexpr uint32_t kIntervalMilliseconds = 500;

    enum class LedState : uint8_t
    {
        Off,
        On
    };

    LedState ledState = LedState::Off;
    uint32_t lastToggleMilliseconds = 0;

    /** @brief Drives the LED to match the given state. */
    void writeLed(const LedState state)
    {
        digitalWrite(kLedPin, state == LedState::On ? HIGH : LOW);
    }

    /** @brief Toggles the LED when the interval has elapsed. */
    void updateBlink(const uint32_t nowMilliseconds)
    {
        if (nowMilliseconds - lastToggleMilliseconds < kIntervalMilliseconds)
        {
            return;
        }
        lastToggleMilliseconds = nowMilliseconds;
        ledState = (ledState == LedState::On) ? LedState::Off : LedState::On;
        writeLed(ledState);
    }

} // namespace

void setup()
{
    pinMode(kLedPin, OUTPUT);
    writeLed(ledState);
    lastToggleMilliseconds = millis();
}

void loop()
{
    updateBlink(millis());
}
