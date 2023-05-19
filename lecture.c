#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>
#include <assert.h>

#include "lecture.h"
//#include "DEBUG_LECTURE.h"

#define DEBUG_LECTURE 0

char *** get_commands(char* filename) {
    FILE* fp = fopen(filename, "r");
    if(fp == NULL) {
        perror("Problème lors de l'ouverture du fichier txt\n");
        exit(1);
    }

    char*** commands;
    char line[255];
    int numCommands = 0;
    int maxCommands = 1;
    char** everyCommand = malloc(sizeof(char*) * maxCommands);
    commands = malloc(sizeof(char**) * maxCommands);

    while(fgets(line, 255, fp) != NULL) {
        if(line[0] != '/' && line[1] != '/') {
            if(line[0] != '\n') { // Ignore les lignes vides
                if (numCommands == maxCommands) {
                    maxCommands *= 2;
                    everyCommand = realloc(everyCommand, sizeof(char*) * maxCommands);
                    commands = realloc(commands, sizeof(char**) * maxCommands);
                }
                everyCommand[numCommands] = malloc(sizeof(char) * (strlen(line) + 1));
                strcpy(everyCommand[numCommands], line);
                commands[numCommands] = get_command_args(everyCommand[numCommands]);
                numCommands++;
            }
        }
    }

    fclose(fp);

    for(int i = 0; i < numCommands; i++) {
        int j = 0;
        while(commands[i][j] != NULL) {
            j++;
        }
    }

    for(int i = 0; i < numCommands; i++) {
        free(everyCommand[i]);
    }

    commands[numCommands] = NULL;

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
    if(DEBUG_LECTURE) printf("fichier : %s\n",fichier);
    char *copieNom = malloc(strlen(fichier));
    if(copieNom == NULL){
        perror("Erreur d'allocation dans la fonction isTxt");
        exit(1);
    }
    strcpy(copieNom,fichier);
    strtok(copieNom,".\n");
    char *token = strtok(NULL,".\n");
    if(token==NULL) return false;
    if(strcmp(token, "txt")==0) return true;
    return false;
}
