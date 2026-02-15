/* 433 MHz Soil Moisture Alert – Receiver (Rx)
   Board: Arduino UNO/Nano
   RF RX: DATA -> D11, VCC -> 5V, GND -> GND
   Buzzer: + -> D3, - -> GND (small active buzzer)
   Receives "DRY" / "WET" and drives buzzer accordingly.
*/

#include <RH_ASK.h>   // RadioHead ASK library
#include <SPI.h>      // Required by RH_ASK (even if not used directly)

// ASK driver: speed=2000 bps, rxPin=11, txPin=12 (unused), pttPin=-1 (not used)
RH_ASK driver(2000, 11, 12, -1);

const int BUZZ_PIN = 3;

void setBuzzer(bool on) {
  digitalWrite(BUZZ_PIN, on ? HIGH : LOW);
}

void setup() {
  Serial.begin(9600);
  pinMode(BUZZ_PIN, OUTPUT);
  setBuzzer(false);

  if (!driver.init()) {
    Serial.println(F("RF driver init failed"));
  } else {
    Serial.println(F("RF driver init OK - Listening..."));
  }
}

void loop() {
  // Buffer for incoming message
  uint8_t buf[9];
  uint8_t buflen = sizeof(buf) - 1;   // keep space for NULL

  if (driver.recv(buf, &buflen)) {    // check if message received
    buf[buflen] = '\0';               // convert to string

    String msg = String((char*)buf);
    msg.trim();

    Serial.print(F("Msg: "));
    Serial.println(msg);

    if (msg == "DRY") {
      setBuzzer(false);   // Soil is dry → buzzer ON
    }
    else if (msg == "WET") {
      setBuzzer(true);  // Soil is wet → buzzer OFF
    }
  }
}
