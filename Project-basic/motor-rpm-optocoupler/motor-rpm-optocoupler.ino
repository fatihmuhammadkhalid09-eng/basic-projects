const int analogInPin = A0;
const int optocouplerPin = 2;

const int in1 = 3;
const int in2 = 4;
const int enA = 5;

int sensorValue = 0;
int outputValue = 0;

volatile int pulseCount = 0; // untuk hitung pulse
unsigned long previousMillis = 0;
const long interval = 1000; // 1 detik

void countPulse() {
  pulseCount++;
}

void setup() {
  Serial.begin(9600);

  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(enA, OUTPUT);
  pinMode(optocouplerPin, INPUT);

  attachInterrupt(digitalPinToInterrupt(optocouplerPin), countPulse, RISING);
}

void loop() {
  // baca potensiometer
  sensorValue = analogRead(analogInPin);

  // mapping ke PWM
  outputValue = map(sensorValue, 0, 1023, 0, 255);

  Serial.print("sensor = ");
  Serial.print(sensorValue);
  Serial.print("\t PWM = ");
  Serial.println(outputValue);

  // kontrol motor (forward saja biar stabil)
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);

  analogWrite(enA, outputValue);

  // hitung RPM tiap 1 detik
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= interval) {

    // asumsi 1 putaran = 1 pulse (ubah kalau beda)
    float rpm = pulseCount * 60.0;

    Serial.print("RPM = ");
    Serial.println(rpm);

    pulseCount = 0;
    previousMillis = currentMillis;
  }
}