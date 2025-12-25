#ifndef STRUCTSASI_H
#define STRUCTSASI_H

#define LEN 80

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>
// definicao de uma entrada da tabela de indices

typedef struct {
     int key;
     long int longNumber;
     char randChars[LEN];
} Data;

typedef struct {
    int chave;
    int posicao;
} TIndice;

typedef struct {
     int transferenciaPesquisa, transferenciaPreProcess;
     int comparacoesPesquisa, comparacoesPreProcess;
     clock_t tempoPreProcess[2], tempoPesquisa[2];
     bool exibir;
     Data resposta;
} Analise;




typedef long TChave;




#endif // STRUCTS_H