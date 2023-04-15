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

    if(chem[0] == '/'){
        cd("", t);
        if(DEBUG) printf("DEBUG : ----> Cas où le chemin est absolu\n");
        char *chem2 = malloc(sizeof(char) * (strlen(chem) + 1));
        if (chem2 == NULL) {
            perror("Probleme d'allocation");
            exit(1);
        }
        strcpy(chem2, chem);
        if(DEBUG) printf("DEBUG : ----> valeur de chem2 après copie : %s\n",chem2);
        
        while(chem2[0] == '/'){
            
            if (strlen(chem2) > 0) {
                memmove(chem2, chem2 + 1, strlen(chem2));
            }
            if(DEBUG) printf("DEBUG : ----> valeur du chemin après avoir retiré le premier / : %s\n",chem2);
            char *dossier = malloc(sizeof(char) * (strlen(chem2) + 1));
            if (dossier == NULL) {
                perror("Probleme d'allocation");
                exit(1);
            }

            size_t i = 0;
            for(;chem2[i] != '\0' && chem2[i] != '/'; i++){
                dossier[i] = chem2[i];
            }
            dossier[i] = '\0';
    
            if(DEBUG) printf("DEBUG : ----> Nom du fils en chemin absolu trouvé : %s\n", dossier);

            if(isFils(t->courant, dossier)){
                cd(dossier, t);
                if(DEBUG) printf("DEBUG : ----> pwd actuel : ");
                pwd(t);
            } else {
                perror("Le chemin n'existe pas");
                exit(1);
            }
            if(DEBUG) printf("DEBUG : ----> Suite du code après avoir changé de dossier\n");
            memmove(chem2, chem2 + strlen(dossier), strlen(chem2) - strlen(dossier) + 1);
            free(dossier);
            
        }
        free(chem2);
        return;
    }
    
    if(DEBUG) printf("DEBUG : ----> chemin entrée : %s\n",chem);
        perror("Le chemin n'existe pas");
        exit(1);
    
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
