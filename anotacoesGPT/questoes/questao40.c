# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <ctype.h>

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
void cria_intersec(Node *A,Node *B,Node **C){
    /* A ideia, não muito otimizada, é percorrer cada elemento do menor conjunto e 
       ver se encontramos no conjunto maior */
        Node *atual_A = A; // Ponteiro simples já que queremos apenas ler e não alterar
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



int main(void){
    // Suponha sempre que B tem mais elementos que A. 
    Node *A = NULL;
    int *ptr_tamanho_A = calloc(1,sizeof(int));
    Node *B = NULL;
    int *ptr_tamanho_B = calloc(1,sizeof(int));
    Node *C = NULL;  
    insere_no_fim(&A,3);
    insere_no_fim(&A,1);
    insere_no_fim(&A,2);
    insere_no_fim(&A,4);
    // A = {1,3,2,4}
    insere_no_fim(&B,5);
    insere_no_fim(&B,1);
    insere_no_fim(&B,2);
    insere_no_fim(&B,3);
    insere_no_fim(&B,8);
    insere_no_fim(&B,5);
    // B = {5,1,2,3,8,4}
    // C = A inter B = {1,2,3}


    cria_intersec(A,B,&C);

    Node *atualp = C;
    while (atualp!= NULL) {
        printf("%d ", atualp->num);
        atualp = atualp->next;
    }
    printf("\n");
}
