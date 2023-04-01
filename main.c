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

//---- Redéfinitions ----//

typedef struct noeud noeud ;
typedef struct liste_noeud liste_noeud ;

//---- Variables globales ----//

noeud * courant;

//---- Main ----//

int main(){

    noeud * racine = creerRacine();
    touch("fichier1");
    touch("fichier2");
    touch("fichier3");
    ls();
    
    freeNoeud(racine);

}

//---- Fonctions principales ----//

void ls(){

    liste_noeud *aux = courant->fils;
    
    while(aux->succ != NULL){
        printf("%s\n", aux->no->nom);
        aux = aux->succ;
    }

    if(aux != NULL){
        printf("%s\n", aux->no->nom);
    }
}

void touch(char* newNom){
    // Vérification de la conformité du nom
    
    if(!verifNom(newNom)){
        return;
    }

    // Création du noeud

    noeud *n = malloc(sizeof(noeud));
    n->est_dossier = false;
    n->pere = courant;
    n->racine = courant->racine;
    n->fils = NULL;

    for (size_t i = 0; newNom[i] != '\0'; i++){
        n->nom[i] = newNom[i];
    }
    

    // Ajout du noeud à la liste des fils du dossier courant

    ajoutFils(courant, n);
}

//---- Fonctions  auxiliaires ----//

noeud* creerRacine(){
    noeud *n = malloc(sizeof(noeud));
    n->est_dossier = true;
    n->nom[0] = '\0';
    n->pere = n;
    n->racine = n;
    n->fils = NULL;

    courant = n;

    return n;
}

void ajoutFils(noeud *pere, noeud *fils){
    if(pere->fils == NULL){
        pere->fils = malloc(sizeof(liste_noeud));
        pere->fils->no = fils;
        pere->fils->succ = NULL;
    } else {
        liste_noeud *l = pere->fils;
        while(l->succ != NULL){
            l = l->succ;
        }
        l->succ = malloc(sizeof(liste_noeud));
        l->succ->no = fils;
        l->succ->succ = NULL;
    }
}

void freeNoeud(noeud *no){
    if(no->fils != NULL){
        freeListeNoeud(no->fils);
    }
    free(no);
}

void freeListeNoeud(liste_noeud *l){
    if(l->succ != NULL){
        freeListeNoeud(l->succ);
    }
    freeNoeud(l->no);
    free(l);
}

bool verifNom(char* nom){

    size_t len=0;

    while (nom[len] != '\0'){
        if(!isalnum(nom[len])){
            printf("Le nom du fichier contient des caractères non autorisés\n");
            return false;
        }
        len++;
    }

    if(len > 98){
        printf("Le nom du fichier est trop long\n");
        return false;
    }

    if(len == 0){
        printf("Le nom du fichier est vide\n");
        return false;
    }

    return true;
}


