# include <stdio.h>
# include <stdlib.h>
# include <string.h>

typedef struct node {
    double num;              
    struct node* next;      
} Node;

/*
            COMENTÁRIO SOBRE O USO DE PONTEIRO DUPLO NA FUNÇÂO QUE TIRA NÓS:
Na condiçaõ do while, verifica-se se conteúdo guardado por atual (ou seja, o apontador contido no nó atual) 
é NULL.*(atual) é o conteúdo guardado por atual, ou seja, é um apontador. *(atual)->next também é um apontador. 
Da definição do nosso struct, é *(atual)->next é um apontador para nó. Se a condição do while for satisfeita, 
então atual passa a apontar para o endereço de memória onde está o apontador para o próximo elemento (nó) da lista.  
Na abordagem anterior, a variavel de controle que percorria a lista apontava para um nó. Nesse caso, ela aponta para um apontador. 

*/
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
        int dist; // A cada iteração, dist corresponde a distancia que a variavel de controle tem que andar para chegar a nova posição a ser eleminada
        dist = pos_rm - removidos; 
        Node **atual = lista1; // A cada iteração, atual aponta para o enderço do apontador que "guarda" nossa lista
        int j = 1;   
        while(*atual!=NULL && j<dist){
            atual = &((*atual)->next);  
            j++; 
        }
        if(*atual!=NULL && j==dist) {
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
    insere_no_fim(&lista1,4);
    // Lista: 1,3,1,2,1,4  
    // Lista final:1,3,2,4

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