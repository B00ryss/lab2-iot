#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

//brak fizycznego sensora
float getTemperature() {
  return 24.5;
}

ESP8266WebServer server(80);

void setup() {
  Serial.begin(115200);

  WiFi.mode(WIFI_AP);
  WiFi.softAP("Stacja-LAB-12345", "inzynier2026");

  Serial.print("IP: ");
  Serial.println(WiFi.softAPIP());

  server.on("/sensor", []() {
    float temp = getTemperature();

    String json = "{";
    json += "\"temp\": ";
    json += String(temp, 2);
    json += "}";

    server.send(200, "application/json", json);
  });

  server.begin();
}

void loop() {
  server.handleClient();
}