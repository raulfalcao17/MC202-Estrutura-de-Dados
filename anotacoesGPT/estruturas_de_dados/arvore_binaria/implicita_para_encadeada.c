# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# define N 15

typedef struct Node{
    char letra;
    struct Node *left;
    struct Node *right; 
} Node; 

Node *encadeada(char implicita[],int inicio){
    if(inicio>=N || implicita[inicio]=='0') return NULL;
    Node *root = malloc(sizeof(Node));
    root->letra = implicita[inicio]; 
    root->left = encadeada(implicita,2*inicio+1);
    root->right = encadeada(implicita,2*inicio+2);
    return root;
}

void imprime_em_largura(Node *arvore_cartesiana,int n){
    // Para percorrer em largura, utilizamos uma fila
    Node **fila = malloc(n*sizeof(Node*)); 
    int inicio = 0;
    int fim = 0; 
    // Inicialmente, enfileiramos a raiz
    fila[fim] = arvore_cartesiana; // Na fila, colocamos no fim 
    fim++; 
    while(inicio<fim){
        int nos_no_nivel = fim - inicio;
        for(int i = 0;i<nos_no_nivel;i++){
            Node *atual = fila[inicio]; 
            inicio++; 
            printf("%c ",atual->letra); 
            if(atual->left!=NULL){
                fila[fim] = atual->left;
                fim++;  
            }
            if(atual->right!=NULL){
                fila[fim]=atual->right;
                fim++; 
            }
    }
     printf("\n");   
    }
    free(fila);
}

int main(void){
    char implicita[N] = {'r','e','y','j','a','k','q','f','0','h','n','0','0','0','s'};
    Node *arvore = encadeada(implicita,0);
    printf("------ÁRVORE-------\n");
    imprime_em_largura(arvore,11);

}