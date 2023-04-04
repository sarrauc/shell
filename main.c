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
    pwd();
    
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

void pwd(){
    noeud *aux = courant;
    char chemin[1000];
    chemin[0] = '\0';
    while(aux->pere != aux){
        
        char temp[50]; // Chaîne temporaire pour stocker la valeur initiale de str
        strcpy(temp, chemin); // Copie de str dans temp
        strcpy(chemin, aux->nom); // Copie de prefix au début de str
        strcat(chemin, temp);

        aux = aux->pere;
    }
    printf("chemin :%s\n", chemin);
}

void touch(char* nom){
    // Vérification de la conformité du nom
    if(!verifNom(nom)){
        return;
    }

    // Création du noeud
    noeud* n = creerNoeud(nom, courant, courant->racine, false);
    
    // Ajout du noeud à la liste des fils du dossier courant
    ajoutFils(courant, n);
}

void mkdir(char* nom){
    // Vérification de la conformité du nom
    if(!verifNom(nom)){
        return;
    }

    // Création du noeud
    noeud* n = creerNoeud(nom, courant, courant->racine, true);
    
    // Ajout du noeud à la liste des fils du dossier courant
    ajoutFils(courant, n);
}

//---- Fonctions  auxiliaires ----//

noeud* creerRacine(){
    noeud *n = malloc(sizeof(noeud));

    if(n == NULL){
        perror("Probleme d'allocation");
        exit(1);
    }

    n->est_dossier = true;
    n->nom[0] = '\0';
    n->pere = n;
    n->racine = n;
    n->fils = NULL;

    courant = n;

    return n;
}

noeud* creerNoeud(char* nom, noeud *pere, noeud *racine, bool est_dossier){
    noeud *n = malloc(sizeof(noeud));

    if(n == NULL){
        perror("Probleme d'allocation");
        exit(1);
    }

    n->est_dossier = est_dossier;
    n->pere = pere;
    n->racine = racine;
    n->fils = NULL;

    for (size_t i = 0; nom[i] != '\0'; i++){
        n->nom[i] = nom[i];
    }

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


