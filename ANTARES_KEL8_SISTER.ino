#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>

//// WIFI ///////
const char* ssid = "etanol";
const char* password = "12345678";

//// ANTARES ///////
String accessKey   = "7e912c5225d8b90f:805256ece02fb6c3";
String projectName = "TDS_V1";
String deviceName  = "sensor_tds";

//// TDS SENSOR ///////
int tdsPin = 34;          // GPIO 34 ADC
float vref = 3.3;         // karena pakai 3.3V
int adcRange = 4095;      // 12-bit ADC ESP32

void setup() {
    Serial.begin(115200);

    // WIFI
    WiFi.begin(ssid, password);
    Serial.print("Connecting to WiFi");
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    Serial.println("\nWiFi connected!");
}

void loop() {

    int analogValue = analogRead(tdsPin);
    float voltage = (analogValue * (vref / adcRange));

    // KONVERSI KE TDS (ppm)
    float tdsValue = (voltage * 1000.0);   // rumus basic, bisa dikalibrasi

    Serial.print("Analog = ");
    Serial.print(analogValue);
    Serial.print("  | Volt = ");
    Serial.print(voltage);
    Serial.print("  | TDS = ");
    Serial.print(tdsValue);
    Serial.println(" ppm");

    if (WiFi.status() == WL_CONNECTED) {
        HTTPClient http;

        String url =
            "https://platform.antares.id:8443/~/antares-cse/antares-id/"
            + projectName + "/" + deviceName;

        http.begin(url);
        http.addHeader("X-M2M-Origin", accessKey);
        http.addHeader("Content-Type", "application/json;ty=4");

        String jsonData =
            "{\"m2m:cin\": {\"con\": \"" + String(tdsValue) + "\"}}";

        int httpCode = http.POST(jsonData);

        Serial.print("HTTP Status: ");
        Serial.println(httpCode);

        http.end();
    }

    delay(5000);
}
