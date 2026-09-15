
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# define TAMANHO_ENTRADA 500005
# define MAX_CONJUNTOS 128 
typedef struct node {
    int num;               
    struct node* next;     
} Node;

int insere_elemento(Node **conjunto,int numero){
    // Vamos inserir ordenadamente, evitando maiores problemas na impressão
    // Verifica se a lsita está vazia 
    if(*conjunto==NULL ||numero<(*conjunto)->num ){
        Node *novo = malloc(sizeof(Node));
        if(novo==NULL) return 0; 
        novo->num = numero;
        novo->next = *conjunto;
        *conjunto = novo; 
        return 1;
    }
    if((*conjunto)->num==numero) return 0; // Verifica se é igual o primeiro (menor elemento)
    
    Node *atual = *conjunto; 
    // Percorre a lista até achar o possível ponto de inserção 
    while(atual->next!=NULL && ((atual->next)->num)< numero) atual = atual->next;
    // Com esse loop, já verificamos se ele está repetido.Se tiver, roda uma única vez e já retorna 0 
    if (atual->next!=NULL && ((atual->next)->num) == numero) return 0; 
    Node *novo = malloc(sizeof(Node)); 
    novo->num = numero;
    novo->next = atual->next;
    atual->next = novo;
    return 1;
}
int remove_elemento(Node **conjunto,int numero){
    // Verifica se a lsita está vazia 
    if(*conjunto==NULL){ 
        return 1; 
        // Se o conjunto for vazio, não fazemos nada
    }
    if((*conjunto)->num==numero){
        Node *removido = *conjunto; 
        *conjunto = removido->next; 
        free(removido);
        return 1;
    } 
    Node *atual = *conjunto; 
    // Como já não temos repetição, não precisamos nos preocupar com verificações demais
    while(atual->next!=NULL && ((atual->next)->num) < numero){
        atual = atual->next; 
    }
    if(atual->next!=NULL && ((atual->next)->num) == numero) {
    Node *removido = atual->next;
    atual->next = removido->next;
    free(removido);
    return 1; 
    }
    return 0; 
}
Node *cria_conjunto(){
    // Deve alocar espaço na memória para um apontador para nó e inicializá-lo como NULL
    Node *conjunto = NULL;
    return conjunto; 
}
void imprime_conjunto(Node *conjunto,int pos){
    // Deve imprimir em ordem crescente (Precisamos ordenar a lista encadeada)
    Node *atual = conjunto;
    printf("C%d = {",pos); 
    while (atual != NULL) {
        if(atual->next==NULL) printf("%d",atual->num);
        else printf("%d, ",atual->num);
        atual = atual->next;
    }
    printf("}\n");
}
int verifica_pertinencia(Node *conjunto,int numero){
    Node *atual = conjunto;
    while(atual!=NULL){
        if(atual->num == numero){
            return 1; 
        }
        atual = atual->next;
    }
    return 0; 
}
void cria_intersec(Node *A,Node *B,Node **C){
     Node *atual_A = A; 
        Node **atual_C = C ;
        while(atual_A!=NULL){
            Node *atual_B = B; 
            while(atual_B!=NULL){
                if(atual_B->num == atual_A->num){
                    Node *novo_C = malloc(sizeof(Node));
                    novo_C->num = atual_A->num; 
                    novo_C->next = NULL; 
                    *atual_C = novo_C;
                    atual_C = &((novo_C)->next);
                    break;
                }
                atual_B = atual_B->next; 
            }
            atual_A = atual_A->next;
        }
}

void cria_dif(Node *A,Node *B,Node **C){
    // Faz a diferença A - B (pega elementos de A que não estão em B)
    Node *atual_A = A; 
    Node **atual_C = C;
    while(atual_A!=NULL){
        int elemento_em_A = atual_A->num;
        if(!verifica_pertinencia(B,elemento_em_A)){
            Node *novo_C = malloc(sizeof(Node)); 
            novo_C ->num = elemento_em_A;
            novo_C->next = NULL; 
            *atual_C = novo_C; 
            atual_C = &(novo_C->next); 
    }
    atual_A = atual_A->next; 
}
}
void cria_uniao(Node *A,Node *B,Node **C){
    Node *atual_A = A; 
    Node *atual_B = B; 
    while(atual_B!=NULL){
        int numero = atual_B->num;
        insere_elemento(C,numero);
        atual_B = atual_B->next; 
    }
    while(atual_A!=NULL){
        int numero = atual_A->num;
        insere_elemento(C,numero);
        atual_A = atual_A->next; 
    }
} 
void libera_conjunto(Node **conjunto){
    if(conjunto == NULL || *conjunto ==NULL) return;  
    Node *atual = *conjunto;
    // Não estávamos liberando o último elemento do conjunto!   
    while(atual!= NULL) {
        Node *proximo = atual->next;
        free(atual); 
        atual = proximo; 
    }
    *conjunto = NULL;
} 

int main(void) {
    Node *LC[MAX_CONJUNTOS];
    char op;
    // Garante que toda vez que chamamos a main tenhamos a lista sem lixo de memória (Importante para teste);
    for (int i = 0; i < 128; i++) {
        LC[i] = NULL;
    } 
    // O espaço antes de %c ignora espaços e quebras de linha pendentes
    while (scanf(" %c", &op) == 1) { 
        if (op == 'c') {
            int i;
            scanf("%d", &i);
            if(LC[i]!=NULL) libera_conjunto(&LC[i]); 
            LC[i] = cria_conjunto();
        } 
        else if (op == 'i') {
            int j, t, x;
            scanf("%d %d", &j, &t);
            for (int k = 0; k < t; k++) {
                scanf("%d", &x);
                insere_elemento(&LC[j], x);
            }
        } 
        else if (op == 'r') {
            int j, t, x;
            scanf("%d %d", &j, &t);
            for (int k = 0; k < t; k++) {
                scanf("%d", &x);
                remove_elemento(&LC[j], x);
            }
        } 
        else if (op == 'u') {
            int i, j, k;
            scanf("%d %d %d", &i, &j, &k);
            Node *temp = NULL; 
            cria_uniao(LC[j],LC[k],&temp); 
            if(LC[i]!=NULL) libera_conjunto(&LC[i]);
            LC[i] = temp;
        } 
        else if (op == 'n') {
            int i, j, k;
            scanf("%d %d %d", &i, &j, &k);
            Node *temp = NULL; 
            cria_intersec(LC[j],LC[k],&temp); 
            if(LC[i]!=NULL) libera_conjunto(&LC[i]);
            LC[i] = temp;
        } 
        else if (op == 'm') {
            int i, j, k;
            scanf("%d %d %d", &i, &j, &k);
            Node *temp = NULL; 
            cria_dif(LC[j],LC[k],&temp); 
            if(LC[i]!=NULL) libera_conjunto(&LC[i]);
            LC[i] = temp;
        } 
        else if (op == 'e') {
            int i, x;
            scanf("%d %d", &i, &x);
            if(verifica_pertinencia(LC[i],x)) printf("%d esta em C%d\n",x,i);
            else printf("%d nao esta em C%d\n",x,i);
            
        } 
        else if (op == 'p') {
            int i;
            scanf("%d", &i);
            imprime_conjunto(LC[i],i);
        } 
        else if (op == 't') {
            for(int j=0;j<MAX_CONJUNTOS;j++){
                libera_conjunto(&LC[j]);
            } 
            return 0;
        }
    }

    return 0;
}

    

