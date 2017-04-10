/*
Dernière modification : 18/03/17
© Patrice Vieyra - contact@magicofthings.fr

Librairie contenant l'application Zapette

- Version de l'application : 1.0

Define

- Version de l'application : 1.0

Méthodes
Publiques

- Constructeur : Instanciation de l'objet zapette. Initialisation de l'attribut _config
- void init() : Initialise les modules selon la configuration
- void run() : Lance l'application et appelle les méthodes ayant besoin de tourner en boucle

*/

#ifndef zapette
#define zapette

/*Gestion des commandes générales*/
#include <moTCommande.h>

/*Gestion des messages série*/
#include <moTSerial.h>

/*Gestion de Bonjour/Zeroconf*/
#include <moTBonjour.h>

/*Gestion du WIFI*/
#include <moTWIFI.h>

/*Gestion du webserver*/
#include <zapetteWebserver.h>

/*Manifeste*/
#include <moTConfig.h>

/*Gestion de l'OSC*/
#include <motOSC.h>

/*Gestion de la mémoire*/
#include <motStorage.h>

class Zapette {

public:
  /*Constructeur*/
  Zapette();

  void init();
  void run();

};
#endif
