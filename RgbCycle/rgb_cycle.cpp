/**
 * @file rgb_cycle.cpp
 * @brief Implementation of RgbCycle.
 */
#include "rgb_cycle.h"

RgbCycleResult RgbCycle::begin(uint32_t debounceMilliseconds, uint8_t brightness)
{
    if (debounceMilliseconds == 0)
    {
        return RgbCycleResult::InvalidDebounceTime;
    }
    debounceMilliseconds_ = debounceMilliseconds;
    pinMode(kButtonPin, INPUT_PULLUP);
    // The WS2812 on this board expects GRB byte order.
    FastLED.addLeds<WS2812, kDataPin, GRB>(leds_, kLedCount);
    FastLED.setBrightness(brightness);

    lastRawPressed_ = (digitalRead(kButtonPin) == LOW);
    stablePressed_ = lastRawPressed_;
    lastRawChangeMilliseconds_ = millis();
    phase_ = Phase::Blue;
    show(phase_);
    return RgbCycleResult::Ok;
}

bool RgbCycle::update(uint32_t nowMilliseconds)
{
    const bool rawPressed = (digitalRead(kButtonPin) == LOW);
    if (rawPressed != lastRawPressed_)
    {
        lastRawPressed_ = rawPressed;
        lastRawChangeMilliseconds_ = nowMilliseconds;
        return false;
    }
    if (static_cast<uint32_t>(nowMilliseconds - lastRawChangeMilliseconds_) < debounceMilliseconds_)
    {
        return false;
    }
    if (rawPressed == stablePressed_)
    {
        return false;
    }
    stablePressed_ = rawPressed;
    if (!stablePressed_)
    {
        return false; // Toggle on press only, not on release.
    }
    phase_ = (phase_ == Phase::Blue) ? Phase::Red : Phase::Blue;
    show(phase_);
    return true;
}

void RgbCycle::show(Phase phase)
{
    leds_[0] = (phase == Phase::Blue) ? CRGB::Blue : CRGB::Red;
    FastLED.show();
}
