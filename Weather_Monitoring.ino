/*
  IoT Weather Monitoring System
  Hardware: ESP8266 NodeMCU + DHT22
  Cloud: ThingSpeak

  Wiring:
    DHT22 VCC  -> 3V3
    DHT22 DATA -> D4 (GPIO2)
    DHT22 GND  -> GND

  Before uploading:
    1. Install "DHT sensor library" by Adafruit.
    2. Install "Adafruit Unified Sensor".
    3. Enter your Wi-Fi name, password and ThingSpeak Write API Key below.
    4. Enable ThingSpeak Field 1 (Temperature) and Field 2 (Humidity).

  ThingSpeak free channels generally require at least 15 seconds between
  updates. This sketch sends one update every 20 seconds.
*/

#include <ESP8266WiFi.h>
#include <DHT.h>

const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const char* THINGSPEAK_WRITE_API_KEY = "YOUR_WRITE_API_KEY";

const char* THINGSPEAK_HOST = "api.thingspeak.com";

#define DHT_PIN D4
#define DHT_TYPE DHT22

const unsigned long UPDATE_INTERVAL = 20000UL;

DHT dht(DHT_PIN, DHT_TYPE);
WiFiClient client;

unsigned long lastUpdate = 0;

void connectToWiFi() {
  if (WiFi.status() == WL_CONNECTED) return;

  Serial.print("Connecting to Wi-Fi");
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.print("Wi-Fi connected. IP address: ");
  Serial.println(WiFi.localIP());
}

void sendToThingSpeak(float temperature, float humidity) {
  if (!client.connect(THINGSPEAK_HOST, 80)) {
    Serial.println("ThingSpeak connection failed.");
    client.stop();
    return;
  }

  String url = "/update?api_key=";
  url += THINGSPEAK_WRITE_API_KEY;
  url += "&field1=";
  url += String(temperature, 2);
  url += "&field2=";
  url += String(humidity, 2);

  client.print(String("GET ") + url + " HTTP/1.1\r\n");
  client.print("Host: ");
  client.print(THINGSPEAK_HOST);
  client.print("\r\n");
  client.print("Connection: close\r\n\r\n");

  client.setTimeout(5000);

  String statusLine = client.readStringUntil('\n');
  statusLine.trim();
  Serial.print("HTTP response: ");
  Serial.println(statusLine);

  while (client.connected() || client.available()) {
    String line = client.readStringUntil('\n');
    if (line == "\r" || line.length() == 0) break;
  }

  String responseBody = client.readString();
  responseBody.trim();

  if (statusLine.indexOf("200") >= 0 && responseBody.length() > 0 &&
      responseBody != "0") {
    Serial.print("ThingSpeak update successful. Entry ID: ");
    Serial.println(responseBody);
  } else {
    Serial.print("ThingSpeak update not confirmed. Response body: ");
    Serial.println(responseBody);
    Serial.println("Check the Write API Key and channel field settings.");
  }

  client.stop();
}

void setup() {
  Serial.begin(115200);
  delay(100);
  dht.begin();
  connectToWiFi();
}

void loop() {
  connectToWiFi();

  if (millis() - lastUpdate >= UPDATE_INTERVAL || lastUpdate == 0) {
    lastUpdate = millis();

    float humidity = dht.readHumidity();
    float temperature = dht.readTemperature();

    if (isnan(humidity) || isnan(temperature)) {
      Serial.println("DHT22 read failed. Check sensor wiring.");
    } else {
      Serial.print("Temperature: ");
      Serial.print(temperature, 2);
      Serial.println(" °C");

      Serial.print("Humidity: ");
      Serial.print(humidity, 2);
      Serial.println(" %");

      sendToThingSpeak(temperature, humidity);
    }
  }

  delay(100);
}
