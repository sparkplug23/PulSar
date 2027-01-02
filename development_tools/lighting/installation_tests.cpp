// Host-side tests: g++ -std=c++11 -Wall -Wextra -pedantic development_tools/lighting/installation_tests.cpp -o installation_tests
#define RED        (uint32_t)0xFF0000
#define GREEN      (uint32_t)0x00FF00
#define BLUE       (uint32_t)0x0000FF
#define WHITE      (uint32_t)0xFFFFFF
#include "../../code/6_Lights/03_Animator/InstallationTests.h"
#include <cassert>
#include <cstdio>
using namespace LightingInstallation;

int main() {
  Config c;
  assert(!valid(c));
  c.tests = (1UL << INSTALL_TEST_IDENTIFY) | (1UL << INSTALL_TEST_GROUP50) | (1UL << INSTALL_TEST_ALTERNATE);
  c.outputs = 1;
  c.opacity[0] = 100;
  assert(valid(c));
  c.brightness = 26; assert(!valid(c)); c.brightness = 5;
  c.seconds = 11; assert(!valid(c)); c.seconds = 60;
  c.length = 501; assert(!valid(c)); c.length = 500; assert(valid(c));
  c.tests |= (1UL << TEST_COUNT); assert(!valid(c)); c.tests &= ALL_TESTS;

  assert(nextTest(c.tests, 0) == INSTALL_TEST_IDENTIFY);
  assert(nextTest(c.tests, INSTALL_TEST_IDENTIFY+1) == INSTALL_TEST_GROUP50);
  assert(nextTest(c.tests, INSTALL_TEST_GROUP50+1) == INSTALL_TEST_ALTERNATE);
  assert(nextTest(c.tests, INSTALL_TEST_ALTERNATE+1) == TEST_COUNT);
  static_assert(TEST_COUNT == 15, "WebUI has 15 tests");
  // Eight white pixels at the start and eight blinking white/black at the end.
  const uint32_t white = rgb(255,255,255);
  for (uint8_t bus = 0; bus < MAX_OUTPUTS; ++bus) {
    const uint16_t markers = bus + 1;
    const uint32_t hue = colour(INSTALL_TEST_IDENTIFY,bus,MAX_OUTPUTS,50,500,0,10000);
    assert(hue == wheel(uint8_t(bus * 256 / MAX_OUTPUTS)));
    for (uint8_t other = 0; other < bus; ++other)
      assert(hue != colour(INSTALL_TEST_IDENTIFY,other,MAX_OUTPUTS,50,500,0,10000));
    for (uint16_t j = 0; j < markers; ++j) {
      assert(colour(INSTALL_TEST_IDENTIFY,bus,MAX_OUTPUTS,j,500,0,10000) == white);
      assert(colour(INSTALL_TEST_IDENTIFY,bus,MAX_OUTPUTS,j,500,1000,10000) == white);
      assert(colour(INSTALL_TEST_IDENTIFY,bus,MAX_OUTPUTS,499-j,500,999,10000) == white);
      assert(colour(INSTALL_TEST_IDENTIFY,bus,MAX_OUTPUTS,499-j,500,1000,10000) == 0);
      assert(colour(INSTALL_TEST_IDENTIFY,bus,MAX_OUTPUTS,499-j,500,2000,10000) == white);
    }
    assert(colour(INSTALL_TEST_IDENTIFY,bus,MAX_OUTPUTS,markers,500,1000,10000) == hue);
    assert(colour(INSTALL_TEST_IDENTIFY,bus,MAX_OUTPUTS,499-markers,500,1000,10000) == hue);
    assert(colour(INSTALL_TEST_IDENTIFY,bus,MAX_OUTPUTS,500,500,0,10000) == 0);
  }
  assert(colour(INSTALL_TEST_IDENTIFY,1,4,50,500,0,10000) == wheel(64));
  assert(colour(INSTALL_TEST_IDENTIFY,7,16,0,3,1000,10000) == white);
  const uint16_t sizes[] = {5,10,25,50,100,250};
  const uint32_t palette[] = {rgb(255,0,0),rgb(0,255,0),rgb(255,0,128),rgb(0,0,255),
                              rgb(255,255,0),rgb(255,128,0),rgb(0,255,255)};
  for (uint8_t groupTest = 0; groupTest < 6; ++groupTest) {
    const uint8_t test = INSTALL_TEST_GROUP5 + groupTest;
    const uint16_t size = sizes[groupTest];
    for (uint16_t group = 0; group < 8; ++group) {
      const uint32_t expected = palette[group % 7];
      assert(colour(test,0,16,group*size,2000,0,10000) == expected);
      assert(colour(test,0,16,(group+1)*size-1,2000,1000,10000) == expected);
    }
  }
  assert(colour(INSTALL_TEST_SWEEP,0,16,0,500,0,10000) != 0);
  assert(colour(INSTALL_TEST_SWEEP,0,16,250,500,5000,10000) != 0);
  assert(colour(INSTALL_TEST_SWEEP,0,16,499,500,9999,10000) != 0);
  assert(colour(INSTALL_TEST_SWEEP,0,16,498,500,9999,10000) == 0);
  assert(colour(INSTALL_TEST_ALTERNATE,0,16,0,500,0,10000) != 0);
  assert(colour(INSTALL_TEST_ALTERNATE,0,16,0,500,1000,10000) == 0);
  assert(colour(INSTALL_TEST_ALTERNATE,1,16,0,500,1000,10000) != 0);
  assert(scale(rgb(255,100,0),0) == 0);
  assert(scale(rgb(255,100,0),50) == rgb(127,50,0));
  assert(scale(0xff000000UL,50) == 0x7f000000UL);
  assert(scale(rgb(255,100,0),100) == rgb(255,100,0));
  for (uint8_t test = 0; test < TEST_COUNT; ++test) {
    assert(colour(test,0,16,500,500,0,10000) == 0);
    assert(colour(test,0,16,0,0,0,10000) == 0);
  }
  std::puts("Installation pattern/validation tests passed");
}
