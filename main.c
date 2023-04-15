#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>

#include "noeud.h"
#include "terminal.h"
#include "arbre.h"

//---- Main ----//

int main(){

    terminal * term = malloc(sizeof(terminal));
    term->courant = creerRacine();
    term->racine = term->courant;

    
    mkdir("dossier1", term->courant);
    touch("fichier2", term->courant);
    touch("fichier3", term->courant);
   
    cd("dossier1", term);
    mkdir("dossier2", term->courant);

    cd("dossier2", term);

    cd("/dossier1", term);

    pwd(term);

    freeNoeud(term->courant);
    free(term);
    

}



