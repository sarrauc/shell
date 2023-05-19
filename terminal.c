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
        // printf("ls(%s) : \n", t->courant->nom);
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
    if(DEBUG) printf("DEBUG : ----> Chemin : %s\n",chem);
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
            //if(strcmp(aux->no->nom,chem)==0){
            //   break;
            //}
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

    t->courant = chercherNoeud(t, chem, true, false, false);
    return;
}

void pwd(terminal *t){
    printf("entée dans print");

    noeud *aux = t->courant;
    char *chemin = "";

    do{
        char *tmp = malloc(sizeof(char) * (strlen(aux->nom) + strlen(chemin) + 2));
        strcpy(tmp, "/");
        printf("tmp après / :%s", tmp);
        strcat(tmp, aux->nom);
        printf("tmp nom aux :%s", tmp);
        strcat(tmp, chemin);
        printf("tmp chemin :%s", tmp);
        chemin = tmp;
        printf("chemin  :%s", chemin);
        free(tmp);
        aux = aux->pere;
    } while(aux->pere != aux);
    
    printf("chemin : %s\n", chemin);
}

void print(terminal *t){
    if(DEBUG) printf("DEBUG : ----> Appel à print\n");
    printRecu(t->courant->racine, 0);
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

void printRecu(noeud* courant, int hauteur){
    if(DEBUG) printf("DEBUG : ----> Appel à printRecu\n");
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
