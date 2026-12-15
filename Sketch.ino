#include <DHT.h>

#define DHTPIN 2
#define DHTTYPE DHT22

#define LED_PIN 8
#define RELAY_PIN 7

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(9600);

  dht.begin();

  pinMode(LED_PIN, OUTPUT);
  pinMode(RELAY_PIN, OUTPUT);

  digitalWrite(LED_PIN, LOW);
  digitalWrite(RELAY_PIN, HIGH);
}

void loop() {
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();

  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("Sensor Error!");
    delay(2000);
    return;
  }

  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.print(" °C | Humidity: ");
  Serial.print(humidity);
  Serial.println(" %");

  if (temperature > 30.0) {
    digitalWrite(LED_PIN, HIGH);
    digitalWrite(RELAY_PIN, LOW);

    Serial.println("Fan: ON");
    Serial.println("LED: ON");
  }
  else {
    digitalWrite(LED_PIN, LOW);
    digitalWrite(RELAY_PIN, HIGH);

    Serial.println("Fan: OFF");
    Serial.println("LED: OFF");
  }

  delay(2000);
}
