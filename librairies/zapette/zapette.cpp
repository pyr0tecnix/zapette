/*
zapette.cpp
Dernière modification : 15/10/16
© Patrice Vieyra - contact@magicofthings.fr

Librairie contenant l'application Zappette

- Version de l'application : 1.0

Méthodes
Publiques

- Constructeur : Instanciation de l'objet zapette.
- void init() : Initialise les modules selon la configuration
- void run() : Lance l'application et appelle les méthodes ayant besoin de tourner en boucle

*/



#include "zapette.h"


Zapette::Zapette() {}

void Zapette::init() {


	/*Variables locales*/
	bool _retour = false;
	const char *_ssid = "MoT-Zapette_001";
	const char *_password = "";

	/*Initialisation de la liaison série*/
	MoTSerial::begin(115200);
	MoTSerial::setVerboseLevel(DEBUG);
	MoTSerial::print("Initialisation de l'application..", INFO, true);

	/*Initialisation de la mémoire*/
	MoTStorage::init();

	/*Chargement de la configuration*/
	MoTSerial::print("Chargement de la configuration WiFi client", INFO, true);
	// _retour = MoTConfigWiFiClient::load();

	if(!_retour) {
		MoTSerial::print("Démarrage en mode dégradé suite à une erreur de chargement de la configuration", INFO, true);
		MoTSerial::print("Chargement de la configuration WiFi AP", INFO, true);
		_retour = MoTConfigWiFiAP::load();
		if(!_retour) {
			MoTSerial::print("Chargement de la configuration WiFi AP par défaut", INFO, true);
			MoTWIFI::init(_ssid, _password, AP);
			MoTBonjour::init("MoT-Zapette_001");
		}
		else {
			MoTWIFI::init(MoTConfigWiFiAP::getWifiSSID(), MoTConfigWiFiAP::getWifiPassword(), AP);
			MoTBonjour::init(MoTConfigWiFiAP::getModuleBonjourName());
		}
	}
	else {
		MoTWIFI::init(MoTConfigWiFiClient::getWifiSSID(), MoTConfigWiFiClient::getWifiPassword(), MoTConfigWiFiClient::getModuleOscIp(), MoTConfigWiFiClient::getWifiMasque(), MoTConfigWiFiClient::getWifiPasserelle());
		/*Initialisation de l'OSC avec un port par défaut*/
		MoTOSC::init(MoTConfigWiFiClient::getModuleOscIp(), MoTConfigWiFiClient::getMasterOscPort(), MoTConfigWiFiClient::getModuleOscPort());

		/*Initialisation du protocole Bonjour/Zeroconf*/
		MoTBonjour::init(MoTConfigWiFiClient::getModuleBonjourName());

		/*Ajout du service OSC*/
		MoTBonjour::addService("osc", MoTConfigWiFiClient::getMasterOscPort(), true);
	}

	/*Initialisation du webserver*/
	ZapetteWebserver::init();
	MoTSerial::print("Webserver Ok", DEBUG, true);

	/*Ajout du service HTTP*/
	MoTBonjour::addService("http", 80, false);

	/*Chargement du manifeste*/
	Manifest::load();
	Manifest::print();
	MoTSerial::print("Ok", INFO, true);
}


/*Lancement de l'application
Liste des modules ayant besoin d'un appel en boucle
- module webserver

Paramètes : aucun
Retour : aucun
*/
void Zapette::run() {
	ZapetteWebserver::run();
}
