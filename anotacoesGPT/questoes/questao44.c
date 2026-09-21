# include <stdio.h>
# include <stdlib.h>
# include <string.h>
typedef struct node {
    char *nome;  
    int cont; // Variavél auxiliar que conta os elementos válidos            
    struct node* next;      
} Node;

int insere_no_fim(Node **lista, char *nome,int qtd) {
    Node *novo = malloc(sizeof(Node));
    if (novo == NULL) return 0;
    novo->next = NULL;
    if (nome == NULL) {
        novo->nome = NULL;
        novo->cont = qtd;
    } else {
        novo->nome = malloc(strlen(nome) + 1);
        if (novo->nome != NULL) {
            strcpy(novo->nome, nome);
            novo->cont = qtd;
        }
    }
    if (*lista == NULL) *lista = novo;
    else {
        Node *atual = *lista;
        while (atual->next != NULL) {
            atual = atual->next;
        }
        atual->next = novo;
    }
    return 1;
}
void retira_sequencia_vazia(Node *lista){
    Node *atual = lista; 
    if(atual==NULL) return;
    while(atual->next!=NULL){
        if((atual->nome)==NULL && (atual->next->nome)==NULL){
            Node *removido = atual->next; 
            atual->cont = atual->cont + removido->cont; // Como removido recebe atual->next, apenas somamos ao contador de atual, o contador do proximo 
            atual->next = removido->next; 
            free(removido);
        } else atual=atual->next; 
    }

}
void imprime_lista(Node *lista) {
    Node *atual = lista;
    while (atual != NULL) {
        if (atual->nome != NULL) {
            printf("%s --> Quantidade: %d\n", atual->nome,atual->cont);
        } else {
            printf("Nome vazio --> Quantidade: %d\n",atual->cont);
        }
        atual = atual->next;
    }
}
int main(void){
    Node *A = NULL; 
    insere_no_fim(&A,"Raul",3);
    insere_no_fim(&A,"Gb",5);
    insere_no_fim(&A,NULL,1);
    insere_no_fim(&A,NULL,4);
    insere_no_fim(&A,NULL,8);
    insere_no_fim(&A,"Thay",6);
    insere_no_fim(&A,NULL,4);
    insere_no_fim(&A,NULL,2);
    insere_no_fim(&A,"Nunu",9);
    printf("LISTA INICIAL:\n");
    imprime_lista(A);
    retira_sequencia_vazia(A);
    printf("LISTA SEM NOMES VAZIOS:\n");
    imprime_lista(A);
}