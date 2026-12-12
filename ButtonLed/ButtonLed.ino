/**
 * @file ButtonLed.ino
 * @brief Lights the onboard RGB LED while either of two buttons is pressed.
 *
 * Buttons are wired from GPIO1 and GPIO2 to ground and use the internal
 * pull-ups, so a pressed button reads LOW. The onboard WS2812 RGB LED is on
 * GPIO48 and is driven with rgbLedWrite() at a low brightness.
 */

#include <Arduino.h>

namespace
{

    constexpr uint8_t kLedPin = 48;
    constexpr uint8_t kButtonPins[] = {1, 2};
    constexpr size_t kButtonCount = sizeof(kButtonPins) / sizeof(kButtonPins[0]);
    constexpr uint8_t kLedBrightness = 16; // 0 to 255 per channel

    bool ledOn = false;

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

    /** @brief Sets the LED to white at the configured brightness, or off. */
    void writeLed(const bool on)
    {
        const uint8_t level = on ? kLedBrightness : 0;
        rgbLedWrite(kLedPin, level, level, level);
        ledOn = on;
    }

} // namespace

void setup()
{
    for (size_t index = 0; index < kButtonCount; ++index)
    {
        pinMode(kButtonPins[index], INPUT_PULLUP);
    }
    writeLed(false);
}

void loop()
{
    const bool pressed = isAnyButtonPressed();
    if (pressed != ledOn)
    {
        writeLed(pressed);
    }
}
