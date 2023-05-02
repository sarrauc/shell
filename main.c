#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>
#include <assert.h>

#include "noeud.h"
#include "terminal.h"
#include "arbre.h"
#include "main.h"
#include "debug.h"

#define GDB 0

//---- Main ----//

int main(int argc, char* argv[]){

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

char *** get_commands(char* filename) {
    FILE* fp = fopen(filename, "r");
    if(fp==NULL){
        perror("Problème lors de l'ouverture du fichier txt");
        exit(1);
    }

    //for every command, store every word in the command in an array
    char*** commands;

    //iterate through file line by line
    char line[255];

    int numCommands = 0;
    int maxCommands = 1;

    char ** everyCommand = malloc(sizeof(char*) * maxCommands);

    commands = malloc(sizeof(char**) * maxCommands);

    // store every command in an array
    while(fgets(line, 100, fp) != NULL) {
        everyCommand[numCommands] = malloc(sizeof(char) * (strlen(line) + 1));
        strcpy(everyCommand[numCommands], line);
        numCommands++;
        if(numCommands == maxCommands) {
            maxCommands *= 2;
            everyCommand = realloc(everyCommand, sizeof(char*) * maxCommands);


        }
    }

    //close file
   int close = fclose(fp);
    if(close!=0){
        perror("Erreur lors de la fermeture du ficchier");
        exit(1);
    }

    //using everyCommand, call get_command_args to get the args for each command
    for(int i = 0; i < numCommands; i++) {
        commands[i] = get_command_args(everyCommand[i]);
    }

    commands[numCommands] = NULL; // mark the end of the commands array with a NULL pointer

    return commands;
}

char ** get_command_args(char* command) {
    //allocate memory for the command to store each word in the command
    char ** args = malloc(sizeof(char*) * 1);

    //iterate through the command, store each word in the command in the args array
    int numArgs = 0;
    int maxArgs = 1;

    char * word = strtok(command, " \n");

    while(word != NULL) {
        args[numArgs] = malloc(sizeof(char) * (strlen(word) + 1));
        strcpy(args[numArgs], word);
        numArgs++;
        if(numArgs == maxArgs) {
            maxArgs *= 2;
            args = realloc(args, sizeof(char*) * maxArgs);
        }
        word = strtok(NULL, " \n");
    }

    args[numArgs] = NULL; // mark the end of the args array with a NULL pointer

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
