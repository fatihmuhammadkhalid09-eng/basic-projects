#define TdsPin A2
float tdsValue;
float voltage;
float calibrationFactor = 0.812;  // Akan disesuaikan nanti

void setup() {
  Serial.begin(9600);
}

void loop() {
  int adcValue = analogRead(TdsPin);
  voltage = adcValue * (5.0 / 1023.0);
  
  float ec = (133.42 * voltage * voltage * voltage
             - 255.86 * voltage * voltage
             + 857.39 * voltage) * calibrationFactor;
             
  tdsValue = ec / 2;  // Konversi EC ke TDS (dengan asumsi faktor 0.5)

  Serial.print("ADC: "); Serial.print(adcValue);
  Serial.print(" | Tegangan: "); Serial.print(voltage, 3);
  Serial.print(" V | TDS: "); Serial.print(tdsValue, 0);
  Serial.println(" ppm");

  delay(1000);
}
