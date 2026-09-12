# include <stdio.h>
# include <stdlib.h>
# include <string.h>

typedef struct node {
    double num;              
    struct node* next;      
} Node;

int insere_no_fim(Node **lista,int num,int *ptr_tamanho){
    Node *novo = malloc(sizeof(Node));
    if(novo==NULL) return 0; 
    
    novo->num = num;
    novo->next = NULL; 
    if(*lista==NULL){
        *lista = novo;
        *ptr_tamanho=*ptr_tamanho+1; 
        return 1; 
    } else {
        Node *atual = *lista;
        while(atual->next!=NULL) atual = atual->next;
        atual->next = novo;
        *ptr_tamanho=*ptr_tamanho+1;
        return 1; 
    } 
}
double *copia_lista_para_vetor(Node **lista, int tamanho_vetor){
    Node *atual = *lista; 
    double *V = malloc(tamanho_vetor*sizeof(double));
    int posicao_vetor = 0; 
    while(atual!=NULL){
        V[posicao_vetor] = atual->num; 
        atual=atual->next; 
        posicao_vetor++; 
    }
    return V;

}




int main(void){
    Node *lista = NULL;  
    int *ptr_tamanho = calloc(1,sizeof(int));
    insere_no_fim(&lista,1,ptr_tamanho);
    insere_no_fim(&lista,1,ptr_tamanho);
    insere_no_fim(&lista,3,ptr_tamanho);
    insere_no_fim(&lista,1,ptr_tamanho);
    insere_no_fim(&lista,2,ptr_tamanho);
    insere_no_fim(&lista,1,ptr_tamanho);
    insere_no_fim(&lista,4,ptr_tamanho);
    // Lista: 1,1,3,1,2,1,4  
    printf("Tamanho do vetor: %d\n",*ptr_tamanho); 
    double *V = copia_lista_para_vetor(&lista,*ptr_tamanho);
    
    for(int i=0;i<(*ptr_tamanho);i++) printf("%f ",V[i]); 
    printf("\n");

}