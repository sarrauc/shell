
//---- Structure de données ----//

struct noeud;
struct liste_noeud;

//---- Redéfinitions ----//

typedef struct noeud noeud ;
typedef struct liste_noeud liste_noeud ;

//---- Fonctions Principales ----//

void ls();
void cd(char* chem);
void pwd();

void mkdir(char* newNom);
void touch(char* newNom);

void rm(char* chem);
void cp(char* chem1, char* chem2);
void mv(char* chem1, char* chem2);

//---- Fonctions auxilaires ----//

noeud* creerRacine();
void ajoutFils(noeud *pere, noeud *fils);

void freeNoeud(noeud *no);
void freeListeNoeud(liste_noeud *l);

bool verifNom(char* nom);
