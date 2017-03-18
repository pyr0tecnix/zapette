#include <SPI.h>
#include <OSCBundle.h>
#include <ArduinoJson.h>
#include <ESP8266WiFi.h>
#include <WiFiUDP.h>
#include <ESP8266mDNS.h>
#include <ESP8266WebServer.h>
#include <FS.h>
#include <ESP8266HTTPUpdateServer.h>

#include <baballe.h>
#include <motCommande.h>
#include <moTSerial.h>
#include <moTLED.h>
#include <baballeScript.h>
#include <moTWIFI.h>
#include <moTBonjour.h>
#include <baballeButton.h>
#include <moTOTA.h>
#include <baballeWebserver.h>

Baballe _baballe = Baballe();
void setup() {
  _baballe.init();
}

void loop() {
  _baballe.run();
}
