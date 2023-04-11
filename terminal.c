#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>

#include "terminal.h"
#include "noeud.h"

///---- Fonctions principales ----//

void ls(terminal *t){

    liste_noeud *aux = t->courant->fils;
    
    while(aux->succ != NULL){
        printf("%s\n", aux->no->nom);
        aux = aux->succ;
    }

    if(aux != NULL){
        printf("%s\n", aux->no->nom);
    }
}

// A mettre dans readme : Chemins absolus uniquement
void cd(char* chem, terminal *t){
    // Cas où le chemin est vide : revenir à la racine

    if(strcmp(chem, "") == 0){
        t->courant = t->courant->racine;
        return;
    }
    // Cas où le chemin est ".." : remonter d'un dossier

    if(strcmp(chem, "..") == 0){
        t->courant = t->courant->pere;
        return;
    }

    // Cas où le dossier est un fils direct du dossier courant
    if(*chem != '/'){
        //TODO : vérif que le fils existe bien
        liste_noeud *aux = t->courant->fils;
        while(aux->succ != NULL && strcmp(aux->no->nom,chem)!=0){
            aux = aux->succ;
        }
        if(strcmp(aux->no->nom,chem)==0 && aux->no->est_dossier){
            t->courant = aux->no;
        }
        return;
    }
    
    // Cas où le chemin est absolu : aller au chemin
    //TODO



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
