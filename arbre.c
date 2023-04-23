#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>

#include "arbre.h"
#include "noeud.h"
#include "debug.h"
#include "terminal.h"

//---- Fonctions principales ----//

void rm(char* chem, noeud *courant){
    if(DEBUG) printf("DEBUG : ----> Appel rm\n");
    chercherNoeud(courant,chem, false, true, false);
}

void cp(char* chem1, char* chem2, noeud *courant){
    if(DEBUG) printf("DEBUG : ----> Appel cp\n");

    noeud *SrcCopy = chercherNoeud(courant, chem1, false, false, false);
    if(DEBUG) printf("DEBUG : ----> valeur de SrcCopy : %s\n",SrcCopy->nom);

    noeud *PereDestCopy = chercherNoeud(courant, chem2, false, false, true);
    if(DEBUG) printf("DEBUG : ----> valeur de PereDestCopy : %s\n",PereDestCopy->nom);

    ajoutFils(PereDestCopy, copyNoeud(SrcCopy));
}

void mv(char* chem1, char* chem2, noeud *courant){
    if(DEBUG) printf("DEBUG : ----> Appel mv\n");

    noeud *SrcMv = chercherNoeud(courant, chem1, false, false, false);
    if(DEBUG) printf("DEBUG : ----> valeur de SrcMv : %s\n",SrcMv->nom);

    noeud *PereDestMv = chercherNoeud(courant, chem2, false, false, true);
    if(DEBUG) printf("DEBUG : ----> valeur de PereDestCopy : %s\n",PereDestMv->nom);

    supprimerFils(SrcMv->pere, SrcMv);
    ajoutFils(PereDestMv, SrcMv);
}



//---- Fonctions auxiliaires ----//

noeud* chercherNoeud(noeud *courant, char *chem, bool is_cd, bool is_rm, bool dont_exist){
    if(DEBUG) printf("DEBUG : ----> Appel chercherNoeud\n");

    if(is_cd + is_rm + dont_exist > 1){
        perror("Erreur : plusieurs booléens sont à true");
        exit(1);
    }

    char *chem2 = malloc(sizeof(char) * (strlen(chem) + 1));
    if (chem2 == NULL) {
        perror("Probleme d'allocation");
        exit(1);
    }

    strcpy(chem2, chem);
    if(DEBUG) printf("DEBUG : ----> valeur de chem2 après copie : %s\n",chem2);

    noeud *courant_aux = NULL;

    if(chem[0] == '/'){
        if(DEBUG) printf("DEBUG : ----> Recherche d'un noeud avec son chemin absolu\n");
        courant_aux = courant->racine;
    }
    if(chem[0] == '.' && chem[1] == '/'){
        if(DEBUG) printf("DEBUG : ----> Recherche d'un noeud avec son chemin relatif commençant par ./\n");
        courant_aux = courant;
        if (strlen(chem2) > 0) {
            memmove(chem2, chem2 + 1, strlen(chem2));
        }
        if(DEBUG) printf("DEBUG : ----> valeur du chemin après avoir retiré le . : %s\n",chem2);
    }
    if(courant_aux == NULL){
        if(DEBUG) printf("DEBUG : ----> Recherche d'un noeud avec son chemin relatif sans préfixe\n");
        char *temp = "/";
        strcat(temp,chem2);
        chem2=temp;
        courant_aux = courant;
    }
    
    while(chem2[0] == '/'){
        if(DEBUG) printf("DEBUG : ----> Entrée dans la boucle while\n");

        if (strlen(chem2) > 0) {
            memmove(chem2, chem2 + 1, strlen(chem2));
        }
        if(DEBUG) printf("DEBUG : ----> valeur du chemin après avoir retiré le premier / : %s\n",chem2);

        char *fils = malloc(sizeof(char) * (strlen(chem2) + 1));
        if (fils == NULL) {
            perror("Probleme d'allocation");
            exit(1);
        }

        size_t i = 0;
        for(;chem2[i] != '\0' && chem2[i] != '/'; i++){
            fils[i] = chem2[i];
        }
        fils[i] = '\0';
    
        if(DEBUG) printf("DEBUG : ----> Nom du fils en chemin absolu trouvé : %s\n", fils);

        if(isFils(courant_aux, fils)){
            cd(fils, &courant_aux);
            
            if(is_rm && (courant_aux == courant)){
                perror("Impossible de supprimer le dossier courant");
                exit(1);
            }
            
            if(DEBUG) printf("DEBUG : ----> pwd actuel : ");
            //if(DEBUG) pwd(courant_aux);
        } else {
            if(strcmp(fils, "..") == 0){
                if(DEBUG) printf("DEBUG : ----> Remontée vers le père\n");
                courant_aux = courant_aux->pere;
            } else {
                if(dont_exist && !containsSlash(fils)){
                    return courant_aux;
                } else {
                    perror("Le chemin n'existe pas");
                    exit(1);
                }
            }
        }
        if(DEBUG) printf("DEBUG : ----> Suite du code après avoir changé de fils\n");
        if(DEBUG) printf("DEBUG : ----> valeur de chem2 : %s\n",chem2);
        if(DEBUG) printf("DEBUG : ----> valeur de fils : %s\n",fils);
        memmove(chem2, chem2 + strlen(fils), strlen(chem2) - strlen(fils) + 1);
        free(fils);
    }
    noeud *trouve = courant_aux;
    free(chem2);
    if(is_rm){
        if(isParent(courant_aux, courant)){
            perror("Impossible de supprimer ce dossier car il contient le dossier courant");
            exit(1);
        }
        supprimerFils(courant_aux->pere, courant_aux);
        free(courant_aux);

        return NULL;
    }

    if(is_cd || dont_exist){
        free(courant_aux);
        return trouve;
    }
    perror("Erreur dans la fonction chercherNoeud_ChemAbsolu : aucun booléen n'est à true");
    exit(1);
}

bool containsSlash(char *fils){
    for(size_t i = 0; fils[i] != '\0'; i++){
        if(fils[i] == '/'){
            return true;
        }
    }
    return false;
}