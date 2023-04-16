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

void ls(terminal *t){
    if(DEBUG) printf("DEBUG : ----> Appel ls\n");
    liste_noeud *aux = t->courant->fils;

    if(aux == NULL){
        printf("Le dossier est vide\n");
    } else {
        printf("ls(%s) : \n", t->courant->nom);
        while(aux->succ != NULL){
            printf("%s\n", aux->no->nom);
            aux = aux->succ;
        }

        if(aux != NULL){
            printf("%s\n", aux->no->nom);
        }
    }
}

void cd(char* chem, terminal *t){
    if(DEBUG) printf("DEBUG : ----> Appel cd\n");
    // Cas où le chemin est vide : revenir à la racine

    if(strcmp(chem, "") == 0){
        if(DEBUG) printf("DEBUG : ----> Cas où le chemin est vide\n");
        t->courant = t->courant->racine;
        return;
    }
    // Cas où le chemin est ".." : remonter d'un dossier

    if(strcmp(chem, "..") == 0){
        if(DEBUG) printf("DEBUG : ----> Cas où le chemin est ..\n");
        t->courant = t->courant->pere;
        return;
    }

    // Cas où le dossier est un fils direct du dossier courant
    if(isFils(t->courant, chem)){
        if(DEBUG) printf("DEBUG : ----> Cas où le chemin est un fils direct\n");
        liste_noeud *aux = t->courant->fils;
        while(aux->succ != NULL && strcmp(aux->no->nom,chem)!=0){
            aux = aux->succ;
        }
        if(strcmp(aux->no->nom,chem)==0 ){
            if(aux->no->est_dossier){
                t->courant = aux->no;   
            } else {
                perror("Le chemin ne mène pas à un dossier");
                exit(1);
            }
        }
        return;
    }
    
    // Cas où le chemin est plus complexe 

    t->courant = chercherNoeud(t, chem, true, false, false, false);
    return;
}

void pwd(terminal *t){

    noeud *aux = t->courant;
    char *chemin = "";

    do{
        char *tmp = malloc(sizeof(char) * (strlen(aux->nom) + strlen(chemin) + 2));
        strcpy(tmp, "/");
        strcat(tmp, aux->nom);
        strcat(tmp, chemin);
        chemin = tmp;
        free(tmp);
        aux = aux->pere;
    } while(aux->pere != aux);
    
    printf("chemin : %s\n", chemin);
}

//---- Fonctions auxiliaires ----//

terminal* creerTerminal(noeud *courant){
    terminal *t = malloc(sizeof(terminal));
    if(t == NULL){
        perror("Probleme d'allocation pour la création d'un terminal");
        exit(1);
    }
    t->courant = courant;
    return t;
}