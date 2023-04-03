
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

void touch(char* nom);
void mkdir(char* nom);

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
