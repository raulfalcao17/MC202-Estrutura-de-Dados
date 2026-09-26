# include <stdio.h>
# include <stdlib.h>
# include <string.h>

typedef struct node {
    int num;              
    struct node* next;      
} Node;

int insere_no_fim(Node **lista,int num){
    Node *novo = malloc(sizeof(Node));
    if(novo==NULL) return 0; 
    
    novo->num = num;
    novo->next = NULL; 
    if(*lista==NULL){
        *lista = novo; 
        return 1; 
    } else {
        Node *atual = *lista;
        while(atual->next!=NULL) atual = atual->next;
        atual->next = novo;
        return 1; 
    }
}
void tira_elemento(Node **lista,int num){
    //1. Remove os elementos indesejados do inicio
    while(*lista!=NULL && (*lista)->num==num){
        Node *aux = *lista;
        *lista = (*lista)->next;
        free(aux); 
    }
    Node *atual = *lista; 
    while(atual!=NULL && atual->next!=NULL){
        Node *proximo = atual->next;
        if(proximo->num==num){
            Node *removido = atual ->next;
            atual->next = removido->next;
            free(removido); 
        } else atual = atual->next;
    }
}
void tira_elemento1(Node **lista,int num){
    Node **atual = lista; 
    while(*atual!=NULL){
        if((*atual)->num == num){
            Node *rm = (*atual);
            (*atual) = rm->next;
            free(rm);
        } else {
            atual = &((*atual)->next);
        }
    }

}

int main(void){
    Node *lista = NULL; 
    insere_no_fim(&lista,1);
    insere_no_fim(&lista,1);
    insere_no_fim(&lista,3);
    insere_no_fim(&lista,1);
    insere_no_fim(&lista,2);
    insere_no_fim(&lista,1);
    insere_no_fim(&lista,4);

    //tira_elemento(&lista,1);
    tira_elemento1(&lista,1);
    Node *atualp = lista;
    while (atualp!= NULL) {
        printf("%d ", atualp->num);
        atualp = atualp->next;
    }
    printf("\n");
    

}