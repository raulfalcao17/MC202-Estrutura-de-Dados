# include <stdio.h>
# include <stdlib.h>

typedef struct Node{
    int valor;
    struct Node *left;
    struct Node *right; 
} Node; 


// Ideia inicial: escrever a matriz na forma explicita 
Node *cartesiana(int *A,int inicio,int fim){
    // Algoritmo recursivo de construção da árvore cartesiana 
    // Caso base:
    if(inicio>=fim) return NULL;
    // Caso genérico 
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
    // printf("Nó com valor %d adicionado\n",novo->valor);
    return novo;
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
            printf("%d ",atual->valor); 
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
// Para evitar acesso a locais de memória indevidos, é essencial criar uma função para liberar os nós das árvores criadas
void liberar_arvore(Node *root){
    if(root==NULL) return; 
    liberar_arvore(root->left);
    liberar_arvore(root->right);
    free(root);
}
int main() {
    int n;
    while (scanf("%d", &n) == 1 && n != 0) {
        int *A = (int *)malloc(n * sizeof(int));
        if (A == NULL) {
            return 1;
        }
        for (int i = 0; i < n; i++) {
            scanf("%d", &A[i]);
        }
        Node *AC = cartesiana(A,0,n);
        imprime_em_largura(AC,n);
        printf("\n");

        free(A);
        liberar_arvore(AC);
    }

}