#ifndef FUNCTIONSABME
#define FUNCTIONSABME
#include <stdio.h>
#include <stdlib.h>
#include "./regABME.h"
#include <time.h>
#include <stdbool.h>
#include <string.h>
#define ALEATORIO "./bin/aleatorio.bin"
#define CRESCENTE "./bin/crescente.bin"
#define DECRESCENTE "./bin/decrescente.bin"
#define TAM_MAX_NAME_FILE 21

void showOriginFile(char nameFile[]);
void showBinThreeFile(FILE *arq);
int searchInBinThree(FILE *fileBinThree, int key, int levelCurrentNode, int levelNodeInOriginFile, bool isCreating, int *countExternToIntern, int *countComparison, int *countInternToExtern);
int buildFileBinThree(FILE* origin, FILE* fileBinThree, int condition, int size);
void setNameOriginFile(int type, char* nameFile);
void wantToCreateThree(FILE* fileOrigin, FILE* fileBinThree, int type, int size);
void search(FILE *file, int key);
int mainABME(int quantidade, int situacao, int chave);

#endif // FUNCTIONS
