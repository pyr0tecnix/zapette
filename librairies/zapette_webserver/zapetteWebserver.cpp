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
  MoTSerial::print("Exécution de la commande..", INFO, true);
  char filename[30];
  char command_temp[20];
  _server.arg(0).toCharArray(command_temp, 20);
  sprintf(filename, "/%s.json", command_temp);
  MoTSerial::print(filename, DEBUG, true);
  File file = SPIFFS.open(filename, "r");
  if (!file) {
    return;
  }
  size_t size = file.size();
  std::unique_ptr<char[]> buf(new char[size]);
  file.readBytes(buf.get(), size);
  file.close();

  execute(buf.get());
  _server.send(200, "text/plain");
}

void ZapetteWebserver::execute(char* data) {
  MoTSerial::print("Récupération de la commande..", INFO, true);
  StaticJsonBuffer<2000> jsonBuffer;
  JsonObject& _json = jsonBuffer.parseObject(data);
    _json.printTo(Serial);
    if (!_json.success()) {
      MoTSerial::print("Erreur lors du parse du fichier de commande.", ERROR, true);
    }
    MoTSerial::print("Ok", INFO, true);
    /*Récupération des données*/
    char* ip0; //Variable temporaire de stockage du byte[0] des adresses IP
    char* ip1; //Variable temporaire de stockage du byte[1] des adresses IP
    char* ip2; //Variable temporaire de stockage du byte[2] des adresses IP
    char* ip3; //Variable temporaire de stockage du byte[3] des adresses IP
    char* t;
    const char* temp_0;
    const char* temp_1;
    const char* temp_2;

    IPAddress _ip;
    char _address[50];
    char _value[50];

    temp_0 = _json["IP"];
    ip0 = strtok_r(const_cast<char*>(temp_0), ".", &t); //Split la variable value en deux chaînes en utilisant comme séparateur le "." Renvoie la partie gauche et stock le reste dans le pointeur t
    ip1 = strtok_r(t, ".", &t);
    ip2 = strtok_r(t, ".", &t);
    ip3 = strtok_r(t, ".", &t);
    _ip = IPAddress(atoi(ip0), atoi(ip1), atoi(ip2), atoi(ip3));

    temp_1 = _json["adresse"];
    sprintf(_address, "%s", const_cast<char*>(temp_1));

    temp_2 = _json["valeur"];
    sprintf(_value, "%s", const_cast<char*>(temp_2));

    MoTSerial::print("Envoie de la commande : ", INFO, false);
    MoTSerial::print(_value, INFO, false);
    MoTSerial::print(" à l'adresse ", INFO, false);
    MoTSerial::print(_address, INFO, false);
    MoTSerial::print(" ", INFO, false);
    MoTSerial::print(MoTCommande::IPAddressToString(_ip), INFO, false);
    MoTSerial::print(":", INFO, false);
    MoTSerial::print((int)_json["port"], INFO, true);

    MoTOSC::send(_address, _value, _ip, (unsigned int)_json["port"]);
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
