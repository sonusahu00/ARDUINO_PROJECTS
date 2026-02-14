// ATL Major Project: Arduino Traffic Destiny Signal
// Mode: Timer + Density Input

int red = 2;
int yellow = 3;
int green = 4;
int button = 7; // density or pedestrian input

void setup() {
  pinMode(red, OUTPUT);
  pinMode(yellow, OUTPUT);
  pinMode(green, OUTPUT);
  pinMode(button, INPUT_PULLUP);
}

void loop() {
  int density = digitalRead(button); // LOW when pressed

  // Default times
  int redTime = 5000;
  int yellowTime = 2000;
  int greenTime = 5000;

  // Adjust timing if density detected
  if (density == LOW) {
    greenTime = 8000; // longer green if density high
    redTime = 2000;   // shorter red
  }

  // Red ON
  digitalWrite(red, HIGH);
  digitalWrite(yellow, LOW);
  digitalWrite(green, LOW);
  delay(redTime);

  // Yellow ON
  digitalWrite(red, LOW);
  digitalWrite(yellow, HIGH);
  digitalWrite(green, LOW);
  delay(yellowTime);

  // Green ON
  digitalWrite(red, LOW);
  digitalWrite(yellow, LOW);
  digitalWrite(green, HIGH);
  delay(greenTime);
}
