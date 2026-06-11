// #include <Arduino.h>
// #include "DHT.h"
// 
// #define DHTPIN 0
// #define DHTTYPE DHT11
// 
// DHT dht(DHTPIN, DHTTYPE);
// float humidityData;
// float temperatureData;
// 
// void setup()
// {
//   Serial.begin(115200);
//   delay(10);
//   dht.begin();
// }
// 
// void loop()
// { 
//   // Read humidty & temperature from board sensor
//   humidityData = dht.readHumidity();
//   temperatureData = dht.readTemperature(); 
//   
//   // Print data to serial monitor
//   Serial.print("Humidity=");
//   Serial.print(humidityData);
//   Serial.print("    Temperature=");
//   Serial.println(temperatureData);
//   
//   // Loop every 5 seconds
//   delay(5000); 
// }