#ifndef ARBRE_H
#define ARBRE_H

#include "terminal.h"

//---- Fonctions Principales ----//

void rm(char* chem, terminal *t);
void cp(char* chem1, char* chem2, terminal *t);
void mv(char* chem1, char* chem2, terminal *t);

//---- Fonctions auxiliaires ----//

noeud* chercherNoeud(terminal *t, char *chem, bool is_cd, bool is_rm, bool dont_exist);
bool containsSlash(char *fils);

#endif