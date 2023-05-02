#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>
#include <assert.h>

#include "lecture.h"
#include "debug.h"

char *** get_commands(char* filename) {
    FILE* fp = fopen(filename, "r");
    if(fp==NULL){
        perror("Problème lors de l'ouverture du fichier txt\n");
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
    if(DEBUG) printf("fichier : %s\n",fichier);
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