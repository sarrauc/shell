#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>

#include "arbre.h"
#include "noeud.h"
#include "terminal.h"

#define DEBUG_ARBRE 0

//---- Fonctions principales ----//

void rm(char* chem, terminal *t){
    if(DEBUG_ARBRE) printf("DEBUG_ARBRE : ----> Appel rm\n");
    noeud* aSupp = chercherNoeud(t,chem, false, true, false);
    if(DEBUG_ARBRE) printf("DEBUG_ARBRE : ----> avant suppfils\n");

    if(DEBUG_ARBRE) printf("DEBUG_ARBRE : ----> valeur de aSupp->nom : %s\n",aSupp->nom);
    if(DEBUG_ARBRE) printf("DEBUG_ARBRE : ----> valeur de aSupp->pere : %s\n",aSupp->pere->nom);

    supprimerFils(aSupp->pere, aSupp, true);
    if(DEBUG_ARBRE) printf("DEBUG_ARBRE : ----> apres suppfils\n");
}

void cp(char* source, char* dest, terminal *t){
    if(DEBUG_ARBRE) printf("DEBUG_ARBRE : ----> Appel cp\n");


    noeud *SrcCopy = chercherNoeud(t, source, false, false, false);
    if(DEBUG_ARBRE) printf("DEBUG_ARBRE : ----> valeur de SrcCopy : %s\n",SrcCopy->nom);

    
    noeud *PereDestCopy = chercherNoeud(t, dest, false, false, true);
    if(DEBUG_ARBRE) printf("DEBUG_ARBRE : ----> valeur de PereDestCopy : %s\n",PereDestCopy->nom);

    if(isParent(SrcCopy, PereDestCopy)){
        perror("Erreur : le chemin de destination ne doit pas être un sous-dossier du chemin source");
        exit(1);
    }

    char *nouveauNom;

    //if dest ne commence pas par un slash, newNom = dest
    if(dest[strlen(dest)-1] == '/'){
        perror("Erreur : le chemin de destination ne doit pas finir par un '/'");
        exit(1);
    } else if(dest[0] != '/' && !containsSlash(dest)) {
         nouveauNom = dest;
    } else {
         nouveauNom = strrchr(dest, '/');
        if(nouveauNom != NULL)
            nouveauNom = nouveauNom + 1;

    }

    if(DEBUG_ARBRE) printf("DEBUG_ARBRE : ----> valeur de nouveauNom : %s\n",nouveauNom);
    if(DEBUG_ARBRE) printf("DEBUG_ARBRE : ----> valeur de dest : %s\n",dest);

    noeud *copy = copyNoeud(SrcCopy, PereDestCopy, nouveauNom);

    if(DEBUG_ARBRE) printf("DEBUG_ARBRE : ----> valeur de PereDestCopy->nom : %s\n",PereDestCopy->nom);

    ajoutFils(PereDestCopy, copy);
}

void mv(char* chem1, char* chem2, terminal *t){
    if(DEBUG_ARBRE) printf("DEBUG_ARBRE : ----> Appel mv\n");

    noeud *SrcMv = chercherNoeud(t, chem1, false, false, false);
    if(DEBUG_ARBRE) printf("DEBUG_ARBRE : ----> valeur de SrcMv : %s\n",SrcMv->nom);

    noeud *PereDestMv = chercherNoeud(t, chem2, false, false, true);
    if(DEBUG_ARBRE) printf("DEBUG_ARBRE : ----> valeur de PereDestCopy : %s\n",PereDestMv->nom);

    supprimerFils(SrcMv->pere, SrcMv, false);
    SrcMv->pere = PereDestMv;
    ajoutFils(PereDestMv, SrcMv);
}





//---- Fonctions auxiliaires ----//

