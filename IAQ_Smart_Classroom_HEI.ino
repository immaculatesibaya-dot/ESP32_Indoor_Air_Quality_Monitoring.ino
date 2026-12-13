
#include <WiFi.h>
#include <HTTPClient.h>
#include <DHT.h>

// DHT22 Configuration
#define DHTPIN 27
#define DHTTYPE DHT22

// MQ-135 Configuration
#define MQ135_PIN 34

DHT dht(DHTPIN, DHTTYPE);

// Wi-Fi credentials
const char* ssid = "Zola";
const char* password = "xxcr0499";

// ThingSpeak Write API Key
String apiKey = "67BL1RL3VWFTZWA2";

// ThingSpeak server
const char* server = "http://api.thingspeak.com/update";

void setup() {

  Serial.begin(115200);

  Serial.println("ESP32 MQ-135 & DHT22 Monitoring");

  dht.begin();

  pinMode(MQ135_PIN, INPUT);

  // Connect to Wi-Fi
  WiFi.begin(ssid, password);

  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi Connected!");

  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
}

void loop() {

  // Wait between measurements
  delay(20000);

  // Read DHT22 sensor
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();

  // Read MQ-135 sensor
  int mq135Value = analogRead(MQ135_PIN);

  // Check sensor readings
  if (isnan(humidity) || isnan(temperature)) {

    Serial.println("Failed to read from DHT22 sensor!");

    return;
  }

  // Display readings on Serial Monitor
  Serial.println("-----------------------------");
  Serial.println("INDOOR AIR QUALITY MONITORING");

  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" °C");

  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.println(" %");

  Serial.print("MQ-135 Gas Reading: ");
  Serial.println(mq135Value);

  // Check WiFi connection
  if (WiFi.status() == WL_CONNECTED) {

    HTTPClient http;

    // Construct ThingSpeak URL
    String url = String(server) +
                 "?api_key=" + apiKey +
                 "&field1=" + String(mq135Value) +
                 "&field2=" + String(temperature) +
                 "&field3=" + String(humidity);

    http.begin(url);

    // Send data to ThingSpeak
    int httpResponseCode = http.GET();

    if (httpResponseCode > 0) {

      String response = http.getString();

      Serial.print("ThingSpeak Response: ");
      Serial.println(response);

      if (response.toInt() > 0) {
        Serial.println("Data successfully uploaded to ThingSpeak!");
      } else {
        Serial.println("ThingSpeak did not accept the data.");
      }

    } else {

      Serial.print("Error sending data: ");
      Serial.println(httpResponseCode);

    }

    http.end();

  } else {

    Serial.println("WiFi Disconnected!");

  }

  Serial.println("-----------------------------");
}
