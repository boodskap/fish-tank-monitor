// Tests of the decisions in tank_logic.h. Runs on a computer: tests/run.sh
#include "../firmware/fish_tank_monitor/tank_logic.h"

#include <cstdio>
#include <cstdlib>

using namespace tank;

static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)

static const Limits limits = {300, 220, 30 * kMinute};

// Reads the same temperature every two minutes. Returns the time after it.
static uint32_t hold(Temperature& p, int16_t t, uint32_t now, uint32_t minutes) {
  for (uint32_t end = now + minutes * kMinute; now != end; now += 2 * kMinute) p.read(t, now, limits);
  return now;
}

static void temperatures(uint32_t now) {
  Temperature p;
  now = hold(p, 260, now, 60);
  CHECK(!p.alarm() && !p.fault() && p.value() == 260);
  now = hold(p, 300, now, 60);  // on the limit is still inside
  CHECK(!p.alarm());
  now = hold(p, 301, now, 28);
  CHECK(!p.alarm());
  now = hold(p, 301, now, 6);
  CHECK(p.alarm());
  now = hold(p, 298, now, 10);  // not far enough back
  CHECK(p.alarm());
  now = hold(p, 297, now, 2);
  CHECK(!p.alarm());
  // Short visits outside do not add up
  for (int i = 0; i < 10; i++) {
    now = hold(p, 310, now, 20);
    now = hold(p, 260, now, 4);
  }
  CHECK(!p.alarm());
  // From too warm straight to too cold: the time starts again
  now = hold(p, 310, now, 40);
  CHECK(p.alarm());
  now = hold(p, 200, now, 20);
  CHECK(!p.alarm());
  now = hold(p, 200, now, 20);
  CHECK(p.alarm());
}

static void lostProbe(uint32_t now) {
  Temperature p;
  now = hold(p, 260, now, 10);
  CHECK(p.hasReading(now));
  for (int i = 0; i < 3; i++) p.missed(now += 2 * kMinute);
  CHECK(!p.fault() && !p.hasReading(now));
  for (int i = 0; i < 3; i++) p.missed(now += 2 * kMinute);
  CHECK(p.fault());
  p.read(260, now, limits);
  CHECK(!p.fault() && p.hasReading(now));
  // Never there at all
  Temperature none;
  for (int i = 0; i < 7; i++) none.missed(now += 2 * kMinute);
  CHECK(none.fault() && !none.hasReading(now));
}

static uint32_t look(Water& w, bool there, uint32_t now, uint32_t seconds) {
  for (uint32_t end = now + seconds * 1000; now != end; now += 2000) w.read(there, now, limits.delayMs);
  return now;
}

static void waterLevel(uint32_t now) {
  Water w;
  now = look(w, true, now, 3600);
  CHECK(!w.low());
  now = look(w, false, now, 29 * 60);
  CHECK(!w.low());
  now = look(w, false, now, 2 * 60);
  CHECK(w.low());
  now = look(w, true, now, 30);
  CHECK(w.low());  // only a wave so far
  now = look(w, true, now, 40);
  CHECK(!w.low());
  // A wave now and then does not hide low water
  for (int i = 0; i < 200 && !w.low(); i++) {
    now = look(w, false, now, 18);
    now = look(w, true, now, 4);
  }
  CHECK(w.low());
  // And a dip now and then does not warn
  Water calm;
  for (int i = 0; i < 1000; i++) {
    now = look(calm, true, now, 18);
    now = look(calm, false, now, 4);
  }
  CHECK(!calm.low());
  // A float that never closes, such as one with a broken wire
  Water broken;
  look(broken, false, now, 31 * 60);
  CHECK(broken.low());
}

static void beeps(uint32_t now) {
  Beeper b;
  CHECK(b.beeps(false, false, now) == 0);
  CHECK(b.beeps(false, true, now) == 2);
  CHECK(b.beeps(false, true, now + 59000) == 0);
  CHECK(b.beeps(false, true, now + 60000) == 2);
  CHECK(b.beeps(true, true, now + 61000) == 3);  // something worse is told at once
  int count = 0;
  const uint32_t start = now + 61000;
  for (uint32_t t = 2000; t <= 24 * 60 * kMinute; t += 2000) count += b.beeps(true, true, start + t) == 3;
  CHECK(count > 150 && count < 175);  // 15 in the first quarter of an hour, then 6 an hour
  CHECK(b.beeps(false, false, start) == 0);
}

int main() {
  // Once from zero, and once so that millis() starts again on the way
  const uint32_t starts[] = {0, UINT32_MAX - 20 * kMinute};
  for (const uint32_t start : starts) {
    temperatures(start);
    lostProbe(start);
    waterLevel(start);
    beeps(start);
  }
  CHECK(tenths(401) == 251 && tenths(-8) == -5 && tenths(0) == 0);
  std::printf(failures ? "%d checks failed\n" : "Logic: all checks passed\n", failures);
  return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
