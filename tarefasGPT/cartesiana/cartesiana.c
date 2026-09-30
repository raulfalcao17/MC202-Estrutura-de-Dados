# include <stdio.h>
# include <stdlib.h>
# define tamanho 20 

typedef struct Node{
    int valor;
    struct Node *left;
    struct Node *right; 
} Node; 


// Ideia inicial: escrever a matriz na forma explicita 
Node *cartesiana(int *A,int inicio,int fim){
    // Algoritmo recursivo de construção da árvore cartesiana 
    if(inicio>=fim) return NULL;
    Node *novo = malloc(sizeof(Node)); 
    int pos_menor = inicio;
    int menor = A[inicio];
    for(int i = inicio;i<fim;i++){
        if(A[i]<menor){
            menor = A[i];
            pos_menor = i; 
        }
    }
    novo->valor = pos_menor;
    novo->left = cartesiana(A,inicio,pos_menor);
    novo->right = cartesiana(A,pos_menor+1,fim);
    printf("Nó com valor %d adicionado\n",novo->valor);
    return novo;
}
void imprime_em_largura(Node *arvore_cartesiana,int n){
    // Para percorrer em largura, utilizamos uma fila
    Node *fila[n]; 
    int inicio = 0;
    int fim = 0; 
    // Inicialmente, enfileiramos a raiz
    fila[fim] = arvore_cartesiana; // Na fila, colocamos no fim 
    fim++; 
    printf("%d\n",fila[fim-1]->valor);
    while(fim<n){
        Node *atual = fila[inicio]; // Na fila, tiramos do inicio
        inicio++; 
        if(atual->left!=NULL){
            fila[fim] = atual->left; 
            printf("%d ",fila[fim]->valor);
            fim++; 
        } 
        if(atual->right!=NULL){
            fila[fim]=atual->right;
            printf("%d ",fila[fim]->valor); 
        }
        
    }
}
int main() {
    int A[11] = {5,3,7,1,7,13,11,23,17,19,5}; 
    Node *arvore_cartesiana = cartesiana(A,0,11);
    // printf("Valor na raiz: %d\n",arvore_cartesiana->valor);
    imprime_em_largura(arvore_cartesiana,11);

}