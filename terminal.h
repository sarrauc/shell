#ifndef TERMINAL_H
#define TERMINAL_H

//---- Structures de données ----//

struct terminal{
    struct noeud * courant ;
    struct noeud * racine ;
};
typedef struct terminal terminal ;

//---- Fonctions Principales ----//

void ls(terminal *t);
void cd(char* chem, terminal *t);
void pwd(terminal *t);


#endif