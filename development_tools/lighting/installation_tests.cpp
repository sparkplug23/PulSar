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
  c.tests = (1UL << INSTALL_TEST_IDENTIFY) | (1UL << INSTALL_TEST_GROUP50) | (1UL << INSTALL_TEST_ENDPOINTS);
  c.outputs = 1;
  c.opacity[0] = 100;
  assert(valid(c));
  c.brightness = 26; assert(!valid(c)); c.brightness = 5;
  c.seconds = 11; assert(!valid(c)); c.seconds = 60;
  c.length = 501; assert(!valid(c)); c.length = 500; assert(valid(c));
  c.tests |= (1UL << TEST_COUNT); assert(!valid(c)); c.tests &= ALL_TESTS;

  assert(nextTest(c.tests, 0) == INSTALL_TEST_IDENTIFY);
  assert(nextTest(c.tests, INSTALL_TEST_IDENTIFY+1) == INSTALL_TEST_GROUP50);
  assert(nextTest(c.tests, INSTALL_TEST_GROUP50+1) == INSTALL_TEST_ENDPOINTS);
  assert(nextTest(c.tests, INSTALL_TEST_ENDPOINTS+1) == TEST_COUNT);
  assert(colour(INSTALL_TEST_ENDPOINTS,0,0,500,0,10000) == rgb(0,255,0));
  assert(colour(INSTALL_TEST_ENDPOINTS,0,499,500,0,10000) == rgb(255,0,0));
  assert(colour(INSTALL_TEST_ENDPOINTS,0,500,500,0,10000) == 0);
  assert(colour(INSTALL_TEST_GROUP50,0,50,500,0,10000) == rgb(255,255,255));
  assert(colour(INSTALL_TEST_GROUP50,0,49,500,0,10000) != colour(INSTALL_TEST_GROUP50,0,51,500,0,10000));
  assert(colour(INSTALL_TEST_SWEEP,0,0,500,0,10000) != 0);
  assert(colour(INSTALL_TEST_SWEEP,0,250,500,5000,10000) != 0);
  assert(colour(INSTALL_TEST_SWEEP,0,499,500,9999,10000) != 0);
  assert(colour(INSTALL_TEST_SWEEP,0,498,500,9999,10000) == 0);
  assert(colour(INSTALL_TEST_ALTERNATE,0,0,500,0,10000) != 0);
  assert(colour(INSTALL_TEST_ALTERNATE,0,0,500,1000,10000) == 0);
  assert(colour(INSTALL_TEST_ALTERNATE,1,0,500,1000,10000) != 0);
  assert(scale(rgb(255,100,0),0) == 0);
  assert(scale(rgb(255,100,0),50) == rgb(127,50,0));
  assert(scale(0xff000000UL,50) == 0x7f000000UL);
  assert(scale(rgb(255,100,0),100) == rgb(255,100,0));
  for (uint8_t test = 0; test < TEST_COUNT; ++test) {
    assert(colour(test,0,500,500,0,10000) == 0);
    assert(colour(test,0,0,0,0,10000) == 0);
  }
  std::puts("Installation pattern/validation tests passed");
}
