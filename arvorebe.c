#include "arvorebe.h"
#include "fileGenerator.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> 
#include <string.h>
#include <time.h>


bool pesquisaBE(TipoRegistro* x,TipoApontador* Ap,int* comparacoes){
    int i;
    TipoApontador Pag = *Ap;
    //se o apontador apontador eh de tipo interno,entao se buscará até achar uma externa
    if(Pag->Pt == Interna){
        i = 1;
        //enquanto a chave for maior que a chave do vetor de chaves e nao for o ultimo elemento i++
        while(i < Pag->UU.U0.ni && x->chave > Pag->UU.U0.ri[i - 1]){ *comparacoes += 1; i++;}
        //se chave menor que a chave do vetor de chaves, entao a chave esta na pagina anterior
        *comparacoes += 1;
        if(x->chave < Pag->UU.U0.ri[i - 1]){
            return pesquisaBE(x,&Pag->UU.U0.pi[i - 1],comparacoes);
        }//se for maior, vai estar na pagina seguinte
            else{
                return pesquisaBE(x,&Pag->UU.U0.pi[i],comparacoes);
            }

    }
    i = 1;
    
    //ENTROU EM UMA PAGINA EXTERNA, ONDE ESTAO OS REGISTRO

    while(i < Pag->UU.U1.ne && x->chave > Pag->UU.U1.re[i - 1].chave){ *comparacoes += 1; i++;}
    //enquanto nao chegar a quantidade de chaves na pag e a chave for maior que a chave do vetor de registros, i++ (vai ficar uma chave maior, de modo q i-1 pode ser a chave procurada)

    *comparacoes += 1;
    if(x->chave == Pag->UU.U1.re[i - 1].chave){
        //se a chave for igual a chave do vetor de registros, entao a busca foi sucedida
        *x = Pag->UU.U1.re[i - 1];
        return true;
    }
        else{
            return false;
            //busca falhou
        }
}



void ConstroiPagina(TipoApontador PagO,TipoApontador PagD,int q){

    while(q < MM){
        PagD->UU.U1.re[PagD->UU.U1.ne] = PagO->UU.U1.re[q];  //coloca os elementos da segunda metade da pag de origem na pagina nova
        q++;
        PagD->UU.U1.ne++;
        PagO->UU.U1.ne--;
    }

}

void InsereOrdenaRegistros(TipoApontador Pag,TipoRegistro Reg,int k,int* comparacoes){

    bool NaoAchouPosicao;
    TipoRegistro tmp;
    NaoAchouPosicao = (k > 0);

    while(NaoAchouPosicao){
        
        *comparacoes += 1;
        if(k == 1 && Reg.chave < Pag->UU.U1.re[0].chave){
            Pag->UU.U1.re[0] = Reg;
            Pag->UU.U1.ne++;
            return;
        }

        *comparacoes += 1;
        if(Reg.chave > Pag->UU.U1.re[k - 1].chave){ //registro pode ser inserido no primeiro espaco vazio
            break;
        }
        
        tmp = Pag->UU.U1.re[k - 1];
        Pag->UU.U1.re[k] = tmp;
        Pag->UU.U1.re[k - 1] = Pag->UU.U1.re[k - 2];
        k--;

        *comparacoes += 1;
        if(k == 1 && Reg.chave > Pag->UU.U1.re[k].chave){
            break;
        }

    }

    Pag->UU.U1.re[k] = Reg;
    Pag->UU.U1.ne++;
    //na b, o apontador da direita eh retornado, ja fazendo a atualizacao dos apontadores

}

void InsereNaPaginaInterna(TipoApontador Ap,TipoChave Reg,TipoApontador ApDir,int* comparacoes){
    int k = Ap->UU.U0.ni;
    short NaoAchouPosicao = (k > 0);

    while(NaoAchouPosicao){
        *comparacoes += 1;
        if(Reg >= Ap->UU.U0.ri[k - 1]){
            break;
        }
        Ap->UU.U0.ri[k] = Ap->UU.U0.ri[k - 1];
        Ap->UU.U0.pi[k + 1] = Ap->UU.U0.pi[k];
        k--;
        if(k < 1){
            break;
        }
    }
    Ap->UU.U0.ri[k] = Reg;
    Ap->UU.U0.pi[k + 1] = ApDir;
    Ap->UU.U0.ni++;
}

