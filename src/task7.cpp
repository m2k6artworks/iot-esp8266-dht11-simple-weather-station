// #include <Arduino.h>
// #include <ESP8266WiFi.h>
// #include <WiFiClientSecure.h>
// #include <ESP8266HTTPClient.h>
// #include <DHT.h>
// 
// #define DHTPIN 0
// #define DHTTYPE DHT11
// 
// DHT dht(DHTPIN, DHTTYPE);
// 
// // WIFI Configuration
// #ifndef STASSID
// #define STASSID "Your WIFI SSID"     // Change with your WIFI SSID
// #define STAPSK "Your WIFI Password"  // Change with your WIFI Password
// #endif
// 
// // Define Station ID
// #define DEVICE_ID "station-230401"   // Change with your Client ID / Device ID
// 
// const char* ssid = STASSID;
// const char* password = STAPSK;
// const char* server = "https://iot.learnina.org/dht.php";
// const char* stationid = DEVICE_ID;
// 
// // Fingerprint SHA-1 untuk host target (iot.learnina.org)
// const uint8_t fingerprint[] = {
//   0x89, 0x8F, 0xCB, 0x0C, 0x27, 0x08, 0xAC, 0xCF, 0x25, 0x06, 0x88, 
//   0xBA, 0xCE, 0xDE, 0x98, 0xB0, 0x4A, 0xD3, 0x39, 0x08
// };
// 
// void setup() {
//   Serial.begin(115200);
//   delay(10);
//   
//   dht.begin();
// 
//   // Connect to Wi-Fi
//   Serial.println();
//   Serial.print("Connecting to WiFi: ");
//   Serial.println(ssid);
//   
//   WiFi.begin(ssid, password);
//   while (WiFi.status() != WL_CONNECTED) {
//     delay(500);
//     Serial.print(".");
//   }
//   Serial.println("\nWiFi Connected!");
//   Serial.print("IP Address: ");
//   Serial.println(WiFi.localIP());
// }
// 
// void loop() {
//   // Read sensor
//   float temperature = dht.readTemperature();
//   float humidity = dht.readHumidity();
// 
//   // If failed to read from sensor, skip this loop and try again
//   if (isnan(temperature) || isnan(humidity)) {
//     Serial.println("Failed to read from DHT sensor! Retrying in 2 seconds...");
//     delay(2000);
//     return;
//   }
// 
//   // Check Wi-Fi connection before sending data
//   if (WiFi.status() == WL_CONNECTED) {
//     std::unique_ptr<BearSSL::WiFiClientSecure> client(new BearSSL::WiFiClientSecure);
// 
//     client->setFingerprint(fingerprint);
// 
//     HTTPClient https;
// 
//     String url = String(server) + "?stationid=" + stationid + 
//                  "&temperature=" + String(temperature, 1) + 
//                  "&humidity=" + String(humidity, 1);
// 
//     Serial.println("\n--- Sending HTTPS GET Request ---");
//     Serial.print("Requesting URL: ");
//     Serial.println(url);
// 
//     if (https.begin(*client, url)) {
//       int httpCode = https.GET(); // Mengirimkan HTTP GET Request
// 
//       if (httpCode > 0) {
//         Serial.print("HTTPS Response Code: ");
//         Serial.println(httpCode);
// 
//         // Menampilkan payload respons dari server di Serial Monitor
//         String payload = https.getString();
//         Serial.println("Response Payload from Server:");
//         Serial.println(payload);
//       } else {
//         Serial.print("Error on HTTPS request. Error code: ");
//         Serial.println(https.errorToString(httpCode).c_str());
//       }
//       https.end();
//     } else {
//       Serial.println("Unable to connect to secure server.");
//     }
//   } else {
//     Serial.println("WiFi Disconnected. Reconnecting...");
//   }
// 
//   // Loop every 5 seconds
//   delay(5000);
// }
