#define pHSensorPin A0  // pin analog sensor pH

// Fungsi untuk membaca pH
float readPH(int analogPin, int jumlahSampel) {
  float voltageSum = 0;

  for (int i = 0; i < jumlahSampel; i++) {
    int adcValue = analogRead(analogPin);
    float voltage = adcValue * (5.0 / 1023.0); // konversi ADC ke volt
    voltageSum += voltage;
    delay(10); // sedikit delay antar pembacaan
  }

  float avgVoltage = voltageSum / jumlahSampel;

  // Persamaan hasil regresi dari kalibrasi 3 titik
  // (menggunakan titik ADC: 806 - 698 - 604 → V: 3.93, 3.41, 2.95)
  // pH = -4.719 * V + 22.677
  float phValue = -4.719 * avgVoltage + 22.677;

  return phValue;
}

void setup() {
  Serial.begin(9600);
  delay(1000);
  Serial.println("Pembacaan Sensor pH Dimulai...");
}

void loop() {
  float ph = readPH(pHSensorPin, 30);
  Serial.print("pH: ");
  Serial.println(ph, 2);
  delay(2000);
}