void CopiaNaNovaPagina(TipoApontador PagO,TipoApontador PagD){
    
    int i = MEIO;

    while(i < MM){
        PagD->UU.U1.re[PagD->UU.U1.ne] = PagO->UU.U1.re[i];
        i++;
        PagD->UU.U1.ne++;
    }

}

TipoPagina* inicializaPaginaInterna(){
    TipoPagina* pag = (TipoPagina*) malloc(sizeof(TipoPagina));
    pag->Pt = Interna;
    pag->UU.U0.ni = 0;
    pag->UU.U0.pi[0] = NULL;  //sinaliza que nao ha nenhum registro inserido
    return pag;
}

TipoPagina* inicializaPaginaExterna(){
    TipoPagina* Pag = (TipoApontador) malloc(sizeof(TipoPagina));
    Pag->Pt = Externa;
    Pag->UU.U1.ne = 0;
    return Pag;
}

void insereBE(TipoRegistro Reg,TipoApontador* Ap,int* comparacoes){    // insere -> Ins -> InsereNaPagina
    //Ap = apontador para a raiz
    short Cresceu;
    TipoRegistro RegRetorno;
    TipoPagina *ApRetorno,*ApTemp;

    if((*Ap)->UU.U0.ni == 0){  //nao ha nenhum registro na arvoreq
        TipoApontador novaExternaDir = inicializaPaginaExterna();
        TipoApontador novaExternaEsq = inicializaPaginaExterna();
        InsereOrdenaRegistros(novaExternaDir,Reg,novaExternaDir->UU.U1.ne,comparacoes);  //insere o registro na pagina da direita (>=)
        (*Ap)->UU.U0.ri[0] = Reg.chave;
        (*Ap)->UU.U0.pi[1] = novaExternaDir;
        (*Ap)->UU.U0.pi[0] = novaExternaEsq;
        (*Ap)->UU.U0.ni++;
        return;
    }

    Ins(Reg,*Ap,&Cresceu,&RegRetorno,&ApRetorno,comparacoes);

    if(Cresceu){
        //quando a altura da arvore aumenta, deve-se criar uma nova raiz
        ApTemp = (TipoApontador) malloc(sizeof(TipoPagina));
        //armazenar a raiz antiga provisariamente
        ApTemp->Pt = Interna;
        //determina como uma pagina interna
        ApTemp->UU.U0.ni = 1;
        //numero de chaves na pagina interna
        ApTemp->UU.U0.ri[0] = RegRetorno.chave;
        //armazena a chave retornada na pagina interna
        ApTemp->UU.U0.pi[1] = ApRetorno;
        //armazena o apontador para a pagina externa retornada na pagina interna
        ApTemp->UU.U0.pi[0] = *Ap;
        //armazena o apontador para a pagina externa antiga na pagina interna nova
        *Ap = ApTemp;
        //atribui a raiz antiga a nova raiz        

    }

}

