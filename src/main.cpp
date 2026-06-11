#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <WiFiClientSecure.h>
#include <ESP8266HTTPClient.h>
#include <DHT.h>

#define DHTPIN 0
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

// WIFI Configuration
#ifndef STASSID
#define STASSID "m2k6artworks.github.io"     // Change with your WIFI SSID
#define STAPSK "umrjogja"  // Change with your WIFI Password
#endif

// Define Station ID
#define DEVICE_ID "station-230401070209"   // Change with your Client ID / Device ID

const char* ssid = STASSID;
const char* password = STAPSK;
const char* server = "https://iot.learnina.org/dht.php";
const char* stationid = DEVICE_ID;

// Fingerprint SHA-1 untuk host target (iot.learnina.org)
const uint8_t fingerprint[] = {0xF6, 0x4E, 0x19, 0x85, 0xE1, 0xFE, 0x27, 0x65, 0x42, 0xD8, 0x16, 0x11, 0x25, 0x47, 0xFF, 0xDD, 0x10, 0xF0, 0xFC, 0x46};

void setup() {
  Serial.begin(115200);
  delay(10);
  
  dht.begin();

  // Connect to Wi-Fi
  Serial.println();
  Serial.print("Connecting to WiFi: ");
  Serial.println(ssid);
  
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  // Read sensor
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  // If failed to read from sensor, skip this loop and try again
  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("Failed to read from DHT sensor! Retrying in 2 seconds...");
    delay(2000);
    return;
  }

  // Check Wi-Fi connection before sending data
  if (WiFi.status() == WL_CONNECTED) {
    std::unique_ptr<BearSSL::WiFiClientSecure> client(new BearSSL::WiFiClientSecure);

    client->setFingerprint(fingerprint);

    HTTPClient https;

    String url = String(server) + "?stationid=" + stationid + 
                 "&temperature=" + String(temperature, 1) + 
                 "&humidity=" + String(humidity, 1);

    Serial.println("\n--- Sending HTTPS GET Request ---");
    Serial.print("Requesting URL: ");
    Serial.println(url);

    if (https.begin(*client, url)) {
      int httpCode = https.GET(); // Mengirimkan HTTP GET Request

      if (httpCode > 0) {
        Serial.print("HTTPS Response Code: ");
        Serial.println(httpCode);

        // Menampilkan payload respons dari server di Serial Monitor
        String payload = https.getString();
        Serial.println("Response Payload from Server:");
        Serial.println(payload);
      } else {
        Serial.print("Error on HTTPS request. Error code: ");
        Serial.println(https.errorToString(httpCode).c_str());
      }
      https.end();
    } else {
      Serial.println("Unable to connect to secure server.");
    }
  } else {
    Serial.println("WiFi Disconnected. Reconnecting...");
  }

  // Loop every 5 seconds
  delay(5000);
}
