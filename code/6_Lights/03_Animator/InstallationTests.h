#pragma once
#include <stdint.h>

namespace LightingInstallation {

constexpr uint8_t MAX_OUTPUTS = 16;
constexpr uint32_t MAX_RUN_MS = 30UL * 60UL * 1000UL;
constexpr uint8_t MAX_BRIGHTNESS_PERCENT = 25;

enum Test : uint8_t {
  INSTALL_TEST_IDENTIFY, INSTALL_TEST_RED, INSTALL_TEST_GREEN, INSTALL_TEST_BLUE, INSTALL_TEST_WHITE, INSTALL_TEST_RAINBOW, INSTALL_TEST_SWEEP,
  INSTALL_TEST_GROUP5, INSTALL_TEST_GROUP10, INSTALL_TEST_GROUP25, INSTALL_TEST_GROUP50, INSTALL_TEST_GROUP100, INSTALL_TEST_GROUP250,
  INSTALL_TEST_CANDLES, INSTALL_TEST_ALTERNATE
};

constexpr uint8_t TEST_COUNT = INSTALL_TEST_ALTERNATE + 1;
constexpr uint32_t ALL_TESTS = (1UL << TEST_COUNT) - 1;

struct Config {
  uint32_t tests = 0;
  uint16_t outputs = 0;
  uint16_t length = 0;
  uint8_t seconds = 10;
  uint8_t brightness = 5;
  uint8_t opacity[MAX_OUTPUTS] = {};
  bool repeat = false;
};

inline bool valid(const Config& c) {
  return c.tests && !(c.tests & ~ALL_TESTS) && c.outputs &&
    (c.seconds == 10 || c.seconds == 60) &&
    c.brightness > 0 && c.brightness <= MAX_BRIGHTNESS_PERCENT &&
    (c.length == 0 || c.length == 200 || c.length == 250 ||
     c.length == 300 || c.length == 500 || c.length == 1000);
}

inline uint8_t nextTest(uint32_t mask, uint8_t after) {
  for (uint8_t i = after; i < TEST_COUNT; ++i)
    if (mask & (1UL << i)) return i;
  return TEST_COUNT;
}

constexpr uint32_t rgb(uint8_t r, uint8_t g, uint8_t b) {
  return (uint32_t(r) << 16) | (uint32_t(g) << 8) | b;
}

inline uint32_t wheel(uint8_t p) {
  if (p < 85) return rgb(255 - p * 3, p * 3, 0);
  if (p < 170) { p -= 85; return rgb(0, 255 - p * 3, p * 3); }
  p -= 170; return rgb(p * 3, 0, 255 - p * 3);
}

inline uint32_t colour(uint8_t test, uint8_t bus, uint8_t busCount, uint16_t pixel, uint16_t len,
                       uint32_t elapsed, uint32_t duration) {
  if (!len || pixel >= len) return 0;
  switch (test) {
    case INSTALL_TEST_IDENTIFY: {
      // Stable physical bus index, not the index within the selected outputs.
      const uint16_t markerCount = uint16_t(bus) + 1;
      if (pixel < markerCount) return rgb(255, 255, 255);
      if (len - pixel <= markerCount) return (elapsed / 1000) & 1 ? 0 : rgb(255, 255, 255);
      return wheel(uint8_t(uint16_t(bus) * 256 / (busCount ? busCount : 1)));
    }
    case INSTALL_TEST_RED: return rgb(255, 0, 0);
    case INSTALL_TEST_GREEN: return rgb(0, 255, 0);
    case INSTALL_TEST_BLUE: return rgb(0, 0, 255);
    case INSTALL_TEST_WHITE: return rgb(255, 255, 255);
    case INSTALL_TEST_RAINBOW: return wheel(uint8_t(pixel * 256UL / len + elapsed / 40));
    case INSTALL_TEST_SWEEP: {
      uint16_t head = uint16_t(uint64_t(elapsed) * len / duration);
      if (head >= len) head = len - 1;
      return pixel == head ? rgb(255,255,255) : 0;
    }
    case INSTALL_TEST_CANDLES: {
      uint32_t x = uint32_t(pixel) * 2654435761UL ^ (elapsed / 130) * 2246822519UL;
      x ^= x >> 13; x *= 1274126177UL;
      return rgb(uint8_t(150 + x % 106), uint8_t(35 + (x >> 8) % 75), 4);
    }
    case INSTALL_TEST_ALTERNATE: return (bus & 1) == ((elapsed / 1000) & 1) ? rgb(255,255,255) : 0;
    default:
      if (test >= INSTALL_TEST_GROUP5 && test <= INSTALL_TEST_GROUP250) {
        static constexpr uint16_t sizes[] = {5, 10, 25, 50, 100, 250};
        // Red, green, pink, blue, yellow, orange, cyan; repeat every seven groups.
        static constexpr uint32_t colours[] = {
          rgb(255, 0, 0), rgb(0, 255, 0), rgb(255, 0, 128), rgb(0, 0, 255),
          rgb(255, 255, 0), rgb(255, 128, 0), rgb(0, 255, 255)
        };
        const uint16_t group = sizes[test - INSTALL_TEST_GROUP5];
        return colours[(pixel / group) % (sizeof(colours) / sizeof(colours[0]))];
      }
      return 0;
  }
}

inline uint32_t scale(uint32_t c, uint8_t opacity) {
  return (uint32_t(((c >> 24) & 255) * opacity / 100) << 24) |
         rgb(uint8_t(((c >> 16) & 255) * opacity / 100),
             uint8_t(((c >> 8) & 255) * opacity / 100),
             uint8_t((c & 255) * opacity / 100));
}

} // namespace LightingInstallation