bool Ins(TipoRegistro Reg,TipoApontador Ap,short *Cresceu,TipoRegistro *RegRetorno,TipoApontador *ApRetorno,int* comparacoes){

    long i = 1,j;
    TipoApontador ApTemp; 
    
    
    if(Ap->Pt == Interna){

        *comparacoes += 1;
        while(i < Ap->UU.U0.ni && Reg.chave >= Ap->UU.U0.ri[i-1]){  //procura pela possivel posicao da chave dentro do vetor
            *comparacoes += 1;
            i++;
        }
        *comparacoes += 1;
        if(Reg.chave < Ap->UU.U0.ri[i - 1]){
            i--;
        }

        Ins(Reg,Ap->UU.U0.pi[i],Cresceu,RegRetorno,ApRetorno,comparacoes);  //chama recursivamente para a pagina seguinte

        if(!*Cresceu){
            return false;
        }

        if(Ap->UU.U0.ni < MM){  //pagina interna tem espaco para inserir a chave
            //printf("valor do ni antes : %d\n ", Ap->UU.U0.ni);
            InsereNaPaginaInterna(Ap,RegRetorno->chave,*ApRetorno,comparacoes);
            //printf("valor do ni depois: %d \n", Ap->UU.U0.ni);
            *Cresceu = false;
            return true;
        }

        //OVERFLOW NA PAGINA INTERNA
        ApTemp = inicializaPaginaInterna();

        if(i < (MM / 2) + 1){
            InsereNaPaginaInterna(ApTemp,Ap->UU.U0.ri[MM - 1],Ap->UU.U0.pi[MM],comparacoes);
            Ap->UU.U0.ni--;
            InsereNaPaginaInterna(Ap,RegRetorno->chave,*ApRetorno,comparacoes);
        }   
        else{
            InsereNaPaginaInterna(ApTemp,RegRetorno->chave,*ApRetorno,comparacoes);
        }

        for(j = (MM /2) + 2;j <= MM;j++){
            InsereNaPaginaInterna(ApTemp,Ap->UU.U0.ri[j - 1],Ap->UU.U0.pi[j],comparacoes);
            Ap->UU.U0.ni = MM / 2;
            ApTemp->UU.U0.pi[0] = Ap->UU.U0.pi[(MM / 2) + 1];
            RegRetorno->chave = Ap->UU.U0.ri[MM / 2];
            *ApRetorno =  ApTemp;   
        }   
    }

    //          **OPERACOES NAS PAGINAS EXTERNAS (ONDE ESTAO OS REGISTROS)**

    else{
        *comparacoes += 1;
        while(i < Ap->UU.U1.ne && Reg.chave >= Ap->UU.U1.re[i - 1].chave){
            *comparacoes += 1;
            i++;
        }
        *comparacoes += 1;
        if(Reg.chave == Ap->UU.U1.re[i - 1].chave){
            *RegRetorno = Ap->UU.U1.re[i - 1];
            return false; //registro ja esta armazenado
        }
        
        if(Ap->UU.U1.ne < MM){  //possui espaco na pagina externa para insercao
            InsereOrdenaRegistros(Ap,Reg,Ap->UU.U1.ne,comparacoes);
            *Cresceu = false;
            return false;
        }

        ApTemp = inicializaPaginaExterna();

        *comparacoes += 1;
        if(Ap->UU.U1.re[MEIO].chave > Reg.chave && Ap->UU.U1.re[MEIO - 1].chave < Reg.chave){ //quando o elemento a ser inserido sera o elemento do meio
            ApTemp->UU.U1.re[0] = Reg;  //caso em que o elemento a ser inserido sera o do meio e na pagina nova o primeiro
            ApTemp->UU.U1.ne++;
            ConstroiPagina(Ap,ApTemp,MEIO);
            *ApRetorno = ApTemp;
            *RegRetorno = Reg;
            *Cresceu = true;
            //fazer com que o RegRetorno seja o registro inserido para coloca-lo na pagina anterior
        }
        else{
            CopiaNaNovaPagina(Ap,ApTemp); //insere os elementos do lado direito na nova pagina
            Ap->UU.U1.ne = MM / 2;
            InsereOrdenaRegistros(Ap,Reg,Ap->UU.U1.ne,comparacoes);  //insere o registro junto aos elementos da esquerda e ordena
            InsereOrdenaRegistros(ApTemp,Ap->UU.U1.re[Ap->UU.U1.ne - 1],ApTemp->UU.U1.ne,comparacoes);
            Ap->UU.U1.ne--;
            *ApRetorno = ApTemp;
            *RegRetorno = ApTemp->UU.U1.re[0];
            *Cresceu = true;
            //fazer com que o RegRetorno seja o registro inserido para coloca-lo na pagina anterior
        }

    }

    return true;
}

void imprimePagina(TipoApontador Pag){
    if(Pag->Pt == Externa){
        for(int i = 0; i < Pag->UU.U1.ne;i++){
            printf("%ld ",Pag->UU.U1.re[i].chave);
        }
        printf("\n");
    }
        else{
            for(int i = 0;i < Pag->UU.U0.ni;i++){
                printf("%ld ", Pag->UU.U0.ri[i]);
            }
            printf("\n");
        }
}

