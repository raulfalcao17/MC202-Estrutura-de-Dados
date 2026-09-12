# include <stdio.h>
# include <stdlib.h>
# include <string.h>

typedef struct node {
    double num;              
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
void copia_lista(Node **lista,Node **copia){ 
    Node *atual_original = *lista; 
    Node **ultimo = copia; 
    while(atual_original!=NULL){
        Node *novo_copia = malloc(sizeof(Node));
        if(novo_copia==NULL) return; 
        novo_copia ->num = atual_original->num; 
        novo_copia->next = NULL; 
        *ultimo = novo_copia; 
        ultimo = &(novo_copia->next); // A cada iteração, ultimo aponta para o enderenço físico de novo_copia->next
        atual_original = atual_original->next; 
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

    Node *copia = NULL;
    copia_lista(&lista,&copia);

    Node *atualp = copia;
    while (atualp!= NULL) {
        printf("%f ", atualp->num);
        atualp = atualp->next;
    }
    printf("\n");

}