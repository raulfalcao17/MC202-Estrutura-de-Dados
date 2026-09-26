# include <stdio.h>
# include <stdlib.h>
# include <string.h>
typedef struct node {
    int num;              
    struct node* next;      
} Node;

typedef struct list {
    Node* head;
} list;


int insere_no_fim(list* L1, int numero) {

  Node* novo = malloc(sizeof(Node));
  if (novo == NULL)
    return 0;
  novo->num = numero; 
  if (L1->head == NULL) {
    novo->next= NULL;
    L1->head = novo;
  }
  else {
    Node* p = L1->head;
    while (p->next != NULL)
      p = p->next;

    novo->next = NULL;
    p->next = novo;
  }

  return 1;
}
void imprimir(list* L1) {

  for (Node* p = L1->head ; p != NULL; p = p->next)
    printf("%d ",p->num);
   printf("\n");
}
int funcao_C(list* L){
    int removidos = 0; 
    Node *atual = L->head; 
    while(atual!=NULL && (atual->num)%2==1) atual = atual->next; 
    printf("%d\n",atual->num); // atual aponta para o nó com o primeiro par
    while(atual->next!=NULL){
        if(((atual->next)->num)%2==1){
            Node *removido = atual->next;
            atual->next = removido->next; 
            free(removido);
            removidos++;  
        } else atual = atual->next; 
    }
    return removidos;


}

int main(void){

    list *L = malloc(sizeof(list)); 
    L->head = NULL; 
    insere_no_fim(L,5);
    insere_no_fim(L,7);
    insere_no_fim(L,2);
    insere_no_fim(L,6);
    insere_no_fim(L,3);
    insere_no_fim(L,11);
    insere_no_fim(L,3);
    insere_no_fim(L,9);
    insere_no_fim(L,4);
    imprimir(L);
    int removidos_de_L = funcao_C(L);
    imprimir(L);
    printf("Quantidade de elementos removidos:%d\n",removidos_de_L);
    
}