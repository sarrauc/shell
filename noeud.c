#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>

#include "noeud.h"
#include "debug.h"


#include "terminal.h"


//---- Fonctions principales ----//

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

noeud* copyNoeud(noeud *n){
    if(n==NULL){
        return NULL;
    }

    noeud *n_copy = malloc(sizeof(noeud));
    
    if(n_copy == NULL){
        perror("Probleme d'allocation pour la copie d'un noeud");
        exit(1);
    }
    
    n_copy->est_dossier = n->est_dossier;
    n_copy->pere = n->pere;
    n_copy->racine = n->racine;
    n_copy->fils = copyListeNoeud(n->fils);
    sprintf(n_copy->nom, "%s", n->nom);
    return n_copy;
}

liste_noeud* copyListeNoeud(liste_noeud *l){
    if(l == NULL){
        return NULL;
    }

    liste_noeud *l_copy = malloc(sizeof(liste_noeud));

    if(l_copy == NULL){
        perror("Probleme d'allocation pour la copie d'une liste de noeud");
        exit(1);
    }

    liste_noeud *aux = l_copy;

    while(aux->succ != NULL){
        aux->no = copyNoeud(l->no);
        aux->succ = malloc(sizeof(liste_noeud));
        aux = aux->succ;
        l = l->succ;
    }
    aux->no = copyNoeud(l->no);

    return l_copy;
}

void ajoutFils(noeud *pere, noeud *fils){
    if(DEBUG) {
        printf("DEBUG : ----> Appel ajoutFils\n");
        printf("DEBUG : ----> etat des fils de %s avant ajout :\n", pere->nom);
        ls(pere);
    }
    // Cas où le père n'a pas de fils

    if(pere->fils == NULL){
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
            return;
        }

        // Cas où le nouveau fils doit être placé ailleurs
        
        liste_noeud *l = pere->fils;
        while(l->succ != NULL && strcmp(fils->nom,l->succ->no->nom)>0 ){
            l = l->succ;
        }

        // Vérification si le nom est déjà pris
        if(l->succ != NULL && strcmp(fils->nom,l->succ->no->nom)==0){
            perror("Nom du fichier déjà pris");
            return;
        }
        
        if(l->succ == NULL){
            // Ajout en fin de liste
            l->succ = malloc(sizeof(liste_noeud));
            if(l->succ == NULL){
                perror("Probleme d'allocation");
                exit(1);
            }
            l->succ->no = fils;
            l->succ->succ = NULL;
        } else {
            // Trie les fils dans l'ordre alphabétique
            liste_noeud *tmp = l->succ;
            l->succ = malloc(sizeof(liste_noeud));
            if(l->succ == NULL){
                perror("Probleme d'allocation");
                exit(1);
            }
            l->succ->no = fils;
            l->succ->succ = tmp;
        }
        
    }
}

void supprimerFils(noeud *pere, noeud *fils){
    if(DEBUG) printf("DEBUG : ----> Appel supprimer fils : suppression du fils %s du père %s\n", fils->nom, pere->nom);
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
    if(no->fils != NULL){
        freeListeNoeud(no->fils);
    }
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
