#ifndef ARBRE_H
#define ARBRE_H

#include "terminal.h"

//---- Fonctions Principales ----//

extern void rm(char* chem, terminal *t);
extern void cp(char* chem1, char* chem2, terminal *t);
extern void mv(char* chem1, char* chem2, terminal *t);

//---- Fonctions auxiliaires ----//

extern noeud* chercherNoeud(terminal *t, char *chem, bool is_cd, bool is_rm, bool dont_exist);
extern terminal* formatageCheminEtTerminal(char *chem2, terminal *t);
extern bool containsSlash(char *fils);

#endif