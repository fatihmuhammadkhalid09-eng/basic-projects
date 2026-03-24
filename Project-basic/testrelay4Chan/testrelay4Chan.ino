// Pin relay
#define RELAY_1  7   // Relay untuk Pompa
#define RELAY_2  8   // Relay untuk Valve 1
#define RELAY_3  9   // Relay untuk Valve 2

void setup() {
  // Set semua pin sebagai OUTPUT
  pinMode(RELAY_1, OUTPUT);
  pinMode(RELAY_2, OUTPUT);
  pinMode(RELAY_3, OUTPUT);

  // Matikan semua relay saat awal
  digitalWrite(RELAY_1, HIGH);  // Relay OFF (logika terbalik)
  digitalWrite(RELAY_2, HIGH);
  digitalWrite(RELAY_3, HIGH);

  Serial.begin(9600);
  Serial.println("Tes Relay 3 Channel Dimulai...");
}

void loop() {
  // Nyalakan Relay 1
  Serial.println("Relay 1 (Pompa) ON");
  digitalWrite(RELAY_1, LOW);  // Relay ON
  delay(2000);
  digitalWrite(RELAY_1, HIGH); // Relay OFF
  delay(1000);

  // Nyalakan Relay 2
  Serial.println("Relay 2 (Valve 1) ON");
  digitalWrite(RELAY_2, LOW);
  delay(2000);
  digitalWrite(RELAY_2, HIGH);
  delay(1000);

  // Nyalakan Relay 3
  Serial.println("Relay 3 (Valve 2) ON");
  digitalWrite(RELAY_3, LOW);
  delay(2000);
  digitalWrite(RELAY_3, HIGH);
  delay(1000);
}
