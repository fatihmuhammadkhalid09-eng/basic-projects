#define TdsPin A2
#define VREF 5.0        // Tegangan ADC Arduino
#define ADC_RES 1023.0

float tdsValue;
float voltage;

// HASIL KALIBRASI (AKAN KITA SET)
float tdsFactor = 0.85;

void setup() {
  Serial.begin(9600);
}

void loop() {

  // ===== AVERAGING ADC =====
  int samples = 20;
  long adcSum = 0;
  for (int i = 0; i < samples; i++) {
    adcSum += analogRead(TdsPin);
    delay(5);
  }

  float adcValue = adcSum / (float)samples;
  voltage = adcValue * (VREF / ADC_RES);

  // ===== TDS LINEAR =====
  // 1.0 V ≈ 500 ppm (standar modul TDS analog)
  tdsValue = voltage * 500.0 * tdsFactor;

  Serial.print("ADC: "); Serial.print(adcValue, 0);
  Serial.print(" | Tegangan: "); Serial.print(voltage, 3);
  Serial.print(" V | TDS: "); Serial.print(tdsValue, 0);
  Serial.println(" ppm");

  delay(1000);
}
