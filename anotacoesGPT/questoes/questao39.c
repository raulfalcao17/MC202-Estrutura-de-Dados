# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <ctype.h>

typedef struct node {
    char letra;              
    struct node* next;      
} Node;

int insere_no_fim(Node **lista,int letra,int *ptr_tamanho){
    Node *novo = malloc(sizeof(Node));
    if(novo==NULL) return 0; 
    
    novo->letra = letra;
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
void divide_lista(Node **lista,Node **lista_truncada,Node **lista_min,int *ptr_tamanho){
    int tamanho_truncado = (*ptr_tamanho)/2; 
    int pos = 0; 
    Node **atual_truncado = lista_truncada; // inicializamos com ponteiro duplo pois vamos modificar a cabeça
    Node **atual_original = lista; 
    Node **atual_min = lista_min;
    // Primeiro "criamos" a lista truncada: 
    while(pos<tamanho_truncado){
        // Criamos um nó para ser colocado na lista truncada
        Node *novo_truncado = malloc(sizeof(Node));
        novo_truncado->letra = (*atual_original)->letra; 
        novo_truncado->next = NULL; 
        // Adicionamos ele a lista e depois avançamos nossa variável de controle
        *atual_truncado = novo_truncado;
        atual_truncado = &((novo_truncado)->next); 
        // Removemos o nó original
        Node *rm_truncado = *atual_original; 
        *atual_original = rm_truncado->next; 
        free(rm_truncado); 
        pos++; 
    } 
    // Agora, criamos a lista com as minusculas restantes
    while(*atual_original!=NULL){
        // Criamos um nó para ser colocado na lista com minusculas
        Node *novo_min = malloc(sizeof(Node));
        if(islower(((*atual_original)->letra))){
            novo_min->letra = (*atual_original)->letra;
            novo_min->next = NULL; 
            *atual_min = novo_min; 
            atual_min = &((novo_min)->next); 

            // Remoção na lista original
            Node *rm_min = *atual_original;
            *atual_original = rm_min->next;
            free(rm_min);
        } else atual_original = &((*atual_original)->next);
    }

}





int main(void){
    Node *lista = NULL; 
    int *ptr_tamanho = calloc(1,sizeof(int));
    insere_no_fim(&lista,'a',ptr_tamanho);
    insere_no_fim(&lista,'e',ptr_tamanho);
    insere_no_fim(&lista,'B',ptr_tamanho);
    insere_no_fim(&lista,'c',ptr_tamanho);
    insere_no_fim(&lista,'D',ptr_tamanho);
    insere_no_fim(&lista,'A',ptr_tamanho);
    insere_no_fim(&lista,'r',ptr_tamanho);
    // Lista original inicio: a e B c D A r
    // Lista truncada: a e B 
    // Lista com minusculas: c r 
    // Lista original final: D A 
    Node *lista_truncada = NULL; // Terá tamanho (*ptr_tamanho)/2 
    Node *lista_min = NULL;
    divide_lista(&lista,&lista_truncada,&lista_min,ptr_tamanho);
    Node *atualp1 = lista_truncada;
    printf("Lista truncada:\n"); 
    while (atualp1!= NULL) {
        printf("%c ", atualp1->letra);
        atualp1 = atualp1->next;
    }
    printf("\n");
    printf("Lista com as letras minusculas restantes:\n"); 
    Node *atualp2 = lista_min;
    while (atualp2!= NULL) {
        printf("%c ", atualp2->letra);
        atualp2 = atualp2->next;
    }
    printf("\n");
    printf("Lista original com as letras que sobraram:\n"); 
    Node *atualp3 = lista;
    while (atualp3!= NULL) {
        printf("%c ", atualp3->letra);
        atualp3 = atualp3->next;
    }
    printf("\n");

}