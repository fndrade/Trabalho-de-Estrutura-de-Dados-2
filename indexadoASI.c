#include "indexadoASI.h"

bool pesquisa(TIndice *tab, int tam, TChave chave, FILE *arq ,Analise *analise) {
     Data pag[ITENSPAG];
     int i, nItens;
     size_t deslocamento;

     i = 0;
     analise->comparacoesPesquisa += 1;
     // Este loop procura a posição da chave na tabela de índices (tab). 
     // Incrementa i e atualiza o campo comparacoes em analise para cada 
     // comparação realizada
     while (i < tam && tab[i].chave <= chave) {
          i++;
          analise->comparacoesPesquisa++;
     }
     // Se i ainda for 0, significa que a chave é menor que o primeiro elemento 
     // na tabela, então a função retorna falso.
     if (i == 0) {
          return false;
     }

     else {
          // Aqui, verifica se a chave está na última página ou se a última 
          // página está completa, ajustando nItens conforme necessário.
          if (i < tam) {
               nItens = ITENSPAG;
          }
          // verifica se a ultima pagina esta completa
          else { 
               fseek(arq, 0, SEEK_END);
               nItens = (ftell(arq) / sizeof(Data)) % ITENSPAG;

               // ultima pagina cheia
               if(nItens == 0){
                    nItens = ITENSPAG;
               }
          }
     }

     // Calcula o deslocamento no arquivo com base na posição i e lê a página do
     // arquivo para o array pag. Incrementa o campo transferencias em analise.
     deslocamento = (i-1) * ITENSPAG * sizeof(Data);
     fseek(arq, deslocamento, SEEK_SET);
     fread(&pag, sizeof(Data), nItens, arq);
     analise->transferenciaPesquisa++;

     Data item;
     // pesquisa a chave na pagina, se encontrar retorna true
     if(pesquisaBin(pag, chave, &item, analise)) {
          analise->resposta = item; // armazena o resultado da pesquisa   
          return true;
     }
     return false;
}


bool pesquisaBin(Data *pag, TChave chave, Data *item, Analise *analise){
     int ini = 0;
     int fim = ITENSPAG - 1;

     while(ini <= fim)
     {
          int meio = ini + (fim - ini) / 2;

          analise->comparacoesPesquisa++;
          if(pag[meio].key == chave) {
               *item = pag[meio];
               return true;
          }

          analise->comparacoesPesquisa++;
          if(pag[meio].key < chave) {
               ini = meio + 1;
          }
          else {
               fim = meio - 1;
          }
     }
     // falso caso o valor nao seja encontrado
     return false; 
}

int gerarTab(TIndice *tab, FILE **arq, char *nomeArq,Analise  *analise) {
     *arq = fopen(nomeArq, "rb");

     if(*arq == NULL)
     {
          printf("Erro ao abrir o arquivo\n");
          return -1;
     }

     Data pag[ITENSPAG];
     int posicao = 0;
     analise->transferenciaPreProcess++;

     // atualiza a tabela de indices de com a primeira chave de cada pagina
     while(fread(pag, sizeof(Data), ITENSPAG, *arq) != 0 ) {
          analise->transferenciaPreProcess++;
          tab[posicao].chave = pag[0].key;

          if(analise->exibir)
          {
               for(int j = 0; j < ITENSPAG; j++)
               {
                    printf("%d\n", pag[j].key);
               }
          }
          posicao++;
     }
     return posicao;
}

int acessoIndexado(char *nomeArq, Analise *analise, int chave) {
     int tamanho;
     analise->tempoPreProcess[0] = clock();

     FILE *arq = NULL;
     TIndice tab[MAXTAB];
     analise->comparacoesPreProcess++;
     // pre processamento
     tamanho = gerarTab(tab, &arq, nomeArq, analise);

     if(tamanho == -1)
     {
          return 2;
     }
     
     analise->tempoPreProcess[1] = clock();
     // pesquisa
     bool resultado;
     analise->tempoPesquisa[0] = clock();
     resultado = pesquisa(tab, tamanho, chave, arq, analise);
     fclose(arq);
     analise->tempoPesquisa[1] = clock();

     return resultado;
}


#include <time.h>
#include "indexadoASI.h"

int mainASI(int quantidade, int situacao, int chave){

     Analise analise;
     
     analise.exibir = false;

     if (situacao == 2){
          printf("Método não implementado para arquivos decrescentes\n");
          exit(1);
     }
     if (situacao == 3){
          printf("O método não funciona para arquivos aleatórios\n");
          exit(1);
     }

     if (quantidade < 0){
          printf("Quantidade não pode ser negativa\n");
          exit(1);
     }

     if (quantidade < chave){
          printf("Chave não pode ser maior que a quantidade de registros\n");
          exit(1);
     }

     bool resultado = acessoIndexado("./bin/crescente.bin", &analise, chave);
     printf("\nCriando tabela de índices...\n");
     printf ("\nTempo de execução para criação da tabela de índices: %f\n", ((float) analise.tempoPreProcess[1] - analise.tempoPreProcess[0]) / CLOCKS_PER_SEC);
     printf("Houve %d transferencias e %d comparacoes, no pré processamento\n", analise.transferenciaPreProcess, analise.comparacoesPreProcess);
     printf("--------------------------------------------------------------------\n");
     printf("Tempo de execução da CPU em segundos para pesquisar: %f\n", ((float) analise.tempoPesquisa[1] - analise.tempoPesquisa[0]) / CLOCKS_PER_SEC);
     printf("Houve %d transferencias e %d comparacoes, na pesquisa\n\n", analise.transferenciaPesquisa, analise.comparacoesPesquisa);


          if (resultado){
               printf("%d - %ld  - %s", analise.resposta.key, analise.resposta.longNumber, analise.resposta.randChars);
          }
          else {
               printf("Não foi encontrado o registro\n");
          }


    return 0;
}