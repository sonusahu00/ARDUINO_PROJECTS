// Sensor Libraries & Serial Monitor — UNO Version
// Uses: HC-SR04 (Trig D9, Echo D10) and DHT11 (DATA D2)

// --- DHT Library ---
#include <DHT.h>

#define DHTPIN 2
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

// --- HC-SR04 Pins ---
const int TRIG_PIN = 9;
const int ECHO_PIN = 10;

// --- Timing ---
unsigned long lastPrint = 0;
const unsigned long intervalMs = 1000; // 1 second

void setup() {
  Serial.begin(9600);
  dht.begin();

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  Serial.println("Starting: DHT11 + HC-SR04 (UNO)...");
}

// Function to read ultrasonic distance
float readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 30000UL); // 30ms timeout

  if (duration == 0) return -1; // No echo received

  float distance = (duration * 0.0343) / 2.0; // Convert to cm
  return distance;
}

void loop() {
  if (millis() - lastPrint >= intervalMs) {
    lastPrint = millis();

    float h = dht.readHumidity();
    float t = dht.readTemperature(); // Celsius
    float dist = readDistanceCm();

    // Check if DHT failed
    if (isnan(h) || isnan(t)) {
      Serial.println("ERROR: DHT11 not detected!");
      return;
    }

    Serial.print("Temp: ");
    Serial.print(t, 1);
    Serial.print(" °C  Humidity: ");
    Serial.print(h, 1);
    Serial.print(" %  Distance: ");

    if (dist < 0) {
      Serial.println("No object detected");
    } else {
      Serial.print(dist, 1);
      Serial.println(" cm");
    }

    // Alerts
    if (dist > 0 && dist < 20.0) {
      Serial.println("ALERT: Object very close!");
    }

    if (t > 30.0) {
      Serial.println("NOTICE: Warm room (>30 °C).");
    }

    Serial.println("--------------------------------");
  }
}