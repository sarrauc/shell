#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>

#include "terminal.h"
#include "noeud.h"
#include "debug.h"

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
        if(DEBUG) printf("DEBUG : ----> Cas où le chemin est relatif\n");
        liste_noeud *aux = t->courant->fils;
        while(aux->succ != NULL && strcmp(aux->no->nom,chem)!=0){
            aux = aux->succ;
        }
        if(strcmp(aux->no->nom,chem)==0 ){
            if(aux->no->est_dossier){
                t->courant = aux->no;   
            } else {
                perror("Le chemin n'est pas un dossier");
                exit(1);
            }
        }
        return;
    }
    
    // Cas où le chemin est absolu

    if(chem[0] == '/' ){
        if(DEBUG) printf("DEBUG : ----> Cas où le chemin est absolu\n");

        // Récupération du premier fils :
        char *premier_fils = malloc(sizeof(char) * (strlen(chem) + 1));
        if(premier_fils == NULL){
            perror("Probleme d'allocation");
            exit(1);
        }
        size_t i = 1;
        for(;chem[i] != '\0'; i++){
            premier_fils[i-1] = chem[i];
        }
        if(DEBUG) printf("DEBUG : ----> valeur de i à la fin de la boucle : %zu\n",i);
        premier_fils[i] = '\0';
    
        if(DEBUG) printf("DEBUG : ----> Nom du fils en chemin absolu trouvé : %s\n", premier_fils);

        if(isFils(t->racine, premier_fils)){
            //TODO
        }
        
        if(DEBUG) printf("DEBUG : ----> chemin entrée : %s\n",chem);
        perror("Le chemin n'existe pas");
        exit(1);
    }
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
