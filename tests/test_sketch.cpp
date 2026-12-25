// Runs the sketch itself against a pretend probe, float switch and buzzer. Runs on a computer: tests/run.sh
#include <cstdio>
#include <cstdlib>

#include "fish_tank_monitor.ino"

uint32_t fakeMs = 0;
bool fakeWaterThere = true;
int fakeBeeps = 0;
uint16_t fakeBatteryMv = 4000;
std::vector<FakeProbe> fakeProbes;
void digitalWrite(uint8_t pin, uint8_t level) { fakeBeeps += pin == PIN_BUZZER && level == BUZZER_ON; }

static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)

static void set(float celsius) { fakeProbes[0].raw = static_cast<int16_t>(celsius * 16); }

static int earlyReports = 0;
static bool receiverThere = true;
static sensorlink::Report round() {
  sensorlink::Report r;
  measure(r, 25);
  reported(receiverThere);
  return r;
}
// Sleeps as sensor_node.h does. The report of an early wake is sent at once.
static void sleepMinutes(uint32_t minutes) {
  const uint32_t start = millis();
  while (millis() - start < minutes * 60000) {
    if (reportNow()) {
      earlyReports++;
      round();
    }
    delay(2000);
  }
}

int main() {
  FakeProbe probe;
  memset(probe.address, 1, sizeof(probe.address));
  probe.raw = 0;
  fakeProbes.push_back(probe);
  set(26);
  setup();
  CHECK(fakeBeeps == 1);
  sensorlink::Report r = round();
  CHECK(r.values.count == 4 && r.values.list[0].code == sensorlink::kTemperature && r.values.list[0].value == 260);
  CHECK(r.values.get(sensorlink::kAlarm, 9) == 0 && r.values.get(sensorlink::kWaterLow, 9) == 0 && r.values.get(sensorlink::kSensorFault, 9) == 0);
  sleepMinutes(120);
  CHECK(fakeBeeps == 1 && earlyReports == 0);

  // A power cut on a cold night: the receiver is off too, so the monitor beeps by itself
  receiverThere = false;
  set(20);
  sleepMinutes(25);
  CHECK(fakeBeeps == 1);
  sleepMinutes(10);
  CHECK(fakeBeeps >= 1 + 3 * 3);
  // The power comes back, and the receiver hears of it
  receiverThere = true;
  sleepMinutes(1);
  CHECK(round().values.get(sensorlink::kAlarm, 9) == 1);
  set(26);
  sleepMinutes(5);
  CHECK(round().values.get(sensorlink::kAlarm, 9) == 0);

  // The water falls. Told at once, and once more when it is filled up
  earlyReports = 0;
  fakeWaterThere = false;
  sleepMinutes(29);
  CHECK(earlyReports == 0);
  sleepMinutes(2);
  CHECK(earlyReports == 1 && round().values.get(sensorlink::kWaterLow, 9) == 1);
  // A second trouble is told at once too
  set(33);
  sleepMinutes(35);
  CHECK(earlyReports == 2);
  r = round();
  CHECK(r.values.get(sensorlink::kWaterLow, 9) == 1 && r.values.get(sensorlink::kAlarm, 9) == 1);
  fakeWaterThere = true;
  set(26);
  sleepMinutes(5);
  r = round();
  CHECK(r.values.get(sensorlink::kWaterLow, 9) == 0 && r.values.get(sensorlink::kAlarm, 9) == 0);

  // The probe fails
  fakeProbes[0].damaged = true;
  sleepMinutes(15);
  r = round();
  CHECK(!r.values.find(sensorlink::kTemperature) && r.values.get(sensorlink::kSensorFault, 9) == 1);
  fakeProbes[0].damaged = false;
  sleepMinutes(3);
  r = round();
  CHECK(r.values.get(sensorlink::kTemperature, 0) == 260 && r.values.get(sensorlink::kSensorFault, 9) == 0);

  // An empty battery is left alone: no beeps and no early reports
  fakeBatteryMv = 3200;
  set(10);
  fakeWaterThere = false;
  sleepMinutes(2);
  fakeBeeps = earlyReports = 0;
  sleepMinutes(60);
  CHECK(fakeBeeps == 0 && earlyReports == 0);

  std::printf(failures ? "%d checks failed\n" : "Sketch: all checks passed\n", failures);
  return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
