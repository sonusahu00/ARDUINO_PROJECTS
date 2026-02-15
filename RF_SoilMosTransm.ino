/* 433 MHz Soil Moisture Alert – Transmitter (Tx)
   Board: Arduino UNO/Nano
   Sensor: FC-28 analog (AO -> A0)
   RF TX: DATA -> D12, VCC -> 5V, GND -> GND
   Sends "DRY" or "WET" once per second using RadioHead ASK.
*/

#include <RH_ASK.h>   // RadioHead ASK library
#include <SPI.h>      // Required by RH_ASK (even if not used directly)

// ASK driver: speed=2000 bps, rxPin=11 (unused), txPin=12, pttPin=-1 (not used)
RH_ASK driver(2000, 11, 12, -1);

const int MOISTURE_PIN = A0;
const int DRY_THRESHOLD = 600;   // Adjust after calibration
const unsigned long TX_INTERVAL_MS = 1000;

unsigned long lastTx = 0;

void setup() {
  Serial.begin(9600);
  pinMode(MOISTURE_PIN, INPUT);

  if (!driver.init()) {
    Serial.println(F("RF driver init failed"));
  } else {
    Serial.println(F("RF driver init OK"));
  }
}

void loop() {
  unsigned long now = millis();

  if (now - lastTx >= TX_INTERVAL_MS) {
    lastTx = now;

    int value = analogRead(MOISTURE_PIN);

    // FC-28 gives HIGH value when DRY, LOW when WET
    bool isDry = (value >= DRY_THRESHOLD);
    const char* msg = isDry ? "DRY" : "WET";

    // Send message
    driver.send((uint8_t*)msg, strlen(msg));
    driver.waitPacketSent();

    // Debug on Serial Monitor
    Serial.print(F("Moisture = "));
    Serial.print(value);
    Serial.print(F("  State = "));
    Serial.println(msg);
  }
}