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

void mkdir(char* nom);
void touch(char* nom);

void rm(char* chem);
void cp(char* chem1, char* chem2);
void mv(char* chem1, char* chem2);

//---- Fonctions auxilaires ----//

noeud* creerRacine();
void ajoutFils(noeud *pere, noeud *fils);

bool verifNom(char* nom);
