#ifndef TERMINAL_H
#define TERMINAL_H

#include "noeud.h"

//---- Structures de données ----//

struct terminal{
    struct noeud * courant ;
};
typedef struct terminal terminal ;

//---- Fonctions Principales ----//

void ls(terminal *t);
void cd(char* chem, terminal *t);
void pwd(terminal *t);
void print(noeud* courant);

//---- Fonctions auxiliaires ----//

terminal* creerTerminal(noeud *courant);
void printRecu(noeud* courant, int hauteur);
char* generateurEspace(int haut);


void printRecu(noeud* courant, int hauteur);
char* generateurEspace(int haut);

#endif