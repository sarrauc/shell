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

    noeud *courant = creerRacine();

    ls(courant);
    
    mkdir("dossier1", courant);
    touch("fichier2", courant);
    touch("fichier3", courant);
    
    cd("dossier1", &courant);
    printf("MAIN : Courant : %s\n", courant->nom);
    pwd(courant);
    mkdir("dossier2", courant);

    cd("", &courant);

    cd("/dossier1/dossier2", &courant);

    pwd(courant);

    // rm("/dossier1", courant);


    //print(courant);

    freeNoeud(courant->racine);
    

}



