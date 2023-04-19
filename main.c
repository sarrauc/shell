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

    terminal *term = creerTerminal(creerRacine());

    ls(term);
    
    mkdir("dossier1", term->courant);
    touch("fichier2", term->courant);
    touch("fichier3", term->courant);
   
    cd("dossier1", term);
    mkdir("dossier2", term->courant);

    cd("", term);

    cd("/dossier1/dossier2", term);

    // pwd(term);

    cd("", term);

    // pwd(term);

    print(term->courant);

    rm("/dossier1/dossier2", term);

    cd("dossier1",term);
    ls(term);

    freeNoeud(term->courant);
    free(term);
    

}



