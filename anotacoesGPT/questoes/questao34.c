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
int encontra_min(Node **lista){
    Node *atual = *lista; 
    int min = atual->num; 
    while(atual!=NULL){
        if((atual->num)<min) min = atual->num; 
        atual=atual->next; 
    }
    return min;
}
void tira_min(Node **lista){
    int min = encontra_min(lista);
    //1. Remove os elementos indesejados do inicio
    while(*lista!=NULL && (*lista)->num==min){
        Node *aux = *lista;
        *lista = (*lista)->next;
        free(aux); 
    }
    Node *atual = *lista; 
    while(atual!=NULL && atual->next!=NULL){
        Node *proximo = atual->next;
        if(proximo->num==min){
            Node *removido = atual ->next;
            atual->next = removido->next;
            free(removido); 
        } else atual = atual->next;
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
    // Lista: 1,1,3,1,2,1,4
    int menor = encontra_min(&lista);
    printf("O menor da lista é: %d\n",menor);
    tira_min(&lista);
    Node *atualp = lista;
    while (atualp!= NULL) {
        printf("%d ", atualp->num);
        atualp = atualp->next;
    }
    printf("\n");

}