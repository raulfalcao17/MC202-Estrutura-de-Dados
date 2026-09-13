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
    /* Uma abordagem utilizando ponteiro duplo permite que não precisemos verificar o numero
    guardado no próximo que a nossa variável de controle aponta. Com essa abordagem, não precisamos mais
    separar o caso em que tiramos o elemento inicial da nossa lista*/
    Node **atual = lista; 
    /*Aponta para o apontador de cada nó agora, e *atual (o contéudo guardado por atual) é um ponteiro, 
    e pode ter sua validade verificada na condição do loop*/
    while(*atual!=NULL){
        if((*atual)->num==min){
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