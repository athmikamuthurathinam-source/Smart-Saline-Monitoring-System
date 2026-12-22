#include <WiFi.h>
#include "HX711.h"
#include <WebServer.h>

// =====================================
// 1. WIFI CONFIGURATION
// =====================================
const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

// =====================================
// 2. PIN CONFIGURATION
// =====================================
#define HX711_DT   4
#define HX711_SCK  5
#define BUZZER_PIN 19

// =====================================
// 3. SENSOR CONFIGURATION
// =====================================
HX711 scale;
WebServer server(80);

// Previous calibration values: verify on your actual setup.
float CALIBRATION_FACTOR = 19.1740;
long CALIBRATION_OFFSET = -72026;

// Set to the empty container's weight only if your calibration
// has NOT already been tared with the empty container in place.
float EMPTY_CONTAINER_WEIGHT_G = 0.0;

// =====================================
// 4. SALINE CONFIGURATION
// =====================================
const float MAX_SALINE_ML = 500.0;
const float LOW_LEVEL_ML = 50.0;

// Approximation for water-based saline: 1 g ~= 1 ml.
// Calibrate for your container and measurement setup.
const float GRAMS_PER_ML = 1.0;

// =====================================
// 5. VARIABLES
// =====================================
float grossWeight = 0.0;
float liquidWeight = 0.0;
float salineVolume = 0.0;
float salinePercentage = 0.0;

bool lowSalineAlert = false;
bool buzzerState = false;

unsigned long lastSensorUpdate = 0;
unsigned long lastBuzzerUpdate = 0;

// =====================================
// 6. SENSOR READING
// =====================================
void readSalineLevel() {
  if (!scale.is_ready()) {
    Serial.println("ERROR: HX711 not ready!");
    return;
  }

  grossWeight = scale.get_units(5);

  // Remove empty-container weight if it was not already tared.
  liquidWeight = grossWeight - EMPTY_CONTAINER_WEIGHT_G;
  if (liquidWeight < 0.0) {
    liquidWeight = 0.0;
  }

  salineVolume = liquidWeight / GRAMS_PER_ML;
  salineVolume = constrain(salineVolume, 0.0, MAX_SALINE_ML);

  salinePercentage = (salineVolume / MAX_SALINE_ML) * 100.0;
  lowSalineAlert = (salineVolume <= LOW_LEVEL_ML);

  Serial.println("==========================");
  Serial.printf("Gross Weight: %.2f g\n", grossWeight);
  Serial.printf("Liquid Weight: %.2f g\n", liquidWeight);
  Serial.printf("Saline Volume: %.2f ml\n", salineVolume);
  Serial.printf("Saline Percentage: %.1f %%\n", salinePercentage);
  Serial.printf("Alert: %s\n", lowSalineAlert ? "LOW SALINE!" : "NORMAL");
  Serial.println("==========================");
}

// =====================================
// 7. BUZZER ALERT
// =====================================
void buzzerControl() {
  if (lowSalineAlert) {
    if (millis() - lastBuzzerUpdate >= 500) {
      lastBuzzerUpdate = millis();
      buzzerState = !buzzerState;
      digitalWrite(BUZZER_PIN, buzzerState ? HIGH : LOW);
    }
  } else {
    buzzerState = false;
    digitalWrite(BUZZER_PIN, LOW);
  }
}

// =====================================
// 8. WEB DASHBOARD API
// =====================================
void handleWeight() {
  String json = "{";

  json += "\"weight_g\":" + String(liquidWeight, 2) + ",";
  json += "\"gross_weight_g\":" + String(grossWeight, 2) + ",";
  json += "\"volume_ml\":" + String(salineVolume, 2) + ",";
  json += "\"percentage\":" + String(salinePercentage, 2) + ",";
  json += "\"capacity_ml\":" + String(MAX_SALINE_ML, 0) + ",";
  json += "\"threshold_ml\":" + String(LOW_LEVEL_ML, 0) + ",";
  json += "\"alert\":";
  json += (lowSalineAlert ? "true" : "false");
  json += ",";
  json += "\"status\":\"";
  json += (lowSalineAlert ? "LOW" : "NORMAL");
  json += "\"}";

  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.send(200, "application/json", json);
}

// =====================================
// 9. ROOT ENDPOINT
// =====================================
void handleRoot() {
  String message = "SMART SALINE MONITORING SYSTEM\n";
  message += "ESP32 is online\n";
  message += "Use /weight to get live saline data";
  server.send(200, "text/plain", message);
}

// =====================================
// 10. WIFI CONNECTION
// =====================================
void connectWiFi() {
  Serial.println("Connecting to WiFi...");
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 30) {
    delay(500);
    Serial.print(".");
    attempts++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWiFi Connected!");
    Serial.print("ESP32 IP Address: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("\nWiFi connection failed! Check SSID and password.");
  }
}

// =====================================
// 11. SETUP
// =====================================
void setup() {
  Serial.begin(115200);

  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  Serial.println();
  Serial.println("SMART SALINE MONITORING SYSTEM");
  Serial.println("Initializing ESP32...");

  scale.begin(HX711_DT, HX711_SCK);
  scale.set_scale(CALIBRATION_FACTOR);
  scale.set_offset(CALIBRATION_OFFSET);
  Serial.println("HX711 initialized.");

  connectWiFi();

  server.on("/", HTTP_GET, handleRoot);
  server.on("/weight", HTTP_GET, handleWeight);
  server.begin();

  Serial.println("HTTP server started!");
  Serial.println("System ready!");
}

// =====================================
// 12. MAIN LOOP
// =====================================
void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    WiFi.reconnect();
  }

  server.handleClient();

  if (millis() - lastSensorUpdate >= 1000) {
    lastSensorUpdate = millis();
    readSalineLevel();
  }

  buzzerControl();
}
