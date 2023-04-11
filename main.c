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

    
    mkdir("dossier1", term->courant);
    touch("fichier2", term->courant);
    touch("fichier3", term->courant);

    pwd(term);
    cd("dossier1", term);
    pwd(term);

    cd("", term);

    pwd(term);

    freeNoeud(term->courant);
    free(term);
    

}



