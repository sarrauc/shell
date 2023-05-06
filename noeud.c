#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>

#include "noeud.h"
#include "debug.h"


#include "terminal.h"

#define DEBUG_NOEUD 1


//---- Fonctions principales ----//

void touch(char* nom, noeud *pere){
    // Vérification de la conformité du nom
    if(!verifNom(nom)){
        perror("Nom de fichier invalide\n");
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
        perror("Nom de dossier invalide\n");
        return;
    }

    // Création du noeud
    noeud* n = creerNoeud(nom, pere, pere->racine, true);

    // Ajout du noeud à la liste des fils du dossier courant
    ajoutFils(pere, n);
}

//---- Fonctions  auxiliaires ----//

noeud* creerRacine(){
    // Création du noeud
    noeud *n = malloc(sizeof(noeud));

    //blindage
    if(n == NULL){
        perror("Probleme d'allocation");
        exit(1);
    }

    // Initialisation du noeud
    n->est_dossier = true;
    sprintf(n->nom, "root");
    n->pere = n;
    n->racine = n;
    n->fils = NULL;

    return n;
}

noeud* creerNoeud(char* nom, noeud *pere, noeud *racine, bool est_dossier){

    noeud *n = malloc(sizeof(noeud));
    
    if(n == NULL){
        perror("Probleme d'allocation pour la création d'un noeud");
        exit(1);
    }
    
    n->est_dossier = est_dossier;
    n->pere = pere;
    n->racine = racine;
    n->fils = NULL;
    sprintf(n->nom, "%s", nom);
    return n;
}

//make a function to copy a knot (and its sons) and return the copy
noeud * copyNoeud(noeud *n, char *nouveau_nom) {
    // Create a new node with the same attributes as the original node
    noeud *new_node = (noeud*)malloc(sizeof(noeud));
    new_node->est_dossier = n->est_dossier;
    strcpy(new_node->nom, nouveau_nom);
    new_node->pere = NULL; // Will be set later by the parent node
    new_node->racine = n->racine; // Assumes that the root node is not being copied
    new_node->fils = NULL;

    // Copy the children of the original node recursively
    liste_noeud *curr_child = n->fils;

    while (curr_child != NULL) {
        noeud *new_child = copyNoeud(curr_child->no, curr_child->no->nom);
        ajoutFils(new_node, new_child);
        curr_child = curr_child->succ;
    }

    return new_node;
}

//
//noeud* copyNoeud(noeud *n, char *nom){
//    if(DEBUG_NOEUD) printf("dans copyNoeud\n");
//
//    if(n==NULL){
//        return NULL;
//    }
//
//    noeud *n_copy = malloc(sizeof(noeud));
//
//    if(n_copy == NULL){
//        perror("Probleme d'allocation pour la copie d'un noeud");
//        exit(1);
//    }
//
//    n_copy->est_dossier = n->est_dossier;
//    n_copy->pere = n->pere;
//    n_copy->racine = n->racine;
//    //print son
//
//    if(DEBUG_NOEUD) printf("avant copyListeNoeud\n");
//    n_copy->fils = copyListeNoeud(n->fils);
//    if(DEBUG_NOEUD) printf("apres copyListeNoeud\n");
//    if(nom != NULL){
//        sprintf(n_copy->nom, "%s", nom);
//    } else {
//        sprintf(n_copy->nom, "%s", n->nom);
//    }
//
//    if(DEBUG_NOEUD) printf("n->nom: %s\n", n->nom);
//    if(DEBUG_NOEUD) printf("n_copy->nom: %s\n", n_copy->nom);
//    if(DEBUG_NOEUD) printf("n->fils: %s\n", n->fils->no->nom);
//
//    return n_copy;
//}
//
//liste_noeud* copyListeNoeud(liste_noeud *l) {
//    if (l == NULL) {
//        return NULL;
//    }
//
//    liste_noeud *l_copy = malloc(sizeof(liste_noeud));
//
//    if (l_copy == NULL) {
//        perror("Probleme d'allocation pour la copie d'une liste de noeud");
//        exit(1);
//    }
//
//
//
//    // Initialise la liste de nœuds nouvellement créée
//    l_copy->no = copyNoeud(l->no, NULL);
//    l_copy->succ = NULL;
//
//    if(DEBUG_NOEUD) printf("l->no->nom: %s\n", l->no->nom);
//
//    liste_noeud *aux = l_copy;
//
//    while (l->succ != NULL) {
//        // Crée une nouvelle liste de nœuds pour stocker la copie du nœud
//        liste_noeud *new_node = malloc(sizeof(liste_noeud));
//        if (new_node == NULL) {
//            perror("Probleme d'allocation pour la copie d'une liste de noeud");
//            exit(1);
//        }
//
//        // Copie le nœud et le stocke dans le nouveau nœud de la liste
//        new_node->no = copyNoeud(l->no, NULL);
//        new_node->succ = NULL;
//
//        // Met à jour la liste de nœuds pour pointer vers le nouveau nœud
//        aux->succ = new_node;
//        aux = aux->succ;
//
//        // Passe au nœud suivant dans la liste d'origine
//        l = l->succ;
//    }
//
//    return l_copy;
//}


