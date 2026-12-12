/**
 * @file ButtonLed.ino
 * @brief Lights the onboard LED while either of two buttons is pressed.
 *
 * Buttons are wired from GPIO1 and GPIO2 to ground and use the internal
 * pull-ups, so a pressed button reads LOW. The LED is on GPIO48.
 */

#include <Arduino.h>

namespace
{

    constexpr uint8_t kLedPin = 48;
    constexpr uint8_t kButtonPins[] = {1, 2};
    constexpr size_t kButtonCount = sizeof(kButtonPins) / sizeof(kButtonPins[0]);

    /** @brief Returns true if the button on the given pin is pressed. */
    bool isPressed(const uint8_t pin)
    {
        return digitalRead(pin) == LOW;
    }

    /** @brief Returns true if any configured button is pressed. */
    bool isAnyButtonPressed()
    {
        for (size_t index = 0; index < kButtonCount; ++index)
        {
            if (isPressed(kButtonPins[index]))
            {
                return true;
            }
        }
        return false;
    }

    /** @brief Drives the LED on or off. */
    void writeLed(const bool on)
    {
        digitalWrite(kLedPin, on ? HIGH : LOW);
    }

} // namespace

void setup()
{
    pinMode(kLedPin, OUTPUT);
    writeLed(false);
    for (size_t index = 0; index < kButtonCount; ++index)
    {
        pinMode(kButtonPins[index], INPUT_PULLUP);
    }
}

void loop()
{
    writeLed(isAnyButtonPressed());
}
