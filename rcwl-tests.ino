// RCWL-0516 basic test
// OUT pin connected to digital pin 2
// Module powered with stable 5V

const int radarPin = 2;

void setup() {
  pinMode(radarPin, INPUT);
  Serial.begin(9600);
  Serial.println("RCWL-0516 test started");
}

void loop() {
  int state = digitalRead(radarPin);
  if (state == HIGH) {
    Serial.println("Motion detected");
  } else {
    Serial.println("No motion");
  }
  delay(500);
}
