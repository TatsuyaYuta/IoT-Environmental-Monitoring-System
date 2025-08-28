#include <DHT.h>
#define DHTPIN 2
#define DHTTYPE DHT22
#define LED 4
DHT dht(DHTPIN, DHTTYPE);

#define MQ2_PIN A0
#define BUZZER_PIN 8
#define RELAY_PIN 7

void setup() {
  Serial.begin(115200);
  dht.begin();

  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);

  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, HIGH);

  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, HIGH);
}

void loop() {
  float temp = dht.readTemperature();
  float humi = dht.readHumidity();
  int gas = analogRead(MQ2_PIN);

  // ส่งข้อมูล JSON ไปยัง ESP8266
  Serial.print("{\"temp\":");
  Serial.print(temp);
  Serial.print(",\"humi\":");
  Serial.print(humi);
  Serial.print(",\"gas\":");
  Serial.print(gas);
  Serial.println("}");

  if (temp >= 33 || gas >= 300) {
    digitalWrite(LED, HIGH);
    digitalWrite(BUZZER_PIN, LOW);
    delay(200);
    digitalWrite(BUZZER_PIN, HIGH); 
    digitalWrite(LED, LOW);
    delay(200);
  } else {
    digitalWrite(BUZZER_PIN, HIGH);
    digitalWrite(LED, LOW);
  }

  if (gas >= 300 || temp >= 33) {
    digitalWrite(RELAY_PIN, LOW); 
  } else {
    digitalWrite(RELAY_PIN, HIGH);
  }

  delay(2000);
}
