#ifndef INDEXADOASI_H
#define INDEXADOASI_H

#include <stdio.h>

#include "structsASI.h"

#define ITENSPAG 50
#define MAXTAB 1000000

bool pesquisar(TIndice *tab, TChave chave, FILE *arq , Analise *analise);

bool pesquisaBin(Data *pag, TChave chave, Data *item,  Analise *analise);

int gerarTab(TIndice *tab, FILE **arq, char *nomeArq,  Analise *analise);

int acessoIndexado(char *nomeArq,  Analise *analise, int chave);

int mainASI(int quantidade, int situacao, int chave);

#endif // INDEXADO_H