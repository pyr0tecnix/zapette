#include <SPI.h>
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <FS.h>
#include <ESP8266HTTPUpdateServer.h>

#include <moTSerial.h>
#include <moTWIFI.h>
#include <zapetteWebserver.h>
#include <moTOTA.h>

MoTSerial s = MoTSerial();
ZapetteWebserver s_Web = ZapetteWebserver();
MoTWIFI s_WIFI = MoTWIFI();

void setup() {

  s.begin(115200);
  s.setVerboseLevel(DEBUG);
  s_WIFI.init("baballe-001", "", AP);
  s_Web.init();
}


void loop() {
  s_Web.run();
}
