// Fish tank monitor: Seeed XIAO nRF52840 + Wio-SX1262 + a DS18B20 probe in a glass tube, a float
// switch and a buzzer. It decides and beeps by itself, because in a power cut the heater, the air
// pump, the receiver and the Wi-Fi are all off. Sleeping, radio, LoRaWAN and settings are in
// sensor_node.h, which every sensor product shares.
#include <OneWire.h>

#include "sensor_node.h"
#include "tank_logic.h"

constexpr uint8_t PIN_PROBE = D0;   // with 4.7 k to 3V3
constexpr uint8_t PIN_BUZZER = D6;  // signal pin of the buzzer board
constexpr uint8_t PIN_FLOAT = D7;   // float switch to GND: closed while the water carries the float

constexpr uint32_t CONVERSION_MS = 400;  // the DS18B20 needs 375 ms for steps of 0.125 °C

OneWire bus(PIN_PROBE);
tank::Temperature temperature;
tank::Water water;
tank::Beeper beeper;
bool converting = false;
uint32_t convertingSince = 0;
uint32_t sampledAt = 0;
bool sampledOnce = false;
bool batteryEmpty = false;

// What is wrong, one bit each, so that a second trouble is told at once too.
enum Trouble : uint8_t { kTemperatureTrouble = 1, kProbeTrouble = 2, kWaterTrouble = 4 };
uint8_t measuredTrouble = 0;  // what the report that is on its way says
uint8_t toldTrouble = 0;      // what the last report that arrived said

tank::Limits limitsNow() {
  tank::Limits l;
  l.high = setting(sensorlink::kHighC) * 10;
  l.low = setting(sensorlink::kLowC) * 10;
  l.delayMs = setting(sensorlink::kAlarmDelayMin) * tank::kMinute;
  return l;
}

// ---------- Probe ----------

void startConversion() {
  // There is only one probe, so it needs no address. 11 bits: write the scratchpad (two spare
  // bytes and the resolution)
  if (bus.reset()) {
    bus.skip();
    bus.write(0x4E);
    bus.write(0);
    bus.write(0);
    bus.write(0x5F);
    bus.reset();
    bus.skip();
    bus.write(0x44);
  }
  converting = true;
  convertingSince = millis();
}

// Returns false if the probe did not answer properly.
bool readProbe(int16_t& tenths) {
  uint8_t data[9];
  if (!bus.reset()) return false;
  bus.skip();
  bus.write(0xBE);
  for (uint8_t& b : data) b = bus.read();
  if (OneWire::crc8(data, 8) != data[8] || data[4] == 0) return false;
  const int16_t raw = static_cast<int16_t>(data[1] << 8 | data[0]);
  if (raw == 0x0550) return false;  // 85 °C: it lost power and has not measured
  tenths = tank::tenths(raw);
  return true;
}

void collect() {
  converting = false;
  const uint32_t now = millis();
  // The offset can be set to anything, so keep the sum within what a number of this size holds.
  int16_t t;
  if (readProbe(t)) temperature.read(constrain(t + setting(sensorlink::kOffset), -550, 1250), now, limitsNow());
  else temperature.missed(now);
  sampledAt = now;
  sampledOnce = true;
}

// ---------- Float switch and buzzer ----------

void lookAtWater() {
  // The pull-up is on for a moment only: through a closed contact it would drain the battery.
  pinMode(PIN_FLOAT, INPUT_PULLUP);
  delayMicroseconds(100);
  const bool there = digitalRead(PIN_FLOAT) == LOW;
  pinMode(PIN_FLOAT, INPUT_PULLDOWN);  // no current either way, and never floating
  water.read(there, millis(), limitsNow().delayMs);
}

void beep(int times, uint32_t ms) {
  for (int i = 0; i < times; i++) {
    if (i > 0) delay(120);
    digitalWrite(PIN_BUZZER, BUZZER_ON);
    delay(ms);
    digitalWrite(PIN_BUZZER, !BUZZER_ON);
  }
}

uint8_t troubleNow() {
  return (temperature.alarm() ? kTemperatureTrouble : 0) | (temperature.fault() ? kProbeTrouble : 0) | (water.low() ? kWaterTrouble : 0);
}

// ---------- What sensor_node.h asks for ----------

void prepareSensor() {
  digitalWrite(PIN_BUZZER, !BUZZER_ON);
  pinMode(PIN_BUZZER, OUTPUT);
  beep(1, 60);  // the buzzer works
}

// Asked every two seconds while the sensor sleeps.
bool reportNow() {
  const uint32_t now = millis();
  if (converting) {
    if (now - convertingSince >= CONVERSION_MS) collect();
  } else if (!sampledOnce || now - sampledAt >= SAMPLE_EVERY_MS) {
    batteryEmpty = readBatteryMv() < BATTERY_STOP_MV;
    if (batteryEmpty) sampledAt = now;  // look again later
    else startConversion();
  }
  if (batteryEmpty) return false;
  lookAtWater();
  const int beeps = beeper.beeps(temperature.alarm() || temperature.fault(), water.low(), now);
  if (beeps && setting(sensorlink::kBuzzer)) beep(beeps, 150);
  return troubleNow() != toldTrouble;
}

void measure(sensorlink::Report& report, float) {
  // Normally reportNow() has a recent reading. This is for the first round.
  if (converting || !sampledOnce || millis() - sampledAt > 2 * SAMPLE_EVERY_MS) {
    startConversion();
    delay(CONVERSION_MS);
    collect();
  }
  lookAtWater();

  if (temperature.hasReading(millis())) report.values.add(sensorlink::kTemperature, temperature.value());
  measuredTrouble = troubleNow();
  report.values.add(sensorlink::kAlarm, (measuredTrouble & kTemperatureTrouble) != 0);
  report.values.add(sensorlink::kWaterLow, (measuredTrouble & kWaterTrouble) != 0);
  report.values.add(sensorlink::kSensorFault, (measuredTrouble & kProbeTrouble) != 0);
}

void reported(bool delivered) {
  if (delivered) toldTrouble = measuredTrouble;
}

void setup() { beginNode(); }
void loop() { runNode(); }
