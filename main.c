#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>

#include "noeud.h"
#include "terminal.h"
#include "arbre.h"
#include "main.h"
#include "debug.h"

//---- Main ----//

int main(int argc, char* argv[]){

    terminal *term = creerTerminal(creerRacine());

    // if(argc>1){
    //     perror("Un seul argument est attendu");
    // }
    // else{
    // if(!isTxt(argv[0])){
    //     perror("Le fichier n'est pas un .txt");
    // }
    // else{
        if(DEBUG) printf("DEBUG : ----> Début main\n");
        FILE *test = fopen(argv[1],"r");
        if(test==NULL){
            perror("Erreur lors de l'ouverture du fichier");
        }
        else{
            if(DEBUG) printf("DEBUG : ----> Ouverture fichier okay\n");
            // lecture des lignes du fichier 1 à 1 en lançant les bonnes fonctions
            char *ligneLue;
            do{
                if(DEBUG) printf("DEBUG : ----> entrée boucle while\n");
                // sauvegarde position pointeur
                int pos_pointeur = SEEK_CUR;
                if(DEBUG){
                    printf("DEBUG : ----> pos-pointeur = %d\n",pos_pointeur);
                } 
                // faire une fonction qui compte le nombre de char sur une ligne
                // remettre le pointeur à sa position initiale dans cette fonction
                int taille_ligne = comptCharLigne(pos_pointeur, test);
                if(DEBUG){
                    printf("DEBUG : ----> taille-ligne = %d\n",taille_ligne);
                    printf("DEBUG : ----> pos-pointeur après taille ligne = %d\n",pos_pointeur);
                } 
                // allouer espace de la taille de la fonction précédente
                ligneLue = malloc(taille_ligne*sizeof(char));
                ligneLue = fgets(ligneLue, taille_ligne, test);
                if(DEBUG){
                    printf("DEBUG : ----> ligneLue = %s\n",ligneLue);
                } 
                if(ligneLue != NULL){
                    if(DEBUG) printf("DEBUG : ----> début analyse ligne\n");
                    // while lecture de ligne pas égal à null lire une ligne
                    // aller jusqu'à espace en lisant commande
                    int prochaine_pos_pointeur = SEEK_CUR;
                    fseek(test,0,pos_pointeur);
                    char * commande = getCommandeOuArgument(taille_ligne, test, 0);
                    char * argument_1 = getCommandeOuArgument(taille_ligne, test, 0);
                    char * argument_2 = getCommandeOuArgument(taille_ligne,test,1);
                    // lancer la bonne commande avec bons arguments
                    if(strcmp(commande,"ls")==0){
                        if(DEBUG) printf("DEBUG : ----> lancement fonction ls\n");
                        ls(term);
                    }
                    else if(strcmp(commande,"cd")==0){
                        if(DEBUG) printf("DEBUG : ----> lancement fonction cd\n");
                        cd(argument_1,term);
                    }
                    else if(strcmp(commande,"pwd")==0){
                        if(DEBUG) printf("DEBUG : ----> lancement fonction pwd\n");
                        pwd(term);
                    }
                    else if(strcmp(commande,"mkdir")==0){
                        if(DEBUG) printf("DEBUG : ----> lancement fonction mkdir\n");
                        mkdir(argument_1, term->courant);
                    }
                    else if(strcmp(commande,"touch")==0){
                        if(DEBUG) printf("DEBUG : ----> lancement fonction touch\n");
                        touch(argument_1, term->courant);
                    }
                    else if(strcmp(commande,"rm")==0){
                        if(DEBUG) printf("DEBUG : ----> lancement fonction rm\n");
                        rm(argument_1, term);
                    }
                    else if(strcmp(commande,"cp")==0){
                        if(DEBUG) printf("DEBUG : ----> lancement fonction cp\n");
                        cp(argument_1,argument_2,term);
                    }
                    else if(strcmp(commande,"mv")==0){
                        if(DEBUG) printf("DEBUG : ----> lancement fonction mv\n");
                        mv(argument_1,argument_2,term);
                    }
                    else if(strcmp(commande,"print")==0){
                        if(DEBUG) printf("DEBUG : ----> lancement fonction print\n");
                        print(term);
                    }
                    else{
                        perror("Erreur lors de la détection de commande");
                    }
                    // remettre le pointeur début autre ligne
                    fseek(test,0,prochaine_pos_pointeur);
                }else{
                    if(DEBUG) printf("DEBUG : ----> ligne lue == NULL\n");
                    break;
                }
            }while(ligneLue!=NULL);
            if(DEBUG) printf("DEBUG : ----> sortie while\n");
            int close = fclose(test);
            if(close!=0){
                perror("Erreur lors de la fermeture du fichier");
            }
        }
    // }
    // }

    // ls(term);
    
    // mkdir("dossier1", term->courant);
    // touch("fichier2", term->courant);
    // touch("fichier3", term->courant);
   
    // cd("dossier1", term);
    // mkdir("dossier2", term->courant);

    // cd("", term);

    // cd("/dossier1/dossier2", term);

    // pwd(term);

    // cd("", term);

    // pwd(term);

    // //rm("/dossier1/dossier2", term);

    // cd("dossier1",term);
    // ls(term);

    // print(term);

    freeNoeud(term->courant);
    free(term);
    

}

bool isTxt(char* fichier){
    int i = 0;
    while(strcmp(&fichier[i], "n")!=0){
        if(strcmp(&fichier[i],".")==0){
            if(
                strcmp(&fichier[i+1],"t")==0
                && strcmp(&fichier[i+2],"x")==0
                && strcmp(&fichier[i+3],"t")==0
                && strcmp(&fichier[i+1],"\0")==0
            ){
                return true;
            }
            return false;
        }
        ++i;
    }
    return false;
}

int comptCharLigne(int posCurseur, FILE* texte){
    if(DEBUG){
        printf("DEBUG : ----> sortie main\n");
        printf("DEBUG : ----> Entrée comptCharLigne\n");
    }
    int compteur = 0;
    fseek(texte,0,posCurseur);
    int c = 0;
    while((c = fgetc(texte))!=EOF){
        if(c=='\n') break;
        ++compteur;
        if(DEBUG) printf("DEBUG : ----> lecture char %c, et compteur : %d \n", c,compteur);
    }
    fseek(texte,0,posCurseur);
    return compteur;
}

char * getCommandeOuArgument(int taille, FILE* texte, int argOrCom){
    char* result = malloc(taille);
    int i = 0;
    int c = 0;
    char* condition = "";
    if(argOrCom==0){
        condition = " ";
    }
    else{
        condition = "\n";
    }
    while((c=fgetc(texte) != EOF) || (strcmp((char)c,"\n")!=0)){
        if(strcmp((char)c," ")==0){
            break;
        }
        else{
            result[i] = c;
            ++i;
        }
    }
    memmove(result, result, i);
    return result;
}



