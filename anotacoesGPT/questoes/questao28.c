# include <stdio.h>
# include <stdlib.h>
# include <string.h>

typedef struct node {
    int idade;
    char nome[50];               
    struct node* next;      
} Node;

int main() {
    Node* lista = NULL;
    Node* novo = malloc(sizeof(Node));
    if(novo!=NULL){
        novo->idade = 20;
        strcpy(novo->nome,"Raul");
        novo->next = lista;
        lista = novo; 
    }
    Node* novo1 = malloc(sizeof(Node));
    if(novo1!=NULL){
        novo1->idade = 18;
        strcpy(novo1->nome,"GB");
        novo1->next = lista;
        lista = novo1; 
    }
    Node* novo3 = malloc(sizeof(Node));
    novo3->idade = 6;
    strcpy(novo3->nome,"Nunu");
    novo3->next = NULL;
    if(lista==NULL){
        lista = novo3;
    } else {
         Node *atual = lista;
    while (atual->next != NULL) {
        atual = atual->next;
    }
    atual->next = novo3;
    }


    Node *atualp = lista;
    while (atualp!= NULL) {
        printf("Nome: %s, Idade: %d\n", atualp->nome, atualp->idade);
        atualp = atualp->next;
    }
}