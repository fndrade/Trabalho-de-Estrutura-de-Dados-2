#include <stdio.h>
#include <stdlib.h>
#include "./regABME.h"
#include "./functionsABME.h"
#include "./estruturasAB.h"
#include "./arvore_b.h"
#include "./indexadoASI.h"
#include "./arvorebe.h"


int main(int argc, char *argv[]) {

    if(argc != 5){
        printf("Quantidade de argumentos invalida\n");
        exit(1);
    }

    int metodo = atoi(argv[1]);
    int quantidade = atoi(argv[2]);
    int situacao = atoi(argv[3]);
    int chave = atoi(argv[4]);

    if(metodo < 1 || metodo > 4){
        printf("Metodo deve ser 1, 2, 3 ou 4\n");
        exit(1);
    }

    if(quantidade <= 0){
        printf("Quantidade deve ser maior que 0\n");
        exit(1);
    }
    if(situacao < 1 || situacao > 3){
        printf("Situacao deve ser 1, 2 ou 3\n");
        exit(1);
    }
    if(chave < 0){
        printf("Chave deve ser maior ou igual a 0\n");
        exit(1);
    }

    switch (metodo) {
    case 1:
        mainASI(quantidade, situacao, chave);
        break;
    case 2:
        mainABME(quantidade, situacao, chave);
        break;
    case 3:
        mainAB(quantidade, situacao, chave);
        break;
    case 4:
        mainABE(quantidade, situacao, chave);
        break;
    default:
        break;
    }

    return 0;

}