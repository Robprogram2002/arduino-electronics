const int LEDPIN = 2;
const int BUTTONPIN = 5;

void setup() {
  // put your setup code here, to run once:
  pinMode(LEDPIN, OUTPUT);
  digitalWrite(LEDPIN, LOW);
}

void loop() {
  // put your main code here, to run repeatedly:
  if (digitalRead(BUTTONPIN)) {
    digitalWrite(LEDPIN, !digitalRead(LEDPIN));
  }
  delay(200);
}
