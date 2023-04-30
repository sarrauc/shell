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

    if(argc>2){
        perror("Un seul argument est attendu");
        exit(1);
    }
    if(!isTxt(argv[1])){
        perror("Le fichier n'est pas un .txt");
        exit(1);
    }
    
    terminal *term = creerTerminal(creerRacine());

    // Stockage de toutes les commandes lues dans le fichier
    // char *** args = get_command_args(argv[1]);
    char *** args = get_command_args("test.txt");

    int commande = 0;

    // compte le nombre de lignes et de commande
    while(args[commande] != NULL) {
        int arg = 0;
        while(args[commande][arg]!=NULL){
            arg++;
        }
        // cherche la bonne commande
        if(strcmp(args[commande][0],"ls")==0)
            printf("ls\n");
        else if(strcmp(args[commande][0],"pwd")==0)
            printf("pwd\n");
        else if(strcmp(args[commande][0],"mkdir")==0)
            printf("mkdir\n");
        else if(strcmp(args[commande][0],"rmdir")==0)
            printf("rmdir\n");
        else if(strcmp(args[commande][0],"rm")==0)
            printf("rm\n");
        else if(strcmp(args[commande][0],"cat")==0)
            printf("cat\n");
        else if(strcmp(args[commande][0],"exit")==0)
            printf("exit\n");
        else
            printf("Invalid command\n");
        // free cette ligne
        for(int i = 0; i < arg; i++) {
            free(args[commande][i]);
        }
        commande++;
    }

    // why ?
    //create iterator over commandes
    // for(int i = 0; i < commande; i++) {
    //     printf("commande %d: %s\n", i, args[i]);
    // } printf("\n");

    // printf("command: ");

    // if else à répétition

    //print the args after the command
    // for(int i = 1; i < commande; i++) {
    //     printf(" %s", args[i]);
    // }

    // free reste memoire
    for(int i = 0; i < commande; i++) {
        free(args[i]);
    }
    free(args);
    freeNoeud(term->courant);
    free(term);

    return EXIT_SUCCESS;
}

char *** get_command_args(char* filename) {
    FILE* fp = fopen(filename, "r");
    if(fp==NULL){
        perror("Problème lors de l'ouverture du fichier txt");
        exit(1);
    }

    char line[100];
    char* command;
    char*** args;
    int numArgs = 0;
    int maxArgs = 5;
    int numLines = 0;
    int maxLines = 10;

    args = malloc(sizeof(char**) * maxLines);
    if(args==NULL){
        perror("Problème lors de l'allocation mémoire des arguments");
        exit(1);
    }

    // lecture du fichier ligne par ligne
    while (fgets(line, sizeof(line), fp) != NULL) {

        args[numLines] = malloc(sizeof(char*) * maxLines);

        //stockage de la ligne mais mot par mot (\n or EOF)
        command = strtok(line, " \n");

        //iteration sur la ligne mot par mot
        while(command != NULL) {
            // assignation mémoire de la taille du mot lu + 1 (stockage caractère fin de ligne)
            args[numLines][numArgs] = malloc(sizeof(char) * (strlen(command) + 1));
            strcpy(args[numLines][numArgs], command);
            numArgs++;
            // si plus d'arguments que prévu, redimensionnement du tableau et de la taille maximum
            if(numArgs >= maxArgs) {
                maxArgs *= 2;
                args[numLines][numArgs] = realloc(args[numLines][numArgs], sizeof(char*) * maxArgs);
            }
            // parcourt du reste des mots de la ligne
            command = strtok(NULL, " \n");
        }
        args[numLines][numArgs] = NULL;
        numLines++;
        if(numLines >= maxLines){
            maxLines *= 2;
            args[numLines] = realloc(args[numLines], sizeof(char**) * maxLines);
        }
    }

    args[numLines] = NULL; // marque la fin des arguments avec NULL pour avoir une condition d'arrêt claire

    int close = fclose(fp); // fermeture du fichier
    if(close!=0){
        perror("Erreur lors de la fermeture du fichier txt");
        exit(1);
    }
    return args;
}

bool isTxt(char* fichier){
    char *copieNom = malloc(strlen(fichier));
    strcpy(copieNom,fichier);
    strtok(copieNom,".\n");
    char *token = strtok(NULL,".\n");
    if(token==NULL) return false;
    if(strcmp(token, "txt")==0) return true;
    return false;
}

// int comptCharLigne(FILE* texte){
//     if(DEBUG){
//         printf("DEBUG : ----> sortie main\n");
//         printf("DEBUG : ----> Entrée comptCharLigne\n");
//     }
//     int compteur = 0;
//     int c = 0;
//     while((c = fgetc(texte))!=EOF){
//         if(c=='\n') break;
//         ++compteur;
//         if(DEBUG) printf("DEBUG : ----> lecture char %c, et compteur : %d \n", c,compteur);
//     }
//     return compteur+1;
// }

// void analyseLigne(char** result,char *ligneLue, int taille_ligne){
//     if(DEBUG) {
//         printf("DEBUG : ----> sortie main");
//         printf("DEBUG : ----> entrée analyseLigne");
//     }
//     int i=0;
//     int flag = 0;
//     int arg = 0;
//     while(ligneLue[i]!= '\n'){
//         if(ligneLue[i]==' '){
//             memmove(result[arg], ligneLue, i-flag);
//             flag = i;
//             ++arg;
//         }
//         ++i;
//     }
// }