#include <SPI.h>
#include <OSCBundle.h>
#include <ArduinoJson.h>
#include <ESP8266WiFi.h>
#include <WiFiUDP.h>
#include <ESP8266mDNS.h>
#include <ESP8266WebServer.h>
#include <FS.h>
#include <ESP8266HTTPUpdateServer.h>

#include <zapette.h>
#include <motCommande.h>
#include <moTSerial.h>
#include <moTWIFI.h>
#include <moTBonjour.h>
#include <moTStorage.h>
#include <zapetteWebserver.h>

Zapette _zapette = Zapette();
void setup() {
  _zapette.init();
}

void loop() {
  _zapette.run();
}