//fixme: à tester
void ajoutFils(noeud *pere, noeud *fils){
    // Cas où le père n'a pas de fils
    if(pere->fils == NULL) {
        pere->fils = malloc(sizeof(liste_noeud));
        pere->fils->no = fils;
        pere->fils->succ = NULL;
    } else {
        // Cas où le nouveau fils doit être placé en tête
        if(strcmp(fils->nom,pere->fils->no->nom)<0){
            liste_noeud *tmp = pere->fils;
            pere->fils = malloc(sizeof(liste_noeud));
            pere->fils->no = fils;
            pere->fils->succ = tmp;
        } else {
            // Cas où le nouveau fils doit être placé ailleurs
            liste_noeud *l = pere->fils;
            while (l->succ != NULL && strcmp(fils->nom, l->succ->no->nom) > 0) {
                l = l->succ;
            }

            // Vérification si le nom est déjà pris
            if (l->succ != NULL && strcmp(fils->nom, l->succ->no->nom) == 0) {
                perror("Nom du fichier déjà pris");
            } else {

                if (l->succ == NULL) {
                    // Ajout en fin de liste
                    l->succ = malloc(sizeof(liste_noeud));
                    if (l->succ == NULL) {
                        perror("Probleme d'allocation");
                        exit(1);
                    }
                    l->succ->no = fils;
                    l->succ->succ = NULL;
                } else {
                    // Trie les fils dans l'ordre alphabétique
                    liste_noeud *tmp = l->succ;
                    l->succ = malloc(sizeof(liste_noeud));
                    if (l->succ == NULL) {
                        perror("Probleme d'allocation");
                        exit(1);
                    }
                    l->succ->no = fils;
                    l->succ->succ = tmp;
                }
            }
        }
    }
}

void supprimerFils(noeud *pere, noeud *fils){
    if(DEBUG_NOEUD) printf("DEBUG : ----> Appel supprimer fils : suppression du fils %s du père %s\n", fils->nom, pere->nom);
    liste_noeud *l = pere->fils;

    if(l->no == fils){
        freeNoeud(l->no);
        pere->fils = l->succ;
        return;
    }
    while(l->succ != NULL){
        if(l->succ->no == fils){
            freeNoeud(l->succ->no);
            l->succ = l->succ->succ;
            return;
        }
        l = l->succ;
    }
    perror("Le fils n'a pas été trouvé");
}

void freeNoeud(noeud *no){
    if(DEBUG_NOEUD) printf("DEBUG : ----> Appel free noeud : suppression du noeud %s\n", no->nom);
    if(no == NULL) return;
    if(no->fils != NULL){
        freeListeNoeud(no->fils);
    }
    free(no);
}

void freeListeNoeud(liste_noeud *l){
    if(DEBUG_NOEUD) printf("DEBUG : ----> Appel free liste noeud : suppression de la liste de noeud %s\n",l->no->nom);
    if(l == NULL) return;
    if(l->succ != NULL){
        freeListeNoeud(l->succ);
    }
    if(l->no != NULL) freeNoeud(l->no);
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

bool isFils(noeud *pere, char *fils){
    liste_noeud *aux = pere->fils;
    while(aux != NULL){
        if(strcmp(aux->no->nom,fils) == 0){
            return true;
        }
        aux = aux->succ;
    }
    return false;
}

bool isParent(noeud *parent, noeud *fils){
    noeud *aux = fils;
    while(aux != fils->racine){
        if(aux == parent){
            return true;
        }
        aux = aux->pere;
    }
    return false;
}

noeud* chercherFils(noeud *pere, char *fils) {
    // Iterate through the children of the parent node
    liste_noeud *curr_child_node = pere->fils;

    while (curr_child_node != NULL) {
        // If the name of the child node matches the given name, return the child node
        if (strcmp(curr_child_node->no->nom, fils) == 0) {
            if(DEBUG_NOEUD) printf("DEBUG : ----> Appel chercher fils : le fils %s a ete trouve\n", fils);
            return curr_child_node->no;
        }
        curr_child_node = curr_child_node->succ;
    }

    if(DEBUG_NOEUD) printf("DEBUG : ----> Appel chercher fils : le fils %s n'a pas ete trouve\n", fils);

    // If no matching child node is found, return NULL
    return NULL;
}

