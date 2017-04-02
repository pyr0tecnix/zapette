/*zapetteWebserver.cpp
Dernière modification : 15/10/16
© Patrice Vieyra - contact@magicofthings.fr

Librairie ayant pour but de gérer le serveur web.

Méthodes
  Publiques

    - Constructeur : Instanciation de l'objet. Pas utilisé dans notre cas, la classe
      est statique
    - void init() : Initialise le serveur web et les différentes routes
    - void run() : Permet de recevoir les requêtes des navigateurs web. La méthode doit être appelée dans la méthode loop de l'ESP
	  - String getContentType(string filename) : Renvoie le type du fichier, text/html, image/png...
    - bool handleFileRead(String path) : Lit le fichier situé à l'adresse path
    - void handleFileUpload() : Permet d'uploader des fichiers sur la balle
    - void handleReadScript() : Permet de récupérer le script depuis le navigateur pour l'enregistrer sur la balle
    - void handleSendScript() : Permet de récupérer le script et de l'envoyer vers le navigateur
*/

#include "zapetteWebserver.h"

ZapetteWebserver::ZapetteWebserver() {}

void ZapetteWebserver::init(){
  MoTWebserver::initBegin();
  _server.on("/getdata", HTTP_POST, handleReadCommand);
  _server.on("/setdata", HTTP_POST, handleWriteCommand);
  _server.on("/execute", HTTP_POST, handleExecuteCommand);
  MoTWebserver::initEnd();
}

void ZapetteWebserver::handleReadCommand(){
  MoTSerial::print("Lecture de la commande..", INFO, true);
  String data;
  char filename[30];
  char command_temp[20];
  _server.arg(0).toCharArray(command_temp, 20);
  sprintf(filename, "/%s.json", command_temp);
  MoTSerial::print(filename, DEBUG, true);
  File file = SPIFFS.open(filename, "r");
  if (!file) {
    return;
  }
  while (file.available()) {
    data += (char)file.read();
  }
  file.close();
  MoTSerial::print("Ok", INFO, true);
  MoTSerial::print("Envoie de la commande..", INFO, true);
  MoTSerial::print(data, INFO, true);
  _server.send(200, "application/json", data);
  MoTSerial::print("Ok", INFO, true);
}


void ZapetteWebserver::handleWriteCommand(){
  MoTSerial::print("Réception de la commande", INFO, true);
  MoTSerial::print(_server.arg(0), DEBUG, true);
  MoTSerial::print("Ok", INFO, true);
  MoTSerial::print("Enregistrement de la commande", INFO, true);
  MoTSerial::print(_server.argName(0), DEBUG, true);
  char filename[30];
  char command_temp[20];
  _server.argName(0).toCharArray(command_temp, 20);
  sprintf(filename, "/zapette_commande_%s.json", command_temp);
  MoTSerial::print(filename, DEBUG, true);
  File file = SPIFFS.open(filename, "w");
  if (!file) {
    return;
  }
  file.print(_server.arg(0));
  file.close();
  MoTSerial::print("Ok", INFO, true);
  _server.send(200, "text/plain");
}

void ZapetteWebserver::handleExecuteCommand(){
  _server.send(200, "text/plain");
}


void ZapetteWebserver::run() {
  MoTWebserver::run();
}

String ZapetteWebserver::getContentType(String filename){
  MoTSerial::print(filename, INFO, true);
  return MoTWebserver::getContentType(filename);
}

bool ZapetteWebserver::handleFileRead(String path){
  MoTSerial::print(path, INFO, true);
  return MoTWebserver::handleFileRead(path);
}

void ZapetteWebserver::handleFileUpload(){
  return MoTWebserver::handleFileUpload();
}
