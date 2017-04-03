/*zapetteWebserver.h
Dernière modification : 18/03/17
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

#ifndef baballeWebserver
#define baballeWebserver


#include <moTWebserver.h>
#include <moTOSC.h>

class ZapetteWebserver : protected MoTWebserver {

  public:
    /*Constructeur*/
    ZapetteWebserver();
    static void init();
    static void run();

  private:
    static String getContentType(String filename);
    static bool handleFileRead(String path);
    static void handleFileUpload();

    static void handleReadCommand();
    static void handleWriteCommand();
    static void handleExecuteCommand();

    static void execute(char* data);

};


#endif
