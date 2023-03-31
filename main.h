//---- Structure de données ----//

struct noeud;
struct liste_noeud;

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

bool verifNom(char* nom);
