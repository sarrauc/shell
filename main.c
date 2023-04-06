#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>
#include "main.h"

//---- Main ----//

int main(){

    terminal * term = malloc(sizeof(terminal));
    term->courant = creerRacine();


    
    mkdir("zzz", term->courant);
    touch("fichier2", term->courant);
    touch("fichier3", term->courant);
    touch("aaaa", term->courant);
    touch("bbb", term->courant);
    touch("zzz", term->courant);
    
    ls(term);
    pwd(term);

    term->courant = term->courant->fils->no;
    mkdir("dossier2", term->courant);
    pwd(term);

    term->courant = term->courant->fils->no;
    pwd(term);
    
    freeNoeud(term->courant);
    free(term);
    

}

//---- Fonctions principales ----//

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

void touch(char* nom, noeud *pere){
    // Vérification de la conformité du nom
    if(!verifNom(nom)){
        return;
    }

    // Création du noeud
    noeud* n = creerNoeud(nom, pere, pere->racine, false);
    
    // Ajout du noeud à la liste des fils du dossier courant
    ajoutFils(pere, n);
}

void mkdir(char* nom, noeud *pere){
    // Vérification de la conformité du nom
    if(!verifNom(nom)){
        return;
    }

    // Création du noeud
    noeud* n = creerNoeud(nom, pere, pere->racine, true);
    
    // Ajout du noeud à la liste des fils du dossier courant
    ajoutFils(pere, n);
}

//---- Fonctions  auxiliaires ----//

noeud* creerRacine(){
    noeud *n = malloc(sizeof(noeud));

    if(n == NULL){
        perror("Probleme d'allocation");
        exit(1);
    }

    n->est_dossier = true;
    n->nom = malloc(sizeof(char) * (strlen("root") + 1));
    strcpy(n->nom, "root");
    n->pere = n;
    n->racine = n;
    n->fils = NULL;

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
    n->nom = malloc(sizeof(char) * (strlen(nom) + 1));
    strcpy(n->nom, nom);
    
    return n;
}

void ajoutFils(noeud *pere, noeud *fils){
    if(pere->fils == NULL){
        pere->fils = malloc(sizeof(liste_noeud));
        pere->fils->no = fils;
        pere->fils->succ = NULL;
    } else {
        // Cas où le nouveau fils doit êtres placé en tête
        if(strcmp(fils->nom,pere->fils->no->nom)<0){
            liste_noeud *tmp = pere->fils;
            pere->fils = malloc(sizeof(liste_noeud));
            pere->fils->no = fils;
            pere->fils->succ = tmp;
            return;
        }
        liste_noeud *l = pere->fils;
        while(l->succ != NULL && strcmp(fils->nom,l->succ->no->nom)>0 ){
            l = l->succ;
        }
        if(strcmp(fils->nom,l->succ->no->nom)==0){
            // Le nom du fichier existe déjà
            perror("Nom du fichier déjà pris");
            return;
        }
        if(l->succ == NULL){
            // Ajout en fin de liste
            l->succ = malloc(sizeof(liste_noeud));
            l->succ->no = fils;
            l->succ->succ = NULL;
        } else {
            // Trie les fils dans l'ordre alphabétique
            liste_noeud *tmp = l->succ;
            l->succ = malloc(sizeof(liste_noeud));
            l->succ->no = fils;
            l->succ->succ = tmp;
        }
        
    }
}

void freeNoeud(noeud *no){
    if(no->fils != NULL){
        freeListeNoeud(no->fils);
    }
    free(no->nom);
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


