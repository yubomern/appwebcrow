//<div id="nav-placeholder"></div
$(function() {
    /*$("#nav-placeholder").load("/static/html/nav.html", function() {
        // Callback function after nav.html has been loaded
        var username = "{{username}}";
        console.log(username);
        $("#username a").text(username);
    });*/
    $("#layoutSidenav_nav").load("/static/html/side-nav.html",function() {
        // Callback function after nav.html has been loaded
        
        var role = document.getElementById("myRole").textContent;
        var adminElement = document.querySelectorAll(".adminElement");
        var level2Element = document.querySelectorAll(".level2Element");
        var level2Element1 = document.querySelectorAll(".level2Element1");
        // Get all <div> elements with the class "modal-body"
        var modalBodies = document.querySelectorAll(".modal-body:not(.level3)");
        var modalFooters = document.querySelectorAll(".modal-footer:not(.level3)");
        if(role==0){
            /*for (var i = 0; i < adminElement.length; i++) {
                adminElement[i].style.display = "block";
            }*/
            
            $("#role").text("Administrateur");
        }
        else if(role==2){
            for (var i = 0; i < adminElement.length; i++) {
                adminElement[i].style.display = "none";
            }
            $("#role").text("Technicien confirmé");
        }
        else if (role==1){
            modalBodies.forEach(function(modalBody) {
                // Find the <ul> element inside the modal body
                var ulElements = modalBody.querySelectorAll("ul");
                // Add the "disabled1" class to the <ul> element
                ulElements.forEach(function(ulElement){
                    ulElement.classList.add("disabled1");
                });

            });
            modalFooters.forEach(function(modalFooter) {
                // Find the <ul> element inside the modal body
                /*var buttonElements = modalFooter.querySelectorAll("button");
                for (var i = 0; i < buttonElements.length; i++) {
                    buttonElements[i].style.display = "none";
                }*/
                modalFooter.style.display = "none";
            });
            level2Element = document.querySelectorAll(".level2Element");
            //nav dash and addons
            for (var i = 0; i < adminElement.length; i++) {
                adminElement[i].style.display = "none";
            }
            for (var i = 0; i < level2Element.length; i++) {
                level2Element[i].style.display = "none";
            }
            level2Element1.forEach(function(ulElement){
                ulElement.classList.add("disabled1");
            });
            
            $("#role").text("Technicien normal");
        }
        
    });
});
// Helper function to validate IP address
function isValidIPAddress(value,input) {
    var ValidIpAddressRegex = /^(([0-9]|[1-9][0-9]|1[0-9]{2}|2[0-4][0-9]|25[0-5])\.){3}([1-9]|[1-9][0-9]|1[0-9]{2}|2[0-4][0-9]|25[0-4])$/;
    if (ValidIpAddressRegex.test(value)){
        input.classList.remove('error');
        input.removeAttribute('title'); // Remove tooltip error message
        return true;
    }
    else{
        input.classList.add('error');
        input.setAttribute('title', 'Adresse IP invalide');
        return false;
    }
}
  
// Helper function to validate string length
function isValidHostName(value,input) {
var ValidHostnameRegex = /^(([a-zA-Z0-9]|[a-zA-Z0-9][a-zA-Z0-9\-]*[a-zA-Z0-9])\.)+([A-Za-z0-9]|[A-Za-z0-9][A-Za-z0-9\-]*[A-Za-z0-9])$/;
if (ValidHostnameRegex.test(value)){
    input.classList.remove('error');
    input.removeAttribute('title'); // Remove tooltip error message
    return true;
}
else{
    input.classList.add('error');
    input.setAttribute('title', 'Nom de domaine non valide');
    return false;
}
}
function isValidPassword(value,input,min,max) {
    //var ValidPassword = /^(?=.*\d)(?=.*[A-Za-z]).{8,16}$/;
   // var ValidPassword = new RegExp('^(?=.*\d)(?=.*[A-Za-z]).{8,16}$');
   var ValidPassword = new RegExp('^(?!\\s)(?=.*\\d)(?=.*[A-Za-z]).{'+min+','+max+'}$');
    if (ValidPassword.test(value)){
        input.classList.remove('error');
        input.removeAttribute('title'); // Remove tooltip error message
        return true;
    }
    else{
        input.classList.add('error');
        if(value.length>max)
        input.setAttribute('title', "L'entrée dépasse la limite.");
        else if(value.length==0)
        input.setAttribute('title', 'Ne peut pas être vide');
        else
        input.setAttribute('title', 'Le mot de passe nest pas suffisamment fort:au moins un chiffre, au moins une lettre (majuscule ou minuscule) entre  '+min+' and'+max+' caractères');
        return false;
    }
}
function isValidName(value,input,min,max) {
   // var ValidName=new RegExp('[a-zA-Z0-9_@./#&+-]{'+min+','+max+'}');
   //var ValidName=new RegExp('^(?!\s){1,32}$');
   var ValidName = new RegExp('^(?!\\s)[\\s\\S]{'+min+','+max+'}$');
    if (ValidName.test(value)){
        input.classList.remove('error');
        input.removeAttribute('title'); // Remove tooltip error message
        return true;
    }
    else{
        input.classList.add('error');
        input.setAttribute('title', 'Ne peut pas être vide');
        return false;
    }
}
function isValidPort(value,input) {   
    if (value>=1 && value<=65535){
        input.classList.remove('error');
        input.removeAttribute('title'); // Remove tooltip error message
        return true;
    }
    else{
        input.classList.add('error');
        input.setAttribute('title', 'Numéro de port invalide');
        return false;
    }
}

