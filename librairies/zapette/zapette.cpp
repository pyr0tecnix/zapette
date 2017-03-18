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

	/*Initialisation de la liaison série*/
	MoTSerial::begin(115200);
	MoTSerial::setVerboseLevel(DEBUG);

	MoTSerial::print("Zapette MoT - version ", INFO, false);
	MoTSerial::print(VERSION, INFO, true);
	MoTSerial::print("Initialisation de la Zapette..", INFO, true);

	/*Initialisation du bouton*/
	BaballeButton::init();

	/*Initialisation des LEDs*/
	MoTLEDRGB::init(PIN_R, PIN_G, PIN_B);

	/*Initialisation du Wifi*/
	MoTWIFI::init("Zappette_001", "", AP);

	/*Initialisation du webserver*/
	BaballeWebserver::init();
	MoTSerial::print("Webserver Ok", DEBUG, true);

	/*Initialisation du protocole Bonjour/Zeroconf*/
	MoTBonjour::init("Zappette_001");

	/*Ajout du service HTTP*/
	MoTBonjour::addService("http", 80, false);

	MoTSerial::print("Ok", INFO, true);
}


/*Lancement de l'application
Liste des modules ayant besoin d'un appel en boucle
- module webserver
- module bouton
- module script

Paramètes : aucun
Retour : aucun
*/
void Zapette::run() {
	BaballeButton::run();
	yield();
	if(BaballeButton::getState() == true){
		BaballeButton::setState(false);
		BaballeScript::run();
		yield();
	}
	BaballeWebserver::run();
}
