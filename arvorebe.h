#ifndef ARVOREBE_H_
#define ARVOREBE_H_
#include <stdbool.h>

#define MM 4 //ordem da arvore
#define MEIO MM / 2

typedef long TipoChave;

typedef struct {
    TipoChave chave;
    long dado1;
    char dados2[5000];
} TipoRegistro;

typedef enum {
    Interna,
    Externa
} TipoIntExt;

typedef struct TipoPagina {
    TipoIntExt Pt;
    union {
        struct {
            int ni;
            TipoChave ri[MM];
            struct TipoPagina* pi[MM + 1]; // Corrigido para TipoPagina* em vez de TipoApontador
        } U0;
        struct {
            int ne;
            TipoRegistro re[MM];
        } U1;
    } UU;
} TipoPagina;

typedef TipoPagina* TipoApontador;

bool pesquisaBE(TipoRegistro*,TipoApontador*,int*);

void insereBE(TipoRegistro,TipoApontador*,int*); 

bool Ins(TipoRegistro,TipoApontador,short*,TipoRegistro*,TipoApontador*,int*);

void ConstroiPagina(TipoApontador,TipoApontador,int);

void InsereOrdenaRegistros(TipoApontador,TipoRegistro,int,int*);

void InsereNaPaginaInterna(TipoApontador,TipoChave,TipoApontador,int*);

TipoPagina* inicializaPaginaExterna();

TipoPagina* inicializaPaginaInterna();

void imprimePagina(TipoApontador);

int mainABE(int quantidade, int situacao, int chave);


#endif
