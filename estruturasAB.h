#ifndef ESTRUTURAS_H
#define ESTRUTURAS_H

#define LEN 80
#define CRESCENTE "./bin/crescente.bin"
#define DECRESCENTE "./bin/decrescente.bin"
#define ALEATORIO "./bin/aleatorio.bin"
#define TAM_MAX_NAME_FILE 21

#include <time.h>

typedef struct {
  int key;
  long int longNumber;
  char randChars[LEN];
} DataB;

typedef struct {
  clock_t startToCreateTree, endToCreateTree;
  double totalTime;
  int interactions;
  int transfer;

} Runtime;

void runtimeCPU(Runtime *r);

#endif