#ifndef TERMINAL_H
#define TERMINAL_H

#include "noeud.h"

//---- Fonctions Principales ----//

void ls(noeud *courant);
void cd(char* chem, noeud **courant);
void pwd(noeud *courant);
void print(noeud* courant);
//---- Fonctions auxiliaires ----//


void printRecu(noeud* courant, int hauteur);
char* generateurEspace(int haut);

#endif