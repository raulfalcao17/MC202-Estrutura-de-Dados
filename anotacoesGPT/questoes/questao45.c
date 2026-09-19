# include <stdio.h>
# include <stdlib.h>
# include <string.h>
typedef struct node {
    int num;              
    struct node* next;      
} Node;

typedef struct list {
    Node* head;
    int tamanho; 
} list;


int insere_no_fim(list* L1, int numero) {
  Node* novo = malloc(sizeof(Node));
  if (novo == NULL)
    return 0;
  novo->num = numero; 
  if (L1->head == NULL) {
    novo->next= NULL;
    L1->head = novo;
    L1->tamanho++; 
  }
  else {
    Node* p = L1->head;
    while (p->next != NULL)
      p = p->next;

    novo->next = NULL;
    p->next = novo;
    L1->tamanho++; 
  }

  return 1;
}
void imprimir(list* L1) {

  for (Node* p = L1->head ; p != NULL; p = p->next)
    printf("%d ",p->num);
   printf("\n");
}
void funcao_C(int vetor_aux[],list *L){
    Node *atual = L->head; 
    int pos_vetor_aux = ((L->tamanho)-1);
    // Inicialmente preenchemos o vetor 
    while(atual->next!=NULL){
        vetor_aux[pos_vetor_aux] = atual->num; 
        atual=atual->next; 
        pos_vetor_aux--; 
    }
    // No fim do loop, estamos ná última posição e falta adicioná-la ao vetor
    vetor_aux[pos_vetor_aux] = atual->num;  
    // Como já estamos guardando a último posição na variavel no vetor, vamos preenchendo
    for(int i=0;i<L->tamanho;i++){
        Node *novo = malloc(sizeof(Node)); 
        novo->num = vetor_aux[i];
        novo->next = NULL; 
        atual->next = novo; 
        atual = novo; 
    }
}

int main(void){
    list *L = malloc(sizeof(list)); 
    L->head = NULL; 
    L->tamanho = 0; 
    insere_no_fim(L,1);
    insere_no_fim(L,2);
    insere_no_fim(L,3);
    insere_no_fim(L,4);
    insere_no_fim(L,5);
    insere_no_fim(L,6);
    imprimir(L);
    int tamanho_lista = L->tamanho;
    int *vetor_aux = malloc(tamanho_lista*sizeof(int));
    funcao_C(vetor_aux,L);
    //for(int i=0;i<tamanho_lista;i++) printf("%d ",vetor_aux[i]);
    imprimir(L);
    
}