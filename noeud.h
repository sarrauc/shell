#ifndef NOEUD_H
#define NOEUD_H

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

void touch(char* nom, noeud *pere);
void mkdir(char* nom, noeud *pere);

//---- Fonctions auxilaires ----//

noeud* creerRacine();
noeud* creerNoeud(char* nom, noeud *pere, noeud *racine, bool est_dossier);
noeud* copyNoeud(noeud *noeud);
liste_noeud* copyListeNoeud(liste_noeud *l);

void ajoutFils(noeud *pere, noeud *fils);
void supprimerFils(noeud *pere, noeud *fils);

void freeNoeud(noeud *no);
void freeListeNoeud(liste_noeud *l);

bool verifNom(char* nom);
bool isFils(noeud *pere, char *fils);
bool isParent(noeud *parent, noeud *fils);


#endif