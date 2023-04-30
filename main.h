#ifndef MAIN_H
#define MAIN_H

    bool isTxt(char* fichier);
    int comptCharLigne(FILE* texte);
    void analyseLigne(char** result,char *ligneLue, int taille_ligne);

#endif