/**
 * @file rgb_cycle.h
 * @brief Toggles the onboard WS2812 LED between blue and red on each button press.
 */
#pragma once

#include <Arduino.h>
#include <FastLED.h>

/** @brief Result of RgbCycle::begin(). */
enum class RgbCycleResult : uint8_t
{
    Ok,                  ///< Initialised.
    InvalidDebounceTime, ///< Debounce time was zero.
};

/** @brief Non-blocking blue/red toggle on a single WS2812 LED, driven by a button. */
class RgbCycle
{
public:
    /**
     * @brief Configures the button input and LED driver, then shows blue.
     * @param debounceMilliseconds Time the button must be stable, in ms. Must be greater than 0.
     * @param brightness Global LED brightness, 0 to 255.
     * @return RgbCycleResult::Ok on success.
     * @note Call once from setup(). The button is read with the internal pull-up.
     */
    RgbCycleResult begin(uint32_t debounceMilliseconds, uint8_t brightness);

    /**
     * @brief Reads the debounced button and toggles the colour on each press.
     * @param nowMilliseconds Current time from millis(), in ms. Rollover-safe.
     * @return true if the LED colour changed.
     * @note Call on every loop() iteration. Never blocks. Not interrupt-safe.
     */
    bool update(uint32_t nowMilliseconds);

private:
    enum class Phase : uint8_t
    {
        Blue,
        Red
    };

    static constexpr uint8_t kDataPin = 48;  ///< Onboard WS2812 data pin (ESP32-S3 SuperMini).
    static constexpr uint8_t kButtonPin = 1; ///< Button between this pin and ground.
    static constexpr size_t kLedCount = 1;

    void show(Phase phase);

    CRGB leds_[kLedCount];
    Phase phase_ = Phase::Blue;
    uint32_t debounceMilliseconds_ = 0;
    uint32_t lastRawChangeMilliseconds_ = 0;
    bool lastRawPressed_ = false;
    bool stablePressed_ = false;
};
