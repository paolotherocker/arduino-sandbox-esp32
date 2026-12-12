/**
 * @file RgbCycle.ino
 * @brief Toggles the onboard RGB LED between blue and red on each button press.
 *
 * Board: ESP32-S3 SuperMini, WS2812 on GPIO48, button from GPIO1 to ground.
 * Library: FastLED (Library Manager name "FastLED").
 */
#include "rgb_cycle.h"

namespace
{
    constexpr uint32_t kDebounceMilliseconds = 30;
    constexpr uint8_t kBrightness = 32;

    RgbCycle rgbCycle;
} // namespace

void setup()
{
    if (rgbCycle.begin(kDebounceMilliseconds, kBrightness) != RgbCycleResult::Ok)
    {
        Serial.begin(115200);
        Serial.println(F("RgbCycle: invalid debounce time"));
    }
}

void loop()
{
    rgbCycle.update(millis());
}
