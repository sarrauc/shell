#ifndef ARBRE_H
#define ARBRE_H

#include "terminal.h"
#include "noeud.h"

//---- Fonctions Principales ----//

void rm(char* chem, noeud *courant);
void cp(char* chem1, char* chem2, noeud *courant);
void mv(char* chem1, char* chem2, noeud *courant);

//---- Fonctions auxiliaires ----//

noeud* chercherNoeud(noeud *courant, char *chem, bool is_cd, bool is_rm, bool is_cp, bool is_mv);

bool containsSlash(char *fils);

#endif