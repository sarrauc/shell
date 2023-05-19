#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>
#include <assert.h>

#include "noeud.h"
#include "terminal.h"
#include "arbre.h"
#include "debug.h"
#include "lecture.h"

#define DEBUG_MAIN 1

//---- Main ----//
int main(int argc, char* argv[]){
    printf("Debut du programme\n\n");

    char *** commands;

    if(DEBUG_MAIN) {
        printf("argc: %d\n", argc);

        for (int i = 0; i < argc; i++) {
            printf("argv[%d]: %s\n", i, argv[i]);
        }
    }

    //if there's 1 or 2 args, commands get commands
    switch(argc) {
        case 1:
            commands = get_commands("test.txt");
            break;
        case 2:
            if(isTxt(argv[1])) {
                commands = get_commands(argv[1]);
            } else {
                perror("Le fichier n'est pas un .txt");
                exit(1);
            }
            break;
        default:
            fprintf(stderr, "Un seul argument est attendu, il y en a %d\n", argc - 1);
            exit(1);
    }
    terminal *term = creerTerminal(creerRacine());

    //get size of the commands array
    int numCommands = 0;

    while(commands[numCommands] != NULL) {
        if(DEBUG_MAIN) printf("Commande %d: %s\n", numCommands, commands[numCommands][0]);
        numCommands++;
    }

    //print number of commands
    if (DEBUG_MAIN) printf("\nNumber of commands: %d\n", numCommands);

    //get number of args in each command, allocate depending on numCommands
    int * arg = malloc(sizeof(int) * numCommands);

    //for i, j, print each command with its arguments
    for(int i = 0; i < numCommands; i++) {
        //get number of args in each command
        arg[i] = 0;
        while(commands[i][arg[i]] != NULL) {
            arg[i]++;
        }

        //print each command with its arguments
        if(DEBUG_MAIN) printf("Commande %d: ", i);

        for(int j = 0; j < arg[i]; j++) {
            if(DEBUG_MAIN) printf("%s ", commands[i][j]);
        } if(DEBUG_MAIN) printf("\n");


        //print args if any
        if(DEBUG_MAIN) {
            if(arg[i] > 1) {
                printf("Args: ");
                for (int j = 1; j < arg[i]; j++) {
                    printf("%s ", commands[i][j]);
                } printf("\n");
            }printf("\n");
        }


        //if command matches print command, else print command not found
        if(commands[i][0]==NULL){
            printf("There's no command in line %d \n", i+1);
            printf("\n");
        }else if(strcmp(commands[i][0], "ls") == 0) {
            if (DEBUG_MAIN) printf("ls\n");
            assert(arg[i]==1);
            ls(term);
            printf("\n");
        } else if(strcmp(commands[i][0], "pwd") == 0) {
            if (DEBUG_MAIN) printf("pwd\n");
            assert(arg[i]==1);
            pwd(term);
            printf("\n");
        } else if(strcmp(commands[i][0], "print") == 0) {
            if (DEBUG_MAIN) printf("print\n");
            assert(arg[i]==1);
            print(term);
            printf("\n");
        } else if(strcmp(commands[i][0], "cd") == 0) {
            if(DEBUG_MAIN) printf("cd\n");
            if(arg[i]>2){
                perror("la fonction cd ne prend qu'un argument maximum");
                exit(1);
            }
            if(arg[i]==1){
                cd("", term);
            }else{
                cd(commands[i][1], term);
            }
        } else if(strcmp(commands[i][0], "mkdir") == 0) {
            if (DEBUG_MAIN) printf("mkdir\n");
            assert(arg[i]==2);
            mkdir(commands[i][1], term->courant);

        } else if(strcmp(commands[i][0], "touch") == 0) {
            if (DEBUG_MAIN) printf("touch\n");
            assert(arg[i]==2);
            touch(commands[i][1], term->courant);

        }  else if(strcmp(commands[i][0], "rm") == 0) {
            if (DEBUG_MAIN) printf("rm\n");
            assert(arg[i]==2);
            rm(commands[i][1], term);
        }  else if(strcmp(commands[i][0], "cp") == 0) {
            if (DEBUG_MAIN) printf("cp\n");

            assert(arg[i]==3);
            cp(commands[i][1],commands[i][2], term);
        }else if(strcmp(commands[i][0], "mv") == 0) {
            if (DEBUG_MAIN) printf("mv\n");
            assert(arg[i]==3);
            mv(commands[i][1],commands[i][2], term);
        } else {
            printf("Command '%s' in line %d not found\n", commands[i][0], i+1);
            printf("\n");
        }
    }


    //free commands
    for(int i = 0; i < numCommands; i++) {
        for(int j = 0; j < arg[i]; j++) {
            free(commands[i][j]);
        }
        free(commands[i]);
    }

    // free reste memoire
    free(commands);
    freeNoeud(term->courant);
    free(term);
    return EXIT_SUCCESS;
}