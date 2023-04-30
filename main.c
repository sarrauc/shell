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

    char* ls = "ls";
    char* cd = "cd";
    char* mkdir = "mkdir";

    char** commandes = {ls, cd, mkdir};

    // if(argc>1){
    //     perror("Un seul argument est attendu");
    // }
    // else{
    // if(!isTxt(argv[0])){
    //     perror("Le fichier n'est pas un .txt");
    // }
    // else{
        if(DEBUG) printf("DEBUG : ----> Début main\n");
        //FILE *test = fopen(argv[1],"r");
        FILE *test = fopen("test.txt","r");
        if(test==NULL){
            perror("Erreur lors de l'ouverture du fichier");
        }
        else{
            if(DEBUG) printf("DEBUG : ----> Ouverture fichier okay\n");
            // lecture des lignes du fichier 1 à 1 en lançant les bonnes fonctions
            char *ligneLue;
            do{
                if(DEBUG) printf("DEBUG : ----> entrée boucle while\n");
                // faire une fonction qui compte le nombre de char sur une ligne
                // remettre le pointeur à sa position initiale dans cette fonction
                int taille_ligne = comptCharLigne(test);
                if(DEBUG){
                    printf("DEBUG : ----> taille-ligne = %d\n",taille_ligne);
                } 
                // allouer espace de la taille de la fonction précédente
                ligneLue = malloc(taille_ligne*sizeof(char));
                if(ligneLue==NULL){
                    perror("Problème d'allocation dans main pour ligneLue\n");
                    exit(1);
                }
                fseek(test,-taille_ligne,SEEK_CUR);
                ligneLue = fgets(ligneLue, taille_ligne, test);
                if(DEBUG){
                    printf("DEBUG : ----> ligneLue = %s\n",ligneLue);
                } 
                if(ligneLue != NULL){
                    if(DEBUG) printf("DEBUG : ----> début analyse ligne\n");
                    // while lecture de ligne pas égal à null lire une ligne
                    // lire ligne lue, repérer la commande et les arguments et renovyer sous forme de tableau de tableau de char
                    char** result = malloc(10*sizeof(char*));
                    analyseLigne(result,ligneLue, taille_ligne);
                    // lancer la bonne commande avec bons arguments
                    if(result[0]==commandes[0]){
                        if(DEBUG) printf("DEBUG : ----> lancement fonction ls\n");
                        ls(term);
                    }
                    else if(result[0]==commandes[1]){
                        if(DEBUG) printf("DEBUG : ----> lancement fonction cd\n");
                        cd(result[1],term);
                    }
                    else if(strcmp(result[0],"pwd")==0){
                        if(DEBUG) printf("DEBUG : ----> lancement fonction pwd\n");
                        pwd(term);
                    }
                    else if(result[0]==commandes[3]){
                        if(DEBUG) printf("DEBUG : ----> lancement fonction mkdir\n");
                        mkdir(result[1], term->courant);
                    }
                    else if(strcmp(result[0],"touch")==0){
                        if(DEBUG) printf("DEBUG : ----> lancement fonction touch\n");
                        touch(result[1], term->courant);
                    }
                    else if(strcmp(result[0],"rm")==0){
                        if(DEBUG) printf("DEBUG : ----> lancement fonction rm\n");
                        rm(result[1], term);
                    }
                    else if(strcmp(result[0],"cp")==0){
                        if(DEBUG) printf("DEBUG : ----> lancement fonction cp\n");
                        cp(result[1],result[2],term);
                    }
                    else if(strcmp(result[0],"mv")==0){
                        if(DEBUG) printf("DEBUG : ----> lancement fonction mv\n");
                        mv(result[1],result[2],term);
                    }
                    else if(strcmp(result[0],"print")==0){
                        if(DEBUG) printf("DEBUG : ----> lancement fonction print\n");
                        print(term);
                    }
                    else{
                        perror("Erreur lors de la détection de commande");
                        exit(1);
                    }
                    // remettre le pointeur début autre ligne = automatique
                }else{
                    if(DEBUG) printf("DEBUG : ----> ligne lue == NULL\n");
                    break;
                }
            }while(ligneLue!=NULL);
            free(ligneLue);
            if(DEBUG) printf("DEBUG : ----> sortie while\n");
            int close = fclose(test);
            if(close!=0){
                perror("Erreur lors de la fermeture du fichier");
            }
        }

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

int comptCharLigne(FILE* texte){
    if(DEBUG){
        printf("DEBUG : ----> sortie main\n");
        printf("DEBUG : ----> Entrée comptCharLigne\n");
    }
    int compteur = 0;
    int c = 0;
    while((c = fgetc(texte))!=EOF){
        if(c=='\n') break;
        ++compteur;
        if(DEBUG) printf("DEBUG : ----> lecture char %c, et compteur : %d \n", c,compteur);
    }
    return compteur+1;
}

void analyseLigne(char** result,char *ligneLue, int taille_ligne){
    if(DEBUG) {
        printf("DEBUG : ----> sortie main");
        printf("DEBUG : ----> entrée analyseLigne");
    }
    int i=0;
    int flag = 0;
    int arg = 0;
    while(ligneLue[i]!= '\n'){
        if(ligneLue[i]==' '){
            memmove(result[arg], ligneLue, i-flag);
            flag = i;
            ++arg;
        }
        ++i;
    }
}