#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>

#include "arbre.h"
#include "noeud.h"
//#include "DEBUG_ARBRE.h"
#include "terminal.h"

#define DEBUG_ARBRE 0

//---- Fonctions principales ----//

void rm(char* chem, terminal *t){
    if(DEBUG_ARBRE) printf("DEBUG_ARBRE : ----> Appel rm\n");
    chercherNoeud(t,chem, false, true, false);
}

void cp(char* chem1, char* chem2, terminal *t){
    if(DEBUG_ARBRE) printf("DEBUG_ARBRE : ----> Appel cp\n");

    noeud *SrcCopy = chercherNoeud(t, chem1, false, false, false);
    if(DEBUG_ARBRE) printf("DEBUG_ARBRE : ----> valeur de SrcCopy : %s\n",SrcCopy->nom);

    noeud *PereDestCopy = chercherNoeud(t, chem2, false, false, true);
    if(DEBUG_ARBRE) printf("DEBUG_ARBRE : ----> valeur de PereDestCopy : %s\n",PereDestCopy->nom);

    //Récupérer le nouveau nom du dossier
    char *ptr = strrchr(chem2, '/');
    if(ptr != NULL) {
        ptr = ptr + 1;
    } else {
        perror("Nom non conforme");
        exit(1);
    }
    noeud *copy = copyNoeud(SrcCopy,ptr);

    ajoutFils(PereDestCopy, copy);
}

void mv(char* chem1, char* chem2, terminal *t){
    if(DEBUG_ARBRE) printf("DEBUG_ARBRE : ----> Appel mv\n");

    noeud *SrcMv = chercherNoeud(t, chem1, false, false, false);
    if(DEBUG_ARBRE) printf("DEBUG_ARBRE : ----> valeur de SrcMv : %s\n",SrcMv->nom);

    noeud *PereDestMv = chercherNoeud(t, chem2, false, false, true);
    if(DEBUG_ARBRE) printf("DEBUG_ARBRE : ----> valeur de PereDestCopy : %s\n",PereDestMv->nom);

    supprimerFils(SrcMv->pere, SrcMv);
    ajoutFils(PereDestMv, SrcMv);
}





//---- Fonctions auxiliaires ----//

/**
 * @brief fonction qui permet de chercher un noeud à partir de son chemin
 * @param t le terminal sur lequel on travaille
 * @param chem le chemin du noeud à chercher
 * @param is_cd si on chercher à changer de répertoire
 * @param is_rm si on cherche à supprimer un noeud
 * @param dont_exist si on cherche un noeud qui n'existe pas
 * @return noeud* si aucun des trois booleens n'est à true, on renvoie le noeud trouvé
 */
noeud* chercherNoeud(terminal *t, char *chem, bool is_cd, bool is_rm, bool dont_exist){
    if(DEBUG_ARBRE) printf("DEBUG_ARBRE : ----> Appel chercherNoeud\n");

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
    if(DEBUG_ARBRE) printf("DEBUG_ARBRE : ----> valeur de chem2 après copie : %s\n",chem2);

    terminal *t_aux = NULL;

    if(chem[0] == '/'){
        if(DEBUG_ARBRE) printf("DEBUG_ARBRE : ----> Recherche d'un noeud avec son chemin absolu\n");
        t_aux = creerTerminal(t->courant->racine);
    }
    if(chem[0] == '.' && chem[1] == '/'){
        if(DEBUG_ARBRE) printf("DEBUG_ARBRE : ----> Recherche d'un noeud avec son chemin relatif commençant par ./\n");
        t_aux = creerTerminal(t->courant);
        if (strlen(chem2) > 0) {
            memmove(chem2, chem2 + 1, strlen(chem2));
        }
        if(DEBUG_ARBRE) printf("DEBUG_ARBRE : ----> valeur du chemin après avoir retiré le . : %s\n",chem2);
    }
    if(t_aux == NULL){
        if(DEBUG_ARBRE) printf("DEBUG_ARBRE : ----> Recherche d'un noeud avec son chemin relatif sans préfixe\n");

        //  ADD / to the beginning of chem2 with
        char *chem2_aux = malloc(sizeof(char) * (strlen(chem2) + 2));

        if (chem2_aux == NULL) {
            perror("Probleme d'allocation");
            exit(1);
        }

        chem2_aux[0] = '/';
        strcpy(chem2_aux + 1, chem2);
        strcpy(chem2, chem2_aux);

        free(chem2_aux);


        if(DEBUG_ARBRE) printf("apres concatenation : %s\n",chem2);

        t_aux = creerTerminal(t->courant);
    }

    while(chem2[0] == '/'){

        if(DEBUG_ARBRE) printf("DEBUG_ARBRE : ----> Entrée dans la boucle while\n");

        if (strlen(chem2) > 0) {
            memmove(chem2, chem2 + 1, strlen(chem2));
        }
        if(DEBUG_ARBRE) printf("DEBUG_ARBRE : ----> valeur du chemin après avoir retiré le premier / : %s\n",chem2);

        char *fils = malloc(sizeof(char) * (strlen(chem2) + 1));

        if (fils == NULL) {
            perror("Probleme d'allocation");
            exit(1);
        }

        size_t i= 0;

        //answer:
        for(i=0; chem2[i] != '\0' && chem2[i] != '/'; i++){
            fils[i] = chem2[i];
        }

        fils[i] = '\0';
    
        if(DEBUG_ARBRE) printf("DEBUG_ARBRE : ----> Nom du fils en chemin absolu trouvé : %s\n", fils);

        if(isFils(t_aux->courant, fils)) {
            if(DEBUG_ARBRE) printf("DEBUG_ARBRE : ----> Déplacement dans le répertoire fils\n");
            cd(fils, t_aux);
            if(DEBUG_ARBRE) printf("DEBUG_ARBRE : ----> Sortie du déplacement\n");

            
            if(is_rm && t_aux->courant == t->courant){
                perror("Impossible de supprimer le fils courant");
                exit(1);
            }

        } else {
            if(strcmp(fils, "..") == 0){
                if(DEBUG_ARBRE) printf("DEBUG_ARBRE : ----> Remontée vers le père\n");
                t_aux->courant = t_aux->courant->pere;
            } else {
                if(dont_exist && !containsSlash(fils)){
                    return t_aux->courant;
                } else {
                    perror("Le chemin n'existe pas");
                    exit(1);
                }
            }
        }
        if(DEBUG_ARBRE) printf("DEBUG_ARBRE : ----> Suite du code après avoir changé de dossier\n");
        if(DEBUG_ARBRE) printf("DEBUG_ARBRE : ----> valeur de chem2 : %s\n",chem2);
        if(DEBUG_ARBRE) printf("DEBUG_ARBRE : ----> valeur de fils : %s\n",fils);
        memmove(chem2, chem2 + strlen(fils), strlen(chem2) - strlen(fils) + 1);
        free(fils);
    }
    noeud *trouve = t_aux->courant;
    free(chem2);
    if(is_rm){
        if(isParent(t_aux->courant, t->courant)){
            perror("Impossible de supprimer ce dossier car il contient le dossier courant");
            exit(1);
        }
        supprimerFils(t_aux->courant->pere, t_aux->courant);
        free(t_aux);

        return NULL;
    }

//    if(is_cd || dont_exist){
        free(t_aux);
        return trouve;
//    }

    //todo: reparer la logique de cette partie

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