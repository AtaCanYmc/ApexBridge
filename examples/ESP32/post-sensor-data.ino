/*******************************************************************
   POST JSON sensor data to an Oracle APEX RESTful API with Bearer auth
 *******************************************************************/

#include "ApexBridge.h"
#include <WiFi.h>
#include <WiFiClientSecure.h>

const char* ssid = "<your-ssid>";
const char* password = "<your-password>";

WiFiClientSecure clientApex;
String schema = "<your-schema>";
String base_path = "/pls/apex";
String token = "<your-bearer-token>";

void connectWifi(const char* ssid, const char* pwd) {
    WiFi.begin(ssid, pwd);
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
    }
}

void setup() {
    Serial.begin(115200);
    connectWifi(ssid, password);

    clientApex.setCACert(ORACLE_APEX_CERTIFICATE);
    ApexBridge apex(schema, base_path, clientApex);
    apex.setToken(token);
    apex.prepareURL("sensor", "readings");

    DynamicJsonDocument payload(256);
    payload["device_id"] = "esp32-01";
    payload["temperature"] = 24.1;
    payload["humidity"] = 45;

    DynamicJsonDocument response = apex.sendRequest(payload, "POST");
    Serial.println(response["status"].as<String>());
}

void loop() {
}
