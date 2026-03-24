const int buttonPin = 2;
const int in1 = 3;
const int in2 = 5;
const int enA = 6;

int count = 0;
int lastState = HIGH;

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);

  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(enA, OUTPUT);

  Serial.begin(9600);

  // motor jalan awal
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  analogWrite(enA, 100);
}

void loop() {
  int currentState = digitalRead(buttonPin);

  // deteksi perubahan dari HIGH ke LOW (tekan tombol)
  if (lastState == HIGH && currentState == LOW) {
    count++;
    Serial.print("Count = ");
    Serial.println(count);
    delay(10); // debounce sederhana
  }

  lastState = currentState;

  // jika sudah 250 hitungan → stop motor
  if (count >= 250) {
    digitalWrite(in1, LOW);
    digitalWrite(in2, LOW);
    analogWrite(enA, 0);
  }
}