/**
 * @brief fonction qui permet de chercher un noeud à partir de son chemin
 * @param t le terminal sur lequel on travaille
 * @param chem le chemin du noeud à chercher
 * @param is_cd true si on chercher à changer de répertoire
 * @param is_rm true si on cherche à supprimer un noeud
 * @param dont_exist true si on cherche un noeud qui n'existe pas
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
        perror("Probleme d'allocation de chem2 dans chercherNoeud");
        exit(1);
    }
    strcpy(chem2, chem);
    if(DEBUG_ARBRE) printf("DEBUG_ARBRE : ----> valeur de chem2 après copie : %s\n",chem2);

    //Formatage de tous les chemins possibles pour qu'ils soient traités de la meme maniere par la fonction :
    terminal *t_aux = formatageCheminEtTerminal(chem2, t);

    if(DEBUG_ARBRE) printf("DEBUG_ARBRE : ----> valeur du noeud courant : %s\n",t_aux->courant->nom);

    while(chem2[0] == '/'){

        // RECUPERATION DU NOM DU DOSSIER DANS LEQUEL ON VEUT ALLER

        if(DEBUG_ARBRE) printf("DEBUG_ARBRE : ----> Entrée dans la boucle while\n");

        //Supprimer le premier slash pour récupérer le dossier dans lequel on veut aller
        if (strlen(chem2) > 0) {
            memmove(chem2, chem2 + 1, strlen(chem2));
        }
        if(DEBUG_ARBRE) printf("DEBUG_ARBRE : ----> valeur du chemin après avoir retiré le premier / : %s\n",chem2);

        char *fils = malloc(sizeof(char) * (strlen(chem2) + 1));
        if (fils == NULL) {
            perror("Probleme d'allocation");
            exit(1);
        }

        //Récupération du nom du fils = le dossier dans lequel on veut aller
        size_t i= 0;
        for(i=0; chem2[i] != '\0' && chem2[i] != '/'; i++){
            fils[i] = chem2[i];
        }
        fils[i] = '\0';
    
        if(DEBUG_ARBRE) printf("DEBUG_ARBRE : ----> Nom du fils trouvé : %s\n", fils);

        // CAS 1 : LE NOM TROUVE EST UN FILS DIRECT DU DOSSIER COURANT

        if(isFils(t_aux->courant, fils)) {
            //Si le fils est le fils du dossier courant, on se déplace dans ce dossier
            if(DEBUG_ARBRE) printf("DEBUG_ARBRE : ----> Déplacement dans le répertoire fils\n");
            noeud *noeud_fils = chercherFils(t_aux->courant, fils);
            if(noeud_fils->est_dossier){
                cd(fils, t_aux);
            } else {
                // Si le fils est un fichier ET est le dernier élément du chemin, on renvoie le noeud
                if(!containsSlash(fils)){
                    return noeud_fils;
                } else {
                    perror("Le chemin n'est pas valide");
                    exit(1);
                }
            }
            if(DEBUG_ARBRE) printf("DEBUG_ARBRE : ----> Sortie du déplacement\n");

            //Vérification que nous n'allons pas supprimer le dossier courant
            if(is_rm && t_aux->courant == t->courant){
                perror("Impossible de supprimer le fils courant");
                exit(1);
            }

        // CAS 2 : LE NOM TROUVE EST ..

        } else {
            if(strcmp(fils, "..") == 0){
                //Si le fils est .., on remonte dans le dossier père
                if(DEBUG_ARBRE) printf("DEBUG_ARBRE : ----> Remontée vers le père\n");
                t_aux->courant = t_aux->courant->pere;
            } else {
                if(dont_exist && !containsSlash(chem2+strlen(fils))){
                    //Si on cherche un noeud qui n'existe pas, on retourne son père pour pouvoir ensuite le créer
                    return t_aux->courant;
                } else {
                    //Sinon, erreur :
                    perror("Le chemin n'existe pas");
                    exit(1);
                }
            }
        }
        //Suite : on passe au fils suivant s'il y en a un
        if(DEBUG_ARBRE) printf("DEBUG_ARBRE : ----> Suite du code après avoir changé de dossier\n");
        if(DEBUG_ARBRE) printf("DEBUG_ARBRE : ----> valeur de fils : %s\n",fils);
        if(DEBUG_ARBRE) printf("DEBUG_ARBRE : ----> valeur de fils (noeud) : %s\n",t_aux->courant->nom);
        if(DEBUG_ARBRE) printf("DEBUG_ARBRE : ----> valeur du pere de fils : %s\n",t_aux->courant->pere->nom);
        memmove(chem2, chem2 + strlen(fils), strlen(chem2) - strlen(fils) + 1);
        
        free(fils);
    }
    // La terminaison dépend en fonction du boolean passé en paramètre
    noeud *trouve = t_aux->courant;
    free(chem2);
    if(is_rm){
        // Si rm est à true, on supprime le noeud trouvé en vérifiant qu'il ne contient pas le dossier courant ou l'un de ses parents
        if(isParent(t_aux->courant, t->courant)){
            perror("Impossible de supprimer ce dossier car il contient le dossier courant");
            exit(1);
        }
    }
    free(t_aux);
    return trouve;
}



/**
 * @brief Formatage de tous les chemins possibles et initialisation du terminal auxiliaire
 * @param chem2 : chemin à formater
 * @param t : terminal courant
 * @return terminal auxiliaire dont le noeud courant est initialisé en fonction du chemin
*/
terminal* formatageCheminEtTerminal(char *chem2, terminal *t){
    
    terminal *t_aux = NULL;
    
    //Chemins absolus commençants par un /
    if(chem2[0] == '/'){
        if(DEBUG_ARBRE) printf("DEBUG_ARBRE : ----> Recherche d'un noeud avec son chemin absolu\n");
        t_aux = creerTerminal(t->courant->racine);
    }

    //Chemins relatifs commençants par un ./
    if(chem2[0] == '.' && chem2[1] == '/'){
        if(DEBUG_ARBRE) printf("DEBUG_ARBRE : ----> Recherche d'un noeud avec son chemin relatif commençant par ./\n");
        t_aux = creerTerminal(t->courant);
        if (strlen(chem2) > 0) {
            memmove(chem2, chem2 + 1, strlen(chem2));
        }
        if(DEBUG_ARBRE) printf("DEBUG_ARBRE : ----> valeur du chemin après avoir retiré le . : %s\n",chem2);
    }

    //Chemins sans préfixes
    if(t_aux == NULL){
        if(DEBUG_ARBRE) printf("DEBUG_ARBRE : ----> Recherche d'un noeud avec son chemin relatif sans préfixe\n");

        char *chem2_aux = malloc(sizeof(char) * (strlen(chem2) + 2));

        if (chem2_aux == NULL) {
            perror("Probleme d'allocation");
            exit(1);
        }

        chem2_aux[0] = '/';
        strcpy(chem2_aux + 1, chem2);
        strcpy(chem2, chem2_aux);

        free(chem2_aux);


        if(DEBUG_ARBRE) printf("DEBUG_ARBRE : ----> apres concatenation : %s\n",chem2);

        t_aux = creerTerminal(t->courant);
    }
    return t_aux;
}



bool containsSlash(char *fils){
    for(size_t i = 0; fils[i] != '\0'; i++){
        if(fils[i] == '/'){
            return true;
        }
    }
    return false;
}