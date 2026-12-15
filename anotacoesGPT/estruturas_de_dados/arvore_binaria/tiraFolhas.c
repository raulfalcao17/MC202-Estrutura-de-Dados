# include <stdio.h>
# include <stdlib.h>
typedef struct Node{
    int num;
    struct Node *left;
    struct Node *right; 
} Node; 

Node *inserir(Node *root,int x){
    if(root==NULL){
        Node *novo = malloc(sizeof(Node));
        novo->num = x;
        novo->left = NULL;
        novo->right = NULL; 
        return novo;
    }
    if(x<root->num) root->left = inserir(root->left,x);
    else root->right = inserir(root->right,x);
    return root;
}
Node *removeFolhas(Node *root,int *quant_removidos){
    if(root == NULL) return 0;
    if(root->left == NULL && root->right==NULL){
        free(root); 
        (*quant_removidos)++; 
        return NULL; 
    }
    root->left = removeFolhas(root->left,quant_removidos); 
    /* Perceba que, quando chega em uma folha, o segundo if de cima retorna NULL e, com isso 
       o filho esquerdo do pai (root da iteração anterior) é atualizado para NULL. 
       Mesma ideia vale quando uma folha é a filha da direita de um nó
    */
    root->right = removeFolhas(root->right,quant_removidos);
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
            printf("%d ",atual->num); 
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
    Node *root = NULL;
    root =inserir(root,43);
    root =inserir(root,29);
    root =inserir(root,89);
    root =inserir(root,17);
    root =inserir(root,11);
    root =inserir(root,19);
    root =inserir(root,23);
    root =inserir(root,7);
    root =inserir(root,95);
    root =inserir(root,70);
    root =inserir(root,59);
    root =inserir(root,73);
    root =inserir(root,96);
    // imprime_em_largura(root,13);
    int *quant_removidos = calloc(1,sizeof(int)); 
    Node *na = removeFolhas(root,quant_removidos);
    imprime_em_largura(na,8); 
    printf("Folhas removidas: %d\n",*quant_removidos);
} 