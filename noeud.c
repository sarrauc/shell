#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>

#include "noeud.h"
#include "debug.h"


#include "terminal.h"

#define DEBUG_NOEUD 0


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

/**
 * @brief Copie un noeud et ses enfants
 * @param n Le noeud à copier
 * @param nouveau_nom Le nom du nouveau noeud, si NULL le nom du noeud copié est utilisé
*/
noeud * copyNoeud(noeud *n, char *nouveau_nom) {
    noeud *new_noeud = (noeud*)malloc(sizeof(noeud));
    new_noeud->est_dossier = n->est_dossier;
    strcpy(new_noeud->nom, nouveau_nom);

    new_noeud->pere = NULL; // Will be set later by the parent node
    new_noeud->racine = n->racine; // Assumes that the root node is not being copied
    new_noeud->fils = NULL;

    // Copy the children of the original node recursively
    liste_noeud *fils_courant = n->fils;

    while (fils_courant != NULL) {
        noeud *new_fils = copyNoeud(fils_courant->no, fils_courant->no->nom);
        ajoutFils(new_noeud, new_fils);
        fils_courant = fils_courant->succ;
    }

    return new_noeud;
}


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


/**
 * @brief Fonction qui supprime un fils d'un noeud
 * @param pere : le noeud père
 * @param fils : le noeud fils à supprimer
 * @param free_fils : true si on veut free le fils, false sinon
*/
void supprimerFils(noeud *pere, noeud *fils, bool free_fils){
    if(DEBUG_NOEUD) printf("DEBUG : ----> Appel supprimer fils : suppression du fils %s du père %s\n", fils->nom, pere->nom);
    liste_noeud *l = pere->fils;

    if(l->no == fils){
        if(free_fils) freeNoeud(l->no);
        pere->fils = l->succ;
        return;
    }
    while(l->succ != NULL){
        if(l->succ->no == fils){
            if(free_fils)freeNoeud(l->succ->no);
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

/**
 * @brief Fonction qui permet de chercher un fils dans la liste des fils d'un noeud
 * @param pere : le noeud pere
 * @param fils : le nom du fils à chercher
 * @return le noeud fils si il est trouvé, NULL sinon
 */
noeud* chercherFils(noeud *pere, char *fils) {
    liste_noeud *noeud_fils_courant = pere->fils;

    while (noeud_fils_courant != NULL) {
        
        if (strcmp(noeud_fils_courant->no->nom, fils) == 0) {
            if(DEBUG_NOEUD) printf("DEBUG : ----> Appel chercher fils : le fils %s a ete trouve\n", fils);
            return noeud_fils_courant->no;
        }
        noeud_fils_courant = noeud_fils_courant->succ;
    }

    if(DEBUG_NOEUD) printf("DEBUG : ----> Appel chercher fils : le fils %s n'a pas ete trouve\n", fils);

    return NULL;
}

