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

//---- Main ----//

int main(int argc, char* argv[]){
    printf("Debut du programme\n");

    char *** commands;
    
    if(!GDB){
        if(argc>2){
        perror("Un seul argument est attendu");
        exit(1);
        }
        if(!isTxt(argv[1])){
            perror("Le fichier n'est pas un .txt");
            exit(1);
        }
        commands = get_commands(argv[1]);
    }else{
        commands = get_commands("test.txt");
    }
    

    terminal *term = creerTerminal(creerRacine());

    //get size of the commands array
    int numCommands = 0;

    while(commands[numCommands] != NULL) {
        numCommands++;
    }

    //print number of commands
    if (DEBUG) printf("Number of commands: %d\n", numCommands);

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

        if(DEBUG) printf("Command %d: ", i + 1);

        //if command matches print command, else print command not found
        if(strcmp(commands[i][0], "ls") == 0) {
            if (DEBUG) printf("ls\n");
            assert(arg[i]==1);
            ls(term);
        } else if(strcmp(commands[i][0], "pwd") == 0) {
            if (DEBUG) printf("pwd\n");
            assert(arg[i]==1);
            pwd(term);
        } else if(strcmp(commands[i][0], "print") == 0) {
            if (DEBUG) printf("print\n");
            assert(arg[i]==1);
            print(term);
        } else if(strcmp(commands[i][0], "cd") == 0) {
            if(DEBUG) printf("cd\n");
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
            if (DEBUG) printf("mkdir\n");
            assert(arg[i]==2);
            mkdir(commands[i][1], term->courant);

        } else if(strcmp(commands[i][0], "touch") == 0) {
            if (DEBUG) printf("touch\n");
            assert(arg[i]==2);
            touch(commands[i][1], term->courant);
        }  else if(strcmp(commands[i][0], "rm") == 0) {
            if (DEBUG) printf("rm\n");
            assert(arg[i]==2);
            rm(commands[i][1], term);
        }  else if(strcmp(commands[i][0], "cp") == 0) {
            if (DEBUG) printf("cp\n");
            assert(arg[i]==3);
            cp(commands[i][1],commands[i][2], term);
        }else if(strcmp(commands[i][0], "mv") == 0) {
            if (DEBUG) printf("mv\n");
            assert(arg[i]==3);
            mv(commands[i][1],commands[i][2], term);
        } else {
            printf("Command '%s' not found\n", commands[i][0]);
        }

        
        if (DEBUG){
            //print args (if any)
            if(arg[i] > 1) printf("Arguments: ");
            for(int j = 1; j < arg[i]; j++) {
            printf("%s ", commands[i][j]);
            }
            if(arg[i] > 1) printf("\n\n");
        }

        // // free the args 
        // for(int j = 0; j < arg[i]; j++) {
        //     free(commands[i][j]);
        // }
        // // free le pointeur vers les arguments
        // free(commands[i]);
    }

    // free reste memoire
    // free(commands);
    freeNoeud(term->courant);
    free(term);
    return EXIT_SUCCESS;
}


