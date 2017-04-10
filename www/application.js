/*
application.js
Dernière modification : 12/03/17
© Patrice Vieyra - contact@magicofthings.fr

Fichier contenant les fonctions spécifiques à l'application Zapette

Liste des fonctions :
- getInitialData_ZapetteApp : Exporte les données au format json sous forme d'un fichier
- addEventListener : Importe les données du fichier
- onFileReadComplete : Fonction permettant d'utiliser les données lues dans le fichier importé
*/

/* ======================================================================
Fonction: getInitialData_ZapetteApp
Purpose : Appelle les fonctions setForm et addEventListener
Comments	: Cette fonction est appelée au chargement de la page application.html
====================================================================== */
function getInitialData_ZapetteApp() {
  console.log("STACK - getInitialData_ZapetteApp");
  getData("zapette_commande_1", setForm);
  getData("manifest", displayAppData);
  addEventListener();
  /*Vérouillage au chargement*/
  lockFunctions();
}

/* ======================================================================
Fonction: addEventListener
Purpose : Ajoute les listeners utilisées dans la page html, formulaire, import et export
====================================================================== */
function addEventListener() {
  console.log("STACK - addEventListener");
  /*Ajout d'un listener sur la soumission du formulaire*/
  var _form = document.querySelector("#form_config");
  _form.addEventListener("submit", function(event){
    /*Annule la soumission classique du formulaire*/
    event.preventDefault();
    sendFormData("form_config", "setdata", "zapette_commande_" + getActiveRadio());
  });
  /*Ajout d'un listener pour l'exportation du script*/
  var _exportButton = document.querySelector("#input_export");
  _exportButton.addEventListener("click", function(event){
    exportFile(JSON.stringify(getFormData("form_config")), "applicationZapette");
  });
  /*Ajout d'un listener pour l'importation du script*/
  var _importButton = document.querySelector("#input_import");
  _importButton.addEventListener("click", function(event){
    event.preventDefault();
    document.querySelector("#hiddenfile").click();
    importFile();
  });
  /*Ajout d'un listener sur le switch de la checkbox*/
  var _lockChk = document.querySelector("#lock_chk");
  _lockChk.addEventListener("change", function(event){
    if(_lockChk.checked) {
      lockFunctions();
      document.querySelector("#lbl_lock_chk").innerHTML = "Unlock";
    }
    else {
      unlockFunctions();
      document.querySelector("#lbl_lock_chk").innerHTML = "Lock";
    }
  });
  /*Ajout d'un listener sur le click et le survol du bouton 1*/
  var _radio1 = document.querySelector("#radio1");
  _radio1.addEventListener("click", function(event){
    click(1);
  });
  document.querySelector("#label1").addEventListener("mouseover", function(event){
    hover(1);
  });
  /*Ajout d'un listener sur le click et le survol du bouton 2*/
  var _radio2 = document.querySelector("#radio2");
  _radio2.addEventListener("click", function(event){
    click(2);
  });
  document.querySelector("#label2").addEventListener("mouseover", function(event){
    hover(2);
  });
  /*Ajout d'un listener sur le click et le survol du bouton 3*/
  var _radio3 = document.querySelector("#radio3");
  _radio3.addEventListener("click", function(event){
    click(3);
  });
  document.querySelector("#label3").addEventListener("mouseover", function(event){
    hover(3);
  });
  /*Ajout d'un listener sur le click et le survol du bouton 4*/
  var _radio4 = document.querySelector("#radio4");
  _radio4.addEventListener("click", function(event){
    click(4);
  });
  document.querySelector("#label4").addEventListener("mouseover", function(event){
    hover(4);
  });
}

/* ======================================================================
Fonction: onFileReadComplete
Purpose : Fonction permettant d'utiliser les données lues dans le fichier importé
Input 	: Evenement de fin de lecture du fichier
Comments	: Cette fonction est couplée à la fonction importFile, située dans le
fichier import-export.js
====================================================================== */
function onFileReadComplete(event) {
  console.log("STACK - import fin");
  setForm(event.target.result);
}


/* ======================================================================
Fonction: getActiveRadio
Purpose : Permet de récupérer l'identifiant du radio actif
Comments	: Cette fonction est appelée lors de l'appel de la fonction sendFormData
déclenché par la soumission du formulaire
====================================================================== */
function getActiveRadio() {
  console.log("STACK - getActiveRadio");
  var id = "";
  for (cpt=1; cpt < 5; cpt++) {
    if(document.querySelector("#radio" + cpt).checked) {
      id = cpt;
    }
  }
  console.log(id);
  return id;
}
