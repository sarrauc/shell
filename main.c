#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>
#include "main.h"


//---- Structures de données ----//

struct noeud {
    bool est_dossier ;
    char nom [100];
    struct noeud * pere ;
    struct noeud * racine ;
    struct liste_noeud * fils ;
};

struct liste_noeud {
    struct noeud * no ;
    struct liste_noeud * succ ;
};

//---- Variables globales ----//

noeud * courant;

//---- Redéfinitions ----//

typedef struct noeud noeud ;
typedef struct liste_noeud liste_noeud ;

//---- Main ----//

int main(){

}

//---- Fonctions principales ----//

void touch(char* nom){
    // Vérification de la conformité du nom
    
    if(!verifNom(nom)){
        return;
    }

    // Création du noeud

    noeud *n = malloc(sizeof(noeud));
    n->est_dossier = false;
    n->pere = courant;
    n->racine = courant->racine;
    n->fils = NULL;

    // Ajout du noeud à la liste des fils du dossier courant

    if(courant->fils == NULL){
        //courant->fils = malloc(sizeof(liste_noeud));

    }
}

//---- Fonctions  auxiliaires ----//

noeud* creerRacine(){
    noeud *n = malloc(sizeof(noeud));
    n->est_dossier = true;
    n->nom[0] = " ";
    n->nom[1] = "\0";
    n->pere = n;
    n->racine = n;
    n->fils = NULL;

    courant = n;

    return n;
}

bool verifNom(char* nom){

    size_t len;

    for (size_t len = 0; nom[len] != "\0"; len++){
        if(!isalnum(nom[len])){
            printf("Le nom du fichier contient des caractères non autorisés");
            return false;
        }
    }

    if(len > 98){
        printf("Le nom du fichier est trop long");
        return false;
    }

    if(len == 0){
        printf("Le nom du fichier est vide");
        return false;
    }

    return true;
}


