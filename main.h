
//---- Structures de données ----//

struct noeud {
    bool est_dossier ;
    char *nom ;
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

struct terminal{
    struct noeud * courant ;
};
typedef struct terminal terminal ;


//---- Fonctions Principales ----//

void ls(terminal *t);
void cd(char* chem, terminal *t);
void pwd(terminal *t);

void touch(char* nom, noeud *pere);
void mkdir(char* nom, noeud *pere);

void rm(char* chem);
void cp(char* chem1, char* chem2);
void mv(char* chem1, char* chem2);

//---- Fonctions auxilaires ----//

noeud* creerRacine();
noeud* creerNoeud(char* nom, noeud *pere, noeud *racine, bool est_dossier);
void ajoutFils(noeud *pere, noeud *fils);

void freeNoeud(noeud *no);
void freeListeNoeud(liste_noeud *l);

bool verifNom(char* nom);
