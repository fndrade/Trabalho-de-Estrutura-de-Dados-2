#ifndef ARVORE_B
#define ARVORE_B

#define MB 2
#define MMB (MB * 2)

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "estruturasAB.h"

typedef struct Page *TApontador;

typedef struct Page {
  int n;
  DataB r[MMB];
  TApontador p[MMB + 1];
} Page;

bool initialTree(TApontador *Dict);
void searchB(DataB **reg, TApontador Ap, int k, Runtime *_run);
void fillTheTree(TApontador *tree, char *nameArq, int quant, Runtime *_run);
void insertToPage(TApontador Ap, DataB reg, TApontador ApDir, Runtime *_run);
void ins(DataB reg, TApontador Ap, bool *cresceu, DataB *regReturn,
         TApontador *ApReturn, Runtime *_run);
void freeTree(TApontador tree);
void insert(DataB reg, TApontador *Ap, Runtime *_run);
bool verifyArguments(int nRegs, int typeArq, int key);
bool convertArguments(char *arg, int *valor);
void selectFile(int type, char *nameFile);
int mainAB(int quantidade, int situacao, int chave);
#endif