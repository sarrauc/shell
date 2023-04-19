#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>

#include "terminal.h"
#include "noeud.h"
#include "debug.h"
#include "arbre.h"

//---- Fonctions principales ----//

void ls(noeud *courant){
    if(DEBUG) printf("DEBUG : ----> Appel ls\n");
    liste_noeud *aux = courant->fils;

    if(aux == NULL){
        printf("Le dossier est vide\n");
    } else {
        printf("ls(%s) : \n", courant->nom);
        while(aux->succ != NULL){
            printf("%s\n", aux->no->nom);
            aux = aux->succ;
        }

        if(aux != NULL){
            printf("%s\n", aux->no->nom);
        }
    }
}

void cd(char* chem, noeud *courant){
    if(DEBUG) printf("DEBUG : ----> Appel cd\n");
    // Cas où le chemin est vide : revenir à la racine

    if(strcmp(chem, "") == 0){
        if(DEBUG) printf("DEBUG : ----> Cas où le chemin est vide\n");
        courant = courant->racine;
        return;
    }
    // Cas où le chemin est ".." : remonter d'un dossier

    if(strcmp(chem, "..") == 0){
        if(DEBUG) printf("DEBUG : ----> Cas où le chemin est ..\n");
        courant = courant->pere;
        return;
    }

    // Cas où le dossier est un fils direct du dossier courant
    if(isFils(courant, chem)){
        if(DEBUG) printf("DEBUG : ----> Cas où le chemin est un fils direct\n");
        liste_noeud *aux = courant->fils;
        while(aux->succ != NULL && strcmp(aux->no->nom,chem)!=0){
            aux = aux->succ;
        }
        if(strcmp(aux->no->nom,chem)==0 ){
            if(aux->no->est_dossier){
                courant = aux->no;   
            } else {
                perror("Le chemin ne mène pas à un dossier");
                exit(1);
            }
        }
        return;
    }
    
    // Cas où le chemin est plus complexe 

    courant = chercherNoeud(courant, chem, true, false, false, false);
    return;
}

void pwd(noeud *courant){

    noeud *aux = courant;
    char *chemin = "";

    do{
        //char *tmp = malloc(sizeof(char) * (strlen(aux->nom) + strlen(chemin) + 2));
        //strcpy(tmp, "/");
        char tmp[100];
        sprintf(tmp, "/"); 
        strcat(tmp, aux->nom);
        strcat(tmp, chemin);
        chemin = tmp;
        //free(tmp);
        aux = aux->pere;
    } while(aux->pere != aux);
    
    printf("chemin : %s\n", chemin);
}

//---- Fonctions auxiliaires ----//