int mainABE(int quantidade, int situacao, int chave)
{
    FILE *arq;
    int n = quantidade, op = situacao; 
    
    Data *arryDatas = (Data *)malloc(n * sizeof(Data)); // Aloca espaço para armazenar os dados

    // Verifica a operação selecionada e a existência do arquivo binário correspondente
    if (op == 1)
    {
        if (access("./bin/crescente.bin", F_OK) == -1) // Verifica se o arquivo "crescente.bin" não existe
        {
            // Caso o arquivo não exista, gera os dados e o arquivo binário correspondente
            generatorBinFile(n, op);
        }
        arq = openFile("./bin/crescente.bin", "rb"); // Abre o arquivo "crescente.bin" para leitura
    }
    else if (op == 2)
    {
        if (access("./bin/decrescente.bin", F_OK) == -1) // Verifica se o arquivo "decrescente.bin" não existe
        {
            // Caso o arquivo não exista, gera os dados e o arquivo binário correspondente
            generatorBinFile(n, op);
        }
        arq = openFile("./bin/decrescente.bin", "rb"); // Abre o arquivo "decrescente.bin" para leitura
    }
    else if (op == 3)
    {
        if (access("./bin/aleatorio.bin", F_OK) == -1) // Verifica se o arquivo "aleatorio.bin" não existe
        {
            // Caso o arquivo não exista, gera os dados e o arquivo binário correspondente
            generatorBinFile(n, op);
        }
        arq = openFile("./bin/aleatorio.bin", "rb"); // Abre o arquivo "aleatorio.bin" para leitura
    }

    if (arq == NULL)
    {
        exit(1); // Sai do programa se houver erro na abertura do arquivo
    }

    // Ler os dados do arquivo
    printf("\n");

    // Determine o número de registros no arquivo
    fseek(arq, 0, SEEK_END);              // Move o indicador de posição para o final do arquivo
    long fileSize = ftell(arq);           // Obtém o tamanho do arquivo em bytes
    rewind(arq);                          // Retorna o indicador de posição para o início do arquivo
    int maxArq = fileSize / sizeof(Data); // Calcula o número máximo de registros no arquivo

    if (maxArq < n)
    {
        printf("Não existe essa quantidade de dados no arquivo");
        exit(1); // Sai do programa se não houver dados suficientes no arquivo
    }

    fread(arryDatas, sizeof(Data), n, arq); // Lê os dados do arquivo para o vetor de dados

    TipoApontador arvore = inicializaPaginaInterna();
    TipoRegistro tmp;
    int comparacoes = 0;

    printf("Criando a árvore B*...\n");
    clock_t tempoI = clock();
    for (int i = 0; i < n; i++)
    {
        tmp.chave = arryDatas[i].key; 
        tmp.dado1 = arryDatas[i].longNumber;
        strcpy(tmp.dados2, arryDatas[i].randChars);
        insereBE(tmp,&arvore,&comparacoes);
    }

    printf("Houve 1 transferência Externa -> Interna\n");
    printf("Houve %d comparações na construção da árvore B*\n", comparacoes);
    clock_t tempoF = clock();
    float tempoProcessamento = ((float) tempoF - tempoI) / CLOCKS_PER_SEC;
    printf("Foi levado %fs para construir a árvore B*\n", tempoProcessamento);
    printf("---------------------------------------------------------\n");

    comparacoes = 0;
    tmp.chave = chave;
    tempoI = clock();
    pesquisaBE(&tmp,&arvore,&comparacoes);
    tempoF = clock();
    float tempoPesquisa = ((float) tempoF - tempoI) / CLOCKS_PER_SEC;

    printf("Houve 0 transferências e %d comparações\n", comparacoes);
    printf("A busca durou %fs\n", tempoPesquisa);

    if(!pesquisaBE(&tmp,&arvore,&comparacoes)) {
        printf("A chave não existe\n");
    } else {
        printf("Key: [%d] - %ld | %s\n", chave, tmp.dado1, tmp.dados2);
    }
    
    // Fechar o arquivo após a leitura
    fclose(arq);

    free(arryDatas); // Libera a memória alocada para o vetor de dados

    // Agora você pode usar os dados em 'datas'

    return 0;
}