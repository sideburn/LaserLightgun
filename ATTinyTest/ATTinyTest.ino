// ATtiny85 Blink Example
// LED connected to Pin 0 (Physical pin 5)

void setup() {
  pinMode(0, OUTPUT);  // Pin 0 = Physical pin 5
}

void loop() {
  digitalWrite(0, HIGH);
  delay(1000);
  digitalWrite(0, LOW);
  delay(1000);
}