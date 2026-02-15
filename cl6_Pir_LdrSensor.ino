/*
 Security System Project – PIR + LDR + LED + Buzzer
 Turns ON light and alarm only when dark AND motion detected.
*/

const int PIR_PIN = 2;      // PIR output (digital)
const int LDR_PIN = 4;     // LDR analog output
//const int BUZZER_PIN = 6;   // Buzzer
const int LED_PIN = 7;      // LED lamp

int LDR_THRESHOLD = 1;    // Adjust after observing Serial values
bool LDR_DARK_IS_LOW = true; // true if LDR value decreases in dark

void setup() {
  pinMode(PIR_PIN, INPUT);
  //pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  
  Serial.begin(9600);
  Serial.println("Security System Active...");
}

void loop() {
  int pir = digitalRead(PIR_PIN);
  int ldr = digitalRead(LDR_PIN);
  //Serial.println(ldr);

  // Decide darkness based on sensor behaviour
  bool isDark = LDR_DARK_IS_LOW ? (ldr == LDR_THRESHOLD) : (ldr > LDR_THRESHOLD);

  // Debug values
  Serial.print("PIR: "); Serial.print(pir);
  Serial.print("  LDR: "); Serial.print(ldr);
  if(ldr==1){
    Serial.println("  << DARK >>");
  }
  else{
    Serial.println("  << LIGHT >>");
  }
  //Serial.print("  Dark: "); Serial.println(isDark);

  // Condition: Motion + Darkness
  if (pir == HIGH && isDark) {
    digitalWrite(LED_PIN, HIGH);
    //digitalWrite(BUZZER_PIN, HIGH);
    delay(2000);   // Keep alarm ON for 2 seconds
  } 
  else {
    digitalWrite(LED_PIN, LOW);
    //digitalWrite(BUZZER_PIN, LOW);
  }

  delay(500); // Sampling delay
}