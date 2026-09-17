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
int funcao_C(list* L,int k,int offset){
    Node* atual = L->head; // Cria-se um apontador que aponta para o mesmo lugar que o head de L 
    int pos = 0; // Vai guarda a posição do primeiro nó com a key igual a k
    while(atual!=NULL && atual->num!=k){
        atual = atual->next;  
        pos++; 
    }
    if(atual==NULL) return 0; // Chegou no fim e não encontrou! 
    Node *copia = malloc(sizeof(Node));
    if(copia==NULL) return 0;  
    copia->num = k; 
    if(pos-offset<=0) {
    // Posicionamos no inicio da lista
    copia->next = L->head;
    L->head = copia; 
    return 1;  
    }
    int posicao_copia = 0; 
    Node *atual_p = L->head; 
    while(posicao_copia != (pos-offset-1)) {
        atual_p = atual_p -> next;  
        posicao_copia ++ ;
    }
    copia->next = atual_p->next;
    atual_p->next = copia; 
    return 1; 

}



int main(void){

    list *L = malloc(sizeof(list)); 
    L->head = NULL; 
    insere_no_fim(L,5);
    insere_no_fim(L,4);
    insere_no_fim(L,2);
    insere_no_fim(L,1);
    insere_no_fim(L,3);
    insere_no_fim(L,4);
    imprimir(L);
    funcao_C(L,1,3);
    imprimir(L);
}