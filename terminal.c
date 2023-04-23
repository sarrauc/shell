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

void cd(char* chem, noeud **adresse_courant){
    noeud *courant = *adresse_courant;

    if(DEBUG) printf("DEBUG : ----> Appel cd\n");
    if(DEBUG) printf("DEBUG : ----> Chemin : %s\n",chem);
    // Cas où le chemin est vide : revenir à la racine

    if(strcmp(chem, "") == 0){
        if(DEBUG) printf("DEBUG : ----> Cas où le chemin est vide\n");
        *adresse_courant = courant->racine;
        return;
    }
    // Cas où le chemin est ".." : remonter d'un dossier

    if(strcmp(chem, "..") == 0){
        if(DEBUG) printf("DEBUG : ----> Cas où le chemin est ..\n");
        *adresse_courant = courant->pere;
        return;
    }

    // Cas où le dossier est un fils direct du dossier courant
    if(isFils(courant, chem)){
        if(DEBUG) printf("DEBUG : ----> Cas où le chemin est un fils direct\n");
        liste_noeud *aux = courant->fils;
        
        if(DEBUG) printf("DEBUG : ----> aux->no->nom : %s\n", aux->no->nom);
        if(DEBUG) printf("DEBUG : ----> chem : %s\n", chem);

        while(aux->succ != NULL && strcmp(aux->no->nom,chem)!=0){
            //if(strcmp(aux->no->nom,chem)==0){
            //   break;
            //}
            aux = aux->succ;
        }
        if(strcmp(aux->no->nom,chem)==0 ){
            if(DEBUG) printf("DEBUG : ----> Marqueur\n");
            if(aux->no->est_dossier){
                printf("adresse courant : %s\n", (*adresse_courant)->nom);
                *adresse_courant = aux->no; 
                printf("adresse courant : %s\n", (*adresse_courant)->nom);  
            } else {
                perror("Le chemin ne mène pas à un dossier");
                exit(1);
            }
        }
        return;
    }
    
    // Cas où le chemin est plus complexe 
    *adresse_courant = chercherNoeud(courant, chem, true, false, false);
    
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

void print(noeud* courant){
    if(DEBUG) printf("DEBUG : ----> Appel à print\n");
    printRecu(courant->racine, 0);
}

//---- Fonctions auxiliaires ----//


void printRecu(noeud* courant, int hauteur){
    if(DEBUG) {
        printf("DEBUG : ----> Appel à printRecu\n");
        printf("DEBUG : ----> père du noeud traité : %s, Noeud traité : %s\n", courant->pere->nom, courant->nom);
    }
    char* espace = generateurEspace(hauteur);
    if(courant->nom == courant->racine->nom){
        printf("%s\n", courant->nom);
    }else{
        if(courant->est_dossier){
        printf("%s|_ @ %s \n", espace, courant->nom);
        }else{
            printf("%s|_%s \n", espace, courant->nom);
        }
    }
    if(courant->fils==NULL){
        return;
    }
    liste_noeud* fils = courant->fils;
    while(fils!= NULL){
        printRecu(fils->no, hauteur+2);
        fils = fils->succ;
    }
}

char* generateurEspace(int haut){
    if(DEBUG) printf("DEBUG : ----> Appel à générateur espace\n");
    char*result="";
    if(haut!=0){
        result = malloc(sizeof(char*)*haut);
    }
    if(result==NULL){
        perror("l'allocation de la memoire pour la répétition 'espaces n'a pas fonctionné");
        exit(1);
    }
    char* espace = " ";
    for (size_t i = 0; i < haut; ++i){
        strcpy(result+i,espace);
    }
    return result;
}