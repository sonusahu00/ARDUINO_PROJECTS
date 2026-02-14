// Arduino Light Show - Multi-LED Pattern Demo

int leds[] = {8,9,10};
int count = 3;

void setup() {
  for(int i=0;i<count;i++){
    pinMode(leds[i],OUTPUT);
  }
}
void loop () {
     for (int i = count-1; i >=0; i--) {
    digitalWrite(leds[i], HIGH);
    delay(250);
    digitalWrite(leds[i], LOW);
  }

  // Pattern 3: All flash twice
  for (int j = 0; j < 2; j++) {
    for (int i = 0; i < count; i++) {
      digitalWrite(leds[i], HIGH);
      delay(200);
    }
    delay(2000);
    for (int i = 0; i < count; i++) {
      digitalWrite(leds[i], LOW);
      delay(200);
    }
    delay(200);
  } 

}
