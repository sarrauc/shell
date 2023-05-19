#ifndef NOEUD_H
#define NOEUD_H

#include <stdbool.h>

//---- Structures de données ----//

struct noeud {
    bool est_dossier ;
    char nom [100];
    struct noeud * pere ;
    struct noeud * racine ;
    struct liste_noeud * fils ;
};
typedef struct noeud noeud ;

struct liste_noeud {
    struct noeud * no ;
    struct liste_noeud * succ ;
};
typedef struct liste_noeud liste_noeud ;

//---- Fonctions Principales ----//

extern void touch(char* nom, noeud *pere);
extern void mkdir(char* nom, noeud *pere);

//---- Fonctions auxilaires ----//

extern noeud* creerRacine();
extern noeud* creerNoeud(char* nom, noeud *pere, noeud *racine, bool est_dossier);
extern noeud* copyNoeud(noeud *n, noeud *pere, char *nouveau_nom);
extern liste_noeud* copyListeNoeud(liste_noeud *l);

extern void ajoutFils(noeud *pere, noeud *fils);
extern void supprimerFils(noeud *pere, noeud *fils, bool free_fils);

extern void freeNoeud(noeud *no);
extern void freeListeNoeud(liste_noeud *l);

extern bool verifNom(char* nom);
extern bool isFils(noeud *pere, char *fils);
extern bool isParent(noeud *parent, noeud *fils);
extern noeud* chercherFils(noeud *pere, char *nom);


#endif