// Wait for the DOM to be ready
document.addEventListener("DOMContentLoaded", function () {
    // Get all input elements of type "number" with min and max attributes
    const numberInputs = document.querySelectorAll('input[type="number"][min][max]');

    // Iterate through each input element and add the tooltip
    numberInputs.forEach(function (input) {
        const min = parseFloat(input.getAttribute("min"));
        const max = parseFloat(input.getAttribute("max"));

        if (!isNaN(min) && !isNaN(max)) {
            const tooltip = `Plage ${min} à ${max}`;
            input.setAttribute("title", tooltip);
        }
    });
});
const language={
    "emptyTable": "Aucune donnée disponible dans le tableau",
    "loadingRecords": "Chargement...",
    "processing": "Traitement...",
    "select": {
        "rows": {
            "_": "%d lignes sélectionnées",
            "1": "1 ligne sélectionnée"
        },
        "cells": {
            "1": "1 cellule sélectionnée",
            "_": "%d cellules sélectionnées"
        },
        "columns": {
            "1": "1 colonne sélectionnée",
            "_": "%d colonnes sélectionnées"
        }
    },
    "autoFill": {
        "cancel": "Annuler",
        "fill": "Remplir toutes les cellules avec <i>%d<\/i>",
        "fillHorizontal": "Remplir les cellules horizontalement",
        "fillVertical": "Remplir les cellules verticalement"
    },
    "searchBuilder": {
        "conditions": {
            "date": {
                "after": "Après le",
                "before": "Avant le",
                "between": "Entre",
                "empty": "Vide",
                "not": "Différent de",
                "notBetween": "Pas entre",
                "notEmpty": "Non vide",
                "equals": "Égal à"
            },
            "number": {
                "between": "Entre",
                "empty": "Vide",
                "gt": "Supérieur à",
                "gte": "Supérieur ou égal à",
                "lt": "Inférieur à",
                "lte": "Inférieur ou égal à",
                "not": "Différent de",
                "notBetween": "Pas entre",
                "notEmpty": "Non vide",
                "equals": "Égal à"
            },
            "string": {
                "contains": "Contient",
                "empty": "Vide",
                "endsWith": "Se termine par",
                "not": "Différent de",
                "notEmpty": "Non vide",
                "startsWith": "Commence par",
                "equals": "Égal à",
                "notContains": "Ne contient pas",
                "notEndsWith": "Ne termine pas par",
                "notStartsWith": "Ne commence pas par"
            },
            "array": {
                "empty": "Vide",
                "contains": "Contient",
                "not": "Différent de",
                "notEmpty": "Non vide",
                "without": "Sans",
                "equals": "Égal à"
            }
        },
        "add": "Ajouter une condition",
        "button": {
            "0": "Recherche avancée",
            "_": "Recherche avancée (%d)"
        },
        "clearAll": "Effacer tout",
        "condition": "Condition",
        "data": "Donnée",
        "deleteTitle": "Supprimer la règle de filtrage",
        "logicAnd": "Et",
        "logicOr": "Ou",
        "title": {
            "0": "Recherche avancée",
            "_": "Recherche avancée (%d)"
        },
        "value": "Valeur",
        "leftTitle": "Désindenter le critère",
        "rightTitle": "Indenter le critère"
    },
    "searchPanes": {
        "clearMessage": "Effacer tout",
        "count": "{total}",
        "title": "Filtres actifs - %d",
        "collapse": {
            "0": "Volet de recherche",
            "_": "Volet de recherche (%d)"
        },
        "countFiltered": "{shown} ({total})",
        "emptyPanes": "Pas de volet de recherche",
        "loadMessage": "Chargement du volet de recherche...",
        "collapseMessage": "Réduire tout",
        "showMessage": "Montrer tout"
    },
    "buttons": {
        "collection": "Collection",
        "colvis": "Visibilité colonnes",
        "colvisRestore": "Rétablir visibilité",
        "copy": "Copier",
        "copySuccess": {
            "1": "1 ligne copiée dans le presse-papier",
            "_": "%d lignes copiées dans le presse-papier"
        },
        "copyTitle": "Copier dans le presse-papier",
        "csv": "CSV",
        "excel": "Excel",
        "pageLength": {
            "-1": "Afficher toutes les lignes",
            "_": "Afficher %d lignes",
            "1": "Afficher 1 ligne"
        },
        "pdf": "PDF",
        "print": "Imprimer",
        "copyKeys": "Appuyez sur ctrl ou u2318 + C pour copier les données du tableau dans votre presse-papier.",
        "createState": "Créer un état",
        "removeAllStates": "Supprimer tous les états",
        "removeState": "Supprimer",
        "renameState": "Renommer",
        "savedStates": "États sauvegardés",
        "stateRestore": "État %d",
        "updateState": "Mettre à jour"
    },
    "decimal": ",",
    "datetime": {
        "previous": "Précédent",
        "next": "Suivant",
        "hours": "Heures",
        "minutes": "Minutes",
        "seconds": "Secondes",
        "unknown": "-",
        "amPm": [
            "am",
            "pm"
        ],
        "months": {
            "0": "Janvier",
            "2": "Mars",
            "3": "Avril",
            "4": "Mai",
            "5": "Juin",
            "6": "Juillet",
            "8": "Septembre",
            "9": "Octobre",
            "10": "Novembre",
            "1": "Février",
            "11": "Décembre",
            "7": "Août"
        },
        "weekdays": [
            "Dim",
            "Lun",
            "Mar",
            "Mer",
            "Jeu",
            "Ven",
            "Sam"
        ]
    },
    "editor": {
        "close": "Fermer",
        "create": {
            "title": "Créer une nouvelle entrée",
            "button": "Nouveau",
            "submit": "Créer"
        },
        "edit": {
            "button": "Editer",
            "title": "Editer Entrée",
            "submit": "Mettre à jour"
        },
        "remove": {
            "button": "Supprimer",
            "title": "Supprimer",
            "submit": "Supprimer",
            "confirm": {
                "_": "Êtes-vous sûr de vouloir supprimer %d lignes ?",
                "1": "Êtes-vous sûr de vouloir supprimer 1 ligne ?"
            }
        },
        "multi": {
            "title": "Valeurs multiples",
            "info": "Les éléments sélectionnés contiennent différentes valeurs pour cette entrée. Pour modifier et définir tous les éléments de cette entrée à la même valeur, cliquez ou tapez ici, sinon ils conserveront leurs valeurs individuelles.",
            "restore": "Annuler les modifications",
            "noMulti": "Ce champ peut être modifié individuellement, mais ne fait pas partie d'un groupe. "
        },
        "error": {
            "system": "Une erreur système s'est produite (<a target=\"\\\" rel=\"nofollow\" href=\"\\\">Plus d'information<\/a>)."
        }
    },
    "stateRestore": {
        "removeSubmit": "Supprimer",
        "creationModal": {
            "button": "Créer",
            "order": "Tri",
            "paging": "Pagination",
            "scroller": "Position du défilement",
            "search": "Recherche",
            "select": "Sélection",
            "columns": {
                "search": "Recherche par colonne",
                "visible": "Visibilité des colonnes"
            },
            "name": "Nom :",
            "searchBuilder": "Recherche avancée",
            "title": "Créer un nouvel état",
            "toggleLabel": "Inclus :"
        },
        "renameButton": "Renommer",
        "duplicateError": "Il existe déjà un état avec ce nom.",
        "emptyError": "Le nom ne peut pas être vide.",
        "emptyStates": "Aucun état sauvegardé",
        "removeConfirm": "Voulez vous vraiment supprimer %s ?",
        "removeError": "Échec de la suppression de l'état.",
        "removeJoiner": "et",
        "removeTitle": "Supprimer l'état",
        "renameLabel": "Nouveau nom pour %s :",
        "renameTitle": "Renommer l'état"
    },
    "info": "Affichage de _START_ à _END_ sur _TOTAL_ entrées",
    "infoEmpty": "Affichage de 0 à 0 sur 0 entrées",
    "infoFiltered": "(filtrées depuis un total de _MAX_ entrées)",
    "lengthMenu": "Afficher _MENU_ entrées",
    "paginate": {
        "first": "Première",
        "last": "Dernière",
        "next": "Suivante",
        "previous": "Précédente"
    },
    "zeroRecords": "Aucune entrée correspondante trouvée",
    "aria": {
        "sortAscending": " : activer pour trier la colonne par ordre croissant",
        "sortDescending": " : activer pour trier la colonne par ordre décroissant"
    },
    "infoThousands": " ",
    "search": "Rechercher :",
    "thousands": " "
}  