#ifndef MAIN_H
#define MAIN_H

    bool isTxt(char* fichier);
    int comptCharLigne(int posCurseur, FILE* texte);
    char * getCommandeOuArgument(int taille, FILE* texte, int argOrCom);

#endif