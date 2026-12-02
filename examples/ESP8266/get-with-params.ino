/*******************************************************************
   GET request with path segments and query parameters on ESP8266
 *******************************************************************/

#include "ApexBridge.h"
#include <ESP8266WiFi.h>
#include <WiFiClientSecure.h>

const char* ssid = "<your-ssid>";
const char* password = "<your-password>";

X509List cert(ORACLE_APEX_CERTIFICATE);
WiFiClientSecure clientApex;
String schema = "<your-schema>";
String base_path = "/pls/apex";

void connectWifi(const char* ssid, const char* pwd) {
    WiFi.mode(WIFI_STA);
    WiFi.begin(ssid, pwd);
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
    }
}

void setup() {
    Serial.begin(115200);
    clientApex.setTrustAnchors(&cert);
    connectWifi(ssid, password);

    ApexBridge apex(schema, base_path, clientApex);
    apex.prepareURL("sensor", "readings");
    apex.addPath("latest");
    apex.addParameter("device_id", "esp8266-01");
    apex.addParameter("limit", "5");

    DynamicJsonDocument response = apex.sendRequest("GET");
    Serial.println(response["value"].as<String>());
}

void loop() {
}
