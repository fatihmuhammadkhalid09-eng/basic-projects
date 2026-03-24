const int ouptocoplerPin = A0;
unsigned long prevTime = 0;
int count = 0;
float speed = 0;

int analogInPin = A1;
int in4 = 3;
int in3 = 5;
int enB = 6;

int sensorValue = 0;
int outputValue = 0;

void setup() {
  Serial.begin(9600);

  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);
  pinMode(enB, OUTPUT);
  pinMode(ouptocoplerPin, INPUT);
}

void loop() {
  // Baca potensiometer
  sensorValue = analogRead(analogInPin);

  // Mapping ke PWM motor
  outputValue = map(sensorValue, 0, 1023, -255, 255);

  Serial.print("sensor = ");
  Serial.print(sensorValue);
  Serial.print("\t output = ");
  Serial.println(outputValue);

  // Kontrol arah motor
  if (outputValue > 0) {
    digitalWrite(in3, HIGH);
    digitalWrite(in4, LOW);
  } else {
    digitalWrite(in3, LOW);
    digitalWrite(in4, HIGH);
    outputValue = -outputValue;
  }

  analogWrite(enB, outputValue);

  // Baca optocoupler
  int pulseState = digitalRead(ouptocoplerPin);

  if (pulseState == HIGH) {
    unsigned long currentTime = micros();
    float pulseDuration = currentTime - prevTime;

    if (pulseDuration > 0) {
      speed = 1000000 / pulseDuration;
    }

    prevTime = currentTime;
    count++;
  }

  // Hitung RPM
  if (count >= 60) {
    Serial.print("Kecepatan: ");
    Serial.print(speed);
    Serial.println(" RPM");

    count = 0;
    speed = 0;
  }

  delay(1);
}