/*
application-buttons.js
Dernière modification : 18/03/17
© Patrice Vieyra - contact@magicofthings.fr

Fichier contenant les fonctions spécifiques aux boutons l'application Zapette

Liste des fonctions :
- click : Vérouille l'affichage
- unlockFunctions : Devérouille l'affichage
*/

/* ======================================================================
Fonction: click
Purpose : Envoie la commande 'id' si l'application est vérouillée, récupère les
          données de la commande 'id' sinon.
Comments	: Cette fonction est appelée lorsque l'on clique sur l'un des radio
====================================================================== */
function click(id) {
  console.log("STACK - click");
  /*Modifications vérouillées => On envoie l'ID*/
  if(document.querySelector("#lock_chk").checked) {
    sendData("zapette_commande_" + id, "execute");
  }
  else {
    getData("zapette_commande_" + id, setForm);
  }
}

/* ======================================================================
Fonction: hover
Purpose : Récupère les données de la commande 'id'
Comments	: Cette fonction est appelée au survol d'un des boutons radios
====================================================================== */
function hover(id) {
  console.log("STACK - hover");
  if(document.querySelector("#lock_chk").checked) {
    getData("zapette_commande_" + id, setForm);
  }
}
