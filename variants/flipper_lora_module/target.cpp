#include "target.h"

#include <Arduino.h>
#include <helpers/ArduinoHelpers.h>

FlipperLoraModuleBoard board;

RADIO_CLASS radio = new Module(P_LORA_NSS, P_LORA_DIO_1, P_LORA_RESET, P_LORA_BUSY, SPI1);
WRAPPER_CLASS radio_driver(radio, board);

VolatileRTCClock fallback_clock;
// No I2C on this module (and GP4/GP5 are radio lines), so the clock is never
// probed for a hardware RTC; it stays on the volatile fallback.
AutoDiscoverRTCClock rtc_clock(fallback_clock);
SensorManager sensors;

bool radio_init() {
  // std_init() moves SPI1 onto the P_LORA_* pins before starting the bus
  return radio.std_init(&SPI1);
}

mesh::LocalIdentity radio_new_identity() {
  RadioNoiseListener rng(radio);
  return mesh::LocalIdentity(&rng);  // create new random identity
}
