#ifndef TERMINAL_H
#define TERMINAL_H

#include "noeud.h"

//---- Structures de données ----//

struct terminal{
    struct noeud * courant ;
};
typedef struct terminal terminal ;

//---- Fonctions Principales ----//

extern void ls(terminal *t);
extern void cd(char* chem, terminal *t);
extern void pwd(terminal *t);
extern void print(terminal *t);

//---- Fonctions auxiliaires ----//

extern terminal* creerTerminal(noeud *courant);
extern void printRecu(noeud* courant, int hauteur);
extern char* generateurEspace(int haut);


extern void printRecu(noeud* courant, int hauteur);
extern char* generateurEspace(int haut);

#endif