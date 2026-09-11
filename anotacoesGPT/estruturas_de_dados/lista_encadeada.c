# include <stdio.h>
# include <stdlib.h>
# include <string.h>
/* Nesse arquivo, focaremos na implementação de uma lista encadeada que se baseia em apenas um
struct, que cria o nosso objeto nó. Cada nó contém as informações referentes a seu respectivo elemento, além 
de um uma ponteiro que aponta para o nó seguinte */
typedef struct node {
    int idade;
    char nome[50];               
    struct node* next;      
} Node;

// Função 1: insere elemento no inicio da lista.
int insere_no_inicio(Node **lista,int idade, char nome[]){ 
    Node *novo = malloc(sizeof(Node)); // Criamos um apontador para um elemento Node    
    // Verificação se de fato o espaço foi alocado. 
    if(novo!=NULL){
        novo->idade = idade;
        strcpy(novo->nome,nome);
        /* O apontador da lista passa a apontar para o novo nó, e o apontador do novo nó será NULL*/
        novo->next = *lista; 
         // Outa forma possivel: (*novo).next = *lista;
        *lista = novo; 
        return 1; 
    }
    return 0; 
}
int insere_no_fim(Node **lista,int idade,char nome[]){
    Node *novo = malloc(sizeof(Node));
    if(novo==NULL) return 0; 
    
    novo->idade = idade;
    strcpy(novo->nome, nome);
    novo->next = NULL; // Como ele será inserido no fim, ele aponta para NULL

    //Verifica se a lista está vazia. 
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
int insere_em_algum_canto(Node **lista,int i,int idade,char nome[]){
    Node *novo = malloc(sizeof(Node));
    if(novo==NULL) return 0; 
    novo->idade = idade;
    strcpy(novo->nome, nome);
    
    if(i==0){
        novo->next = *lista;
        *lista = novo;
        return 1; 
    }
    Node *atual = *lista; 
    for(int j=0;j<i-1;j++) atual = atual->next; 
    novo->next = atual ->next;
    atual->next = novo;
    return 1; 
}

void limpa_lista(Node **lista){
    Node *proximo = NULL; 
    Node *atual = *lista;  
    while(atual->next!=NULL) {
        proximo = atual->next;
        free(atual); 
        atual = proximo; 
    }
    *lista = NULL;
}
void imprime_lista(Node *lista){
    Node *atual = lista;
    while (atual != NULL) {
        printf("Nome: %s, Idade: %d\n", atual->nome, atual->idade);
        atual = atual->next;
    }

}

int main() {
    Node* lista = NULL;
    printf("Inserindo no inicio:\n");
    insere_no_inicio(&lista,20,"Raul");
    insere_no_inicio(&lista,18,"Gbzinha");
    insere_no_inicio(&lista,6,"Nutti");
    imprime_lista(lista);
    limpa_lista(&lista);
    printf("_________________\n");
    printf("Inserindo no fim:\n");
    insere_no_fim(&lista,20,"Raul");
    insere_no_fim(&lista,18,"Gbzinha");
    insere_no_fim(&lista,6,"Nutti");
    imprime_lista(lista);
    limpa_lista(&lista);
    printf("_________________\n");
    printf("Inserindo em posições variadas:\n");
    insere_em_algum_canto(&lista,0,20,"Raul");
    insere_em_algum_canto(&lista,1,18,"Gbzinha");
    insere_em_algum_canto(&lista,2,6,"Nutti");
    insere_em_algum_canto(&lista,1,8,"Gato Benê");
    insere_em_algum_canto(&lista,3,10,"Lolota");
    imprime_lista(lista);
    limpa_lista(&lista);
    

    return 0;
}