#include <Arduino.h>
#include <ArduinoJson.h>
#include <HTTPClient.h>
#include <WiFi.h>
#include "DHTesp.h"

const int DHT_PIN = 13;
DHTesp dhtSensor;

// WiFi Credentials
#define WIFI_SSID "Wokwi-GUEST"
#define WIFI_PASSWORD ""

// Endpoint URL
#define ENDPOINT_URL "https://iot-edge-202510-1asi0572-2939.free.beeceptor.com/api/v1/data-records/"

// HTTP Client
HTTPClient httpClient;

// HTTP Header Parameter and Value
#define CONTENT_TYPE_HEADER "Content-Type"
#define APPLICATION_JSON "application/json"

// Device Identification
#define DEVICE_ID "DHT22"

void setup() {
  // Serial Setup
  Serial.begin(115200);
  Serial.println("IoT Connectivity Sample");
 
  dhtSensor.setup(DHT_PIN, DHTesp::DHT22);

  // WiFi Setup
  WiFi.mode(WIFI_STA);
  int numNetworks = WiFi.scanNetworks();
  Serial.print("Redes encontradas: ");
  Serial.println(numNetworks);

  for (int i = 0; i < numNetworks; i++) {
    Serial.print("Red: ");
    Serial.print(WiFi.SSID(i)); // Nombre de la red
    Serial.print(" (Señal: ");
    Serial.print(WiFi.RSSI(i)); // Intensidad de señal (en dBm)
    Serial.println(" dBm)");
  }
 
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.println("Connecting");
  while(WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(500);
  }
  Serial.println();
  Serial.println("Connected: ");
  Serial.println(WiFi.localIP());
  // Show MAC Address
  Serial.print("MAC Address is ");
  Serial.println(WiFi.macAddress());
  
}

void loop() {
  // HTTP Client
  HTTPClient httpClient;
  

  // put your main code here, to run repeatedly:
  // POST Request
  // Start HTTP Request
  httpClient.begin(ENDPOINT_URL);
  TempAndHumidity  data = dhtSensor.getTempAndHumidity();

  // Build a Data Record
  JsonDocument dataRecord;
  dataRecord["deviceId"] = DEVICE_ID;
  dataRecord["temp"] = data.temperature;
  dataRecord["Humedad"] = data.humidity;


  //print
   Serial.println("Temp: " + String(data.temperature, 2) + "°C");
  Serial.println("Humedad: " + String(data.humidity, 1) + "%");
  Serial.println("---");

  // Serialize Data Record
  String dataRecordResource;
  serializeJson(dataRecord, dataRecordResource);

  // Perform POST with Data Record
  httpClient.addHeader(CONTENT_TYPE_HEADER, APPLICATION_JSON);
  httpClient.POST(dataRecordResource);

  // Check Response
  JsonDocument response;
  String responseResource;
  responseResource = httpClient.getString();
  deserializeJson(response, responseResource);
  serializeJsonPretty(response, Serial);

  // Manipulate Response Data
  Serial.println();
  Serial.print("temp: ");
  Serial.println(response["temp"].as<long>());

  // End Request
  httpClient.end();
  
  delay(10); // this speeds up the simulation
}
