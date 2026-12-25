// What the fish tank monitor decides: when to warn and when to beep. It uses no Arduino code, so it
// can also be tested on a computer. Times are millis(), and only differences are used, so it does
// not matter that they start again after 49 days.
#pragma once
#include <stdint.h>

namespace tank {

constexpr uint32_t kMinute = 60000;
constexpr int16_t kBackBy = 3;                      // tenths inside a limit before a warning ends
constexpr uint32_t kFreshTime = 5 * kMinute;        // how long a reading counts as the present one
constexpr uint32_t kLostTime = 10 * kMinute;        // no answer from the probe for this long
constexpr uint32_t kSteadyTime = kMinute;           // water back for this long ends a warning

struct Limits {
  int16_t high, low;  // tenths of a degree
  uint32_t delayMs;
};

// The temperature probe. The first look counts as an answer, so a missing probe is told as well.
class Temperature {
 public:
  // A new reading, in tenths of a degree.
  void read(int16_t t, uint32_t now, const Limits& limits) {
    looked(now);
    answeredAt_ = now;
    known_ = true;
    fault_ = false;
    value_ = t;
    // Once outside, it has to come a little way back in.
    const bool warm = t > limits.high - (side_ > 0 ? kBackBy : 0);
    const bool cold = !warm && t < limits.low + (side_ < 0 ? kBackBy : 0);
    const int side = warm ? 1 : (cold ? -1 : 0);
    if (side != side_) {
      side_ = side;
      since_ = now;
      alarm_ = false;
    }
    if (side_ != 0 && now - since_ >= limits.delayMs) alarm_ = true;
  }

  // Call this instead when the probe did not answer. A warning stays: nothing says that it is over.
  void missed(uint32_t now) {
    looked(now);
    if (now - answeredAt_ >= kLostTime) fault_ = true;
  }

  bool hasReading(uint32_t now) const { return known_ && !fault_ && now - answeredAt_ < kFreshTime; }
  int16_t value() const { return value_; }
  bool alarm() const { return alarm_; }
  bool fault() const { return fault_; }

 private:
  void looked(uint32_t now) {
    if (looked_) return;
    looked_ = true;
    answeredAt_ = now;
  }
  bool looked_ = false, known_ = false, fault_ = false, alarm_ = false;
  int side_ = 0;  // 1 too warm, -1 too cold
  int16_t value_ = 0;
  uint32_t answeredAt_ = 0, since_ = 0;
};

// The float switch: closed while the water carries the float, so a broken wire warns too.
// Ripples make it flicker near the limit. Time without water counts up and time with water counts
// back, so that flicker neither hides low water nor warns by itself.
class Water {
 public:
  void read(bool there, uint32_t now, uint32_t delayMs) {
    const uint32_t passed = started_ ? now - readAt_ : 0;
    if (!started_ || there != there_) changedAt_ = now;
    // The time since the last look counts for what that look saw.
    if (started_ && !there_) missing_ += passed;
    else missing_ = missing_ > passed ? missing_ - passed : 0;
    if (missing_ > delayMs) missing_ = delayMs;
    started_ = true;
    there_ = there;
    readAt_ = now;
    if (!there && missing_ >= delayMs) {
      low_ = true;
    } else if (low_ && there && now - changedAt_ >= kSteadyTime) {
      low_ = false;
      missing_ = 0;
    }
  }
  bool low() const { return low_; }

 private:
  bool started_ = false, there_ = true, low_ = false;
  uint32_t readAt_ = 0, changedAt_ = 0, missing_ = 0;
};

// When to beep: often at first, then every ten minutes so that the battery lasts.
class Beeper {
 public:
  static constexpr uint32_t kOftenFor = 15 * kMinute;
  static constexpr uint32_t kSeldom = 10 * kMinute;

  // Returns how many times to beep now: 3 for the temperature or its probe, 2 for the water, 0 for
  // not now. The temperature goes first, because it can become dangerous sooner.
  int beeps(bool temperature, bool water, uint32_t now) {
    const int kind = temperature ? 3 : (water ? 2 : 0);
    if (kind != kind_) {
      kind_ = kind;
      since_ = now;
    } else if (kind == 0 || now - lastAt_ < (now - since_ < kOftenFor ? kMinute : kSeldom)) {
      return 0;
    }
    lastAt_ = now;
    return kind;
  }

 private:
  int kind_ = 0;
  uint32_t since_ = 0, lastAt_ = 0;
};

// Raw DS18B20 reading (sixteenths of a degree) to tenths, rounded.
inline int16_t tenths(int16_t raw) {
  const int32_t scaled = static_cast<int32_t>(raw) * 10;
  return static_cast<int16_t>((scaled + (scaled < 0 ? -8 : 8)) / 16);
}

}  // namespace tank
