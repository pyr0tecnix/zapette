/*
application-lock.js
Dernière modification : 18/03/17
© Patrice Vieyra - contact@magicofthings.fr

Fichier contenant les fonctions spécifiques au vérouillage de l'application Zapette

Liste des fonctions :
- lockFunctions : Vérouille l'affichage
- unlockFunctions : Devérouille l'affichage
*/

/* ======================================================================
Fonction: lockFunctions
Purpose : Vérouille la modification du formulaire, l'import et l'upload
Comments	: Cette fonction est appelée au lorsque la checkbox lock passe à vraie
====================================================================== */
function lockFunctions() {
  console.log("STACK - lockFunctions");
  /*Désactive les inputs*/
  document.querySelector("#IP").disabled = true;
  document.querySelector("#port").disabled = true;
  document.querySelector("#adresse").disabled = true;
  document.querySelector("#valeur").disabled = true;
  /*Désactive les boutons*/
  document.querySelector("#input_import").disabled = true;
  document.querySelector("#input_upload").disabled = true;

}

/* ======================================================================
Fonction: unlockFunctions
Purpose : Autorise la modification du formulaire, l'import et l'upload
Comments	: Cette fonction est appelée au lorsque la checkbox lock passe à faux
====================================================================== */
function unlockFunctions() {
  console.log("STACK - unlockFunctions");
  /*Active les inputs*/
  document.querySelector("#IP").disabled = false;
  document.querySelector("#port").disabled = false;
  document.querySelector("#adresse").disabled = false;
  document.querySelector("#valeur").disabled = false;
  /*Active les boutons*/
  document.querySelector("#input_import").disabled = false;
  document.querySelector("#input_upload").disabled = false;
}
