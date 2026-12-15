# include <stdio.h>
# include <stdlib.h>
# define M 31 
//1.  DEFININDO TIPOS ABSTRATOS IMPORTANTES
typedef struct Node{
    int chave;
    struct Node *next; 
} Node; 

typedef struct {
    Node *inicio; 
    int tamanho; 
} Lista; 

// 2. FUNÇÕES AUXILIARES PARA LISTAS ENCADEADAS
void inserirNaLista(Lista *l,int chaveInserida){
    // Inserimos no inicio 
    Node *novo = malloc(sizeof(Node));
    novo->chave = chaveInserida; 
    if(novo){
        novo->next = l->inicio; 
        l->inicio = novo;
        (l->tamanho)++;
    } else printf("Erro de alocação\n");
}
int  buscarNaLista(Lista *l,int chaveBuscada){
    int achado = 0; 
    Node *atual = l->inicio;
    while(atual!=NULL){
        if(atual->chave==chaveBuscada) return 1; 
        atual=atual->next; 
    }
    return 0; 
}
void imprimirLista(Lista *l){
    Node *atual = l->inicio;
    while(atual!=NULL){
        printf("%d ",atual->chave);
        atual=atual->next; 
    }
    printf("\n");
}
// 3. IMPLEMENTANDO A TABELA HASH: 
Lista *criaTabelaHash(){
    Lista *tabelaHash = malloc(M * sizeof(Lista));
    if(tabelaHash == NULL) return NULL;
    for(int i = 0; i < M; i++){
        tabelaHash[i].inicio = NULL;
        tabelaHash[i].tamanho = 0;
    }
    return tabelaHash;
}
void inserirNaTabelaHash(Lista *tabelaHash,int chave){
    int pos = (chave%M); 
    // Na posição 'pos', temos uma lista; 
    inserirNaLista(&tabelaHash[pos],chave);
}
int buscarNaTabelaHash(Lista *tabelaHash,int chave){
    int pos = (chave%M); 
    // Na posição 'pos', temos uma lista; 
    return buscarNaLista(&tabelaHash[pos],chave);
}
void imprimirTabelaHash(Lista *tabelaHash){
    for(int i=0;i<M;i++){
        if(tabelaHash[i].tamanho==0) printf("POSIÇÃO %d VAZIA \n",i);
        else {
            printf("POSIÇÂO %d: ",i);
            imprimirLista(&tabelaHash[i]);
    }
}
}
void liberarTabelaHash(Lista *tabelaHash){
    for(int i = 0; i < M; i++){
        Node *atual = tabelaHash[i].inicio;
        while(atual != NULL){
            Node *prox = atual->next;
            free(atual);
            atual = prox;
        }
    }
    free(tabelaHash);
}


int main(void){
    // Temos 15 dados. Por isso, M foi escolhido como 31 (primo mais próximo de 2*quant_dados)
    Lista *tabelaHash = criaTabelaHash(); 
    imprimirTabelaHash(tabelaHash);
    inserirNaTabelaHash(tabelaHash,12); 
    inserirNaTabelaHash(tabelaHash,22);
    inserirNaTabelaHash(tabelaHash,32);
    inserirNaTabelaHash(tabelaHash,45);
    inserirNaTabelaHash(tabelaHash,55);
    inserirNaTabelaHash(tabelaHash,65);
    inserirNaTabelaHash(tabelaHash,78);
    inserirNaTabelaHash(tabelaHash,89);
    inserirNaTabelaHash(tabelaHash,90);
    inserirNaTabelaHash(tabelaHash,13);
    inserirNaTabelaHash(tabelaHash,10);
    inserirNaTabelaHash(tabelaHash,15);
    inserirNaTabelaHash(tabelaHash,21);
    inserirNaTabelaHash(tabelaHash,117);
    inserirNaTabelaHash(tabelaHash,67);
    inserirNaTabelaHash(tabelaHash,43);
    inserirNaTabelaHash(tabelaHash,505);
    imprimirTabelaHash(tabelaHash);

    if(buscarNaTabelaHash(tabelaHash,117)) printf("Número encontrado!\n");
    else printf("Não encontrado\n");

    liberarTabelaHash(tabelaHash);
    
}