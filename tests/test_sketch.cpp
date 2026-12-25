// Runs the sketch itself against a pretend motion module. Runs on a computer: tests/run.sh
#include <cstdio>

#include "motion_sensor.ino"

uint32_t fakeMs = 0;
bool fakePlainInput = false;
uint16_t fakeBatteryMv = 4000;
int32_t fakeHoldMin = -1;
static uint32_t signalMs = 0, signalAt = 0;  // the module's output is on for signalMs from signalAt
bool fakeSignal() { return millis() - signalAt < signalMs; }
static void move(uint32_t ms = 2000) { signalAt = millis(); signalMs = ms; }

static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)

static bool receiverThere = true, radioSetsItOff = false;
static int early = 0;
static uint32_t lastRoundAt = 0;
static sensorlink::Report last;
static void round() {
  last = sensorlink::Report();
  measure(last, 25);
  if (radioSetsItOff) move(2300);
  delay(400);  // the radio
  reported(receiverThere);
  lastRoundAt = millis();
}
// Sleeps as sensor_node.h does, and sends an early report no sooner than 5 s after the last one.
static void sleepMs(uint32_t ms) {
  const uint32_t start = millis();
  while (millis() - start < ms) {
    if (reportNow() && millis() - lastRoundAt >= 5000) {
      early++;
      round();
    }
    delay(SLEEP_STEP_MS);
  }
}
static bool says(bool motion, int count) {
  return last.values.count == 2 && last.values.get(sensorlink::kMotion, -1) == motion &&
         last.values.get(sensorlink::kCount, -1) == count && last.values.list[0].code == sensorlink::kMotion;
}

int main() {
  // Power-up: the module gives false signals while it settles
  setup();
  move(20000);
  round();
  CHECK(last.values.count == 1 && last.values.get(sensorlink::kCount, -1) == 0);
  sleepMs(50000);
  CHECK(early == 0);
  sleepMs(20000);
  CHECK(early == 1 && says(false, 0));
  sleepMs(3600000);
  CHECK(early == 1);

  // One short movement: told at once, and over after five minutes
  move();
  sleepMs(2000);
  CHECK(early == 2 && says(true, 1));
  sleepMs(4 * 60000);
  CHECK(early == 2);
  sleepMs(70000);
  CHECK(early == 3 && says(false, 1));

  // A 2 s signal is seen wherever it falls between two looks
  for (uint32_t offset = 0; offset < 1000; offset += 100) {
    early = 0;
    delay(offset);
    move();
    sleepMs(3000);
    CHECK(early == 1);
    sleepMs(6 * 60000);
    CHECK(early == 2);
  }
  int count = 11;
  CHECK(says(false, count));

  // Somebody who keeps moving is one event, however long it lasts
  early = 0;
  for (int i = 0; i < 30; i++) {
    move();
    sleepMs(4 * 60000);
  }
  CHECK(early == 1 && says(true, ++count));
  sleepMs(2 * 60000);
  CHECK(early == 2 && says(false, count));

  // A signal that the radio itself causes is not motion, also in the regular report
  radioSetsItOff = true;
  early = 0;
  round();
  sleepMs(3600000);
  CHECK(early == 0 && says(false, count));
  // and it does not keep real motion from ending
  move();
  sleepMs(10 * 60000);
  CHECK(early == 2 && says(false, ++count));
  radioSetsItOff = false;

  // Somebody who comes in during those seconds and stays a little is still seen
  early = 0;
  round();
  move(8000);
  sleepMs(10000);
  CHECK(early == 1 && says(true, ++count));
  sleepMs(6 * 60000);

  // Motion that came and went while the receiver was off: the count tells it afterwards
  receiverThere = false;
  move();
  sleepMs(10 * 60000);
  receiverThere = true;
  sleepMs(10000);
  CHECK(says(false, ++count));
  early = 0;
  sleepMs(600000);
  CHECK(early == 0);

  // The hold time can be changed, also while it runs
  fakeHoldMin = 240;
  move();
  sleepMs(60 * 60000);
  CHECK(early == 1 && says(true, ++count));
  fakeHoldMin = 1;
  sleepMs(2000);
  CHECK(early == 2 && says(false, count));

  // The board's clock goes back to 0 at 4194303999 ms. Motion does not end early because of it.
  fakeHoldMin = 5;
  early = 0;
  fakeMs = 4194300000u;
  lastRoundAt = millis() - 60000;
  look();
  move();
  sleepMs(3000);
  CHECK(early == 1 && says(true, ++count));
  fakeMs = 0;
  signalMs = 0;
  lastRoundAt = 0;
  sleepMs(3 * 60000);
  CHECK(early == 1);
  sleepMs(3 * 60000);
  CHECK(early == 2 && says(false, count));

  // An empty battery sends nothing
  early = 0;
  fakeBatteryMv = 3200;
  move();
  sleepMs(10000);
  CHECK(early == 0);
  fakeBatteryMv = 4000;
  sleepMs(2000);
  CHECK(early == 1 && says(true, ++count));

  std::printf(failures ? "%d checks failed\n" : "All motion sensor checks passed\n", failures);
  return failures != 0;
}
