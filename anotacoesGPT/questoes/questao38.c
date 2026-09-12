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
void retira_nos(Node **lista1,Node **lista2){
    Node *retirado = *lista2;
    int removidos = 0; 
    while(retirado!=NULL){
        int pos_rm = (int)retirado->num;
        int pos_at = pos_rm - removidos;
        Node **atual = lista1;
        int j = 1;   
        while(*atual!=NULL && j<pos_at){
            atual = &((*atual)->next);  
            j++; 
        }
        if(*atual!=NULL && j== pos_at) {
            Node *removido = *atual;
            *atual = removido->next;
            free(removido);
            removidos++;
        } 
        retirado=retirado->next;

         
    } 
}

int main(){
    Node *lista1 = NULL;  
    insere_no_fim(&lista1,1);
    insere_no_fim(&lista1,1);
    insere_no_fim(&lista1,3);
    insere_no_fim(&lista1,1);
    insere_no_fim(&lista1,2);
    // Lista: 1,1,3,1,2,1,4  

    Node *lista2 = NULL;  
    insere_no_fim(&lista2,2);
    insere_no_fim(&lista2,4);
    insere_no_fim(&lista2,8);
    // Tiramos o nó 2 e o 4. O nó 8 não existe na lista1.
    // Resultado final: 1 3 2 
    retira_nos(&lista1,&lista2);


    Node *atualp = lista1;
    printf("Nova lista:\n");
    while (atualp!= NULL) {
        printf("%f ", atualp->num);
        atualp = atualp->next;
    }
    printf("\n");
} 