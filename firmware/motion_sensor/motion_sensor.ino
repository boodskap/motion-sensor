// Motion sensor: Seeed XIAO nRF52840 + Wio-SX1262 + an AM312 infrared motion module. It tells the
// home receiver or a LoRaWAN gateway at once when somebody moves, and when it has been quiet for
// a while. Watching the module is in motion_watch.h. Sleeping, radio, LoRaWAN and settings are in
// sensor_node.h, which every sensor product shares.
#include "sensor_node.h"

#include "motion_watch.h"

MotionWatch watch(D7);

void look() { watch.look(setting(sensorlink::kHoldMin) * 60000UL); }

void prepareSensor() { watch.begin(); }

// sensor_node.h asks this every SLEEP_STEP_MS while the sensor sleeps.
bool reportNow() {
  look();
  return watch.news() && readBatteryMv() >= BATTERY_STOP_MV;
}

void measure(sensorlink::Report& report, float) {
  look();
  watch.sending();
  // For the first minute after power-up the module gives false signals, so motion is left out.
  if (watch.ready()) report.values.add(sensorlink::kMotion, watch.motion());
  report.values.add(sensorlink::kCount, watch.times());
}

void reported(bool delivered) { watch.sent(delivered); }

void setup() { beginNode(); }
void loop() { runNode(); }
