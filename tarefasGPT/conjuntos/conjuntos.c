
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
    Node *novo = malloc(sizeof(Node));
    if(novo==NULL) return 0; 
    
    novo->num = numero;
    novo->next = NULL;  
    if(*conjunto==NULL){
        *conjunto = novo; 
        return 1; 
    } else {
        Node *atual = *conjunto;
        while(atual!=NULL) {
            if(atual->num == numero) return 0;
            if(atual->next==NULL) break; // Se chegamos ao último elemento, para antes que chegue em NULL
            atual = atual->next;  
        }
        // Ao fim do loop, o atual aponta para o último elemento ou atual é NULL
        if(atual==NULL){
            atual->next = novo; 
        } else {
            if(atual->num == numero) return 0;
            else {
                atual->next = novo;
                return 1; 
            }
        }  
        
    }
}
Node *cria_conjunto(){
    // Deve alocar espaço na memória para um apontador para nó e inicializá-lo como NULL
    Node *conjunto = NULL;
    return conjunto; 
}
void imprime_conjunto(Node *conjunto){
    // Deve imprimir em ordem crescente (Precisamos ordenar a lista encadeada)
    Node *atual = conjunto;
    printf("{"); 
    while (atual != NULL) {
        if(atual->next==NULL) printf("%d",atual->num);
        else printf("%d, ",atual->num);
        atual = atual->next;
    }
    printf("}\n");


}
int verifica_pertinencia(Node *conjunto,int numero){
    Node *atual = conjunto;
    int achou = 0; 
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
    Node **atual_C = C; 
    Node *atual_A = A; 
    while(atual_A!=NULL){
        int elemento_em_A = atual_A->num;
        if(!verifica_pertinencia(B,elemento_em_A)){
            Node *novo_C = malloc(sizeof(Node)); 
            novo_C ->num = elemento_em_A;
            novo_C->next = NULL; 
            *atual_C = novo_C; 
            atual_C= &(novo_C->next); 
    }
    atual_A = atual_A->next; 
}
}
void cria_uniao(Node *A,Node *B,Node **C){
}
void libera_conjunto(Node **conjunto){
    Node *proximo = NULL; 
    Node *atual = *conjunto;  
    while(atual->next!=NULL) {
        proximo = atual->next;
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
        } 
        else if (op == 'u') {
            int i, j, k;
            scanf("%d %d %d", &i, &j, &k);
            LC[i] = cria_conjunto();
            cria_uniao(LC[j],LC[k],&LC[i]);
        } 
        else if (op == 'n') {
            int i, j, k;
            scanf("%d %d %d", &i, &j, &k);
            LC[i] = cria_conjunto();
            cria_intersec(LC[j],LC[k],&LC[i]);
        } 
        else if (op == 'm') {
            int i, j, k;
            scanf("%d %d %d", &i, &j, &k);
            LC[i] = cria_conjunto();
            cria_dif(LC[j],LC[k],&LC[i]);
        } 
        else if (op == 'e') {
            int i, x;
            scanf("%d %d", &i, &x);
            if(verifica_pertinencia(LC[i],x)) printf("%d esta em %d\n",x,i);
            else printf("%d nao esta em %d\n",x,i);
            
        } 
        else if (op == 'p') {
            int i;
            scanf("%d", &i);
            imprime_conjunto(LC[i]);
        } 
        else if (op == 't') {
            //for(int j=0;j<MAX_CONJUNTOS;j++){
            //    libera_conjunto(&LC[j]);
            //} 
            return 1;
        }
    }

    return 0;
}

    

