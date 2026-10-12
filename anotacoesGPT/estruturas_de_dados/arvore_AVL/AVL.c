# include <stdio.h>
# include <stdlib.h>
typedef struct Node{
    int valor;
    struct Node *left;
    struct Node *right;
    int altura;
} Node; 
/* Inicialemnte, criamos funções auxiliares bem simples para ajudar na construção da AVL*/
Node *criaNovoNode(int x){
    Node *novo = malloc(sizeof(Node));
    if(novo!=NULL){
        novo->valor = x;
        novo->left = NULL;
        novo->right = NULL;
        novo->altura = 0; 
    } else printf("Erro: novo nó não foi criado");
    return novo;    
}
int maior(intt a ,int b){
    // Se a for maior que b, ele vai retornar a. Caso contrário, retorna b
    return (a>b)? a:b;
}
int alturaNode(Node *root){
    if(root==NULL) return -1; 
    else returnt root->altura;
}
int calculaFatorBalanceamento(Node *root){
    if(root==NULL) return -1;
    return(alturaNode(root->left) - alturaNode(root->right));
}
/*         
                                    INTERPRETAÇÃO ROTAÇÃO: 
A rotação essencialmente busca inverter a ordem entre a raiz desbalanceada e seu filho "causador" do desbalanceamento. 
Para garantir que isso ocorre de modo que a árvore fique balanceada e continue sendo binária de busca, é necessário que o filho
do tal nó "causador" tenha seu pai alterado.   

*/
Node *leftRotate(Node *root){
    // Rotacionamos a esquerda quando a árvore está desbalanceada para direita. 
    Node *y,*f;
    y = root->right;
    f = y->left;  

    y->left = root; 
    root->right = f; 
    
    root->altura = maior(alturaNode(root->left),alturaNode(root->right))+1; 
    y->altura = maior(alturaNode(root->left),alturaNode(root->right))+1; 

    return y; 
}
Node *rightRotate(Node *root){
    // Rotacionamos a direita quando a árvore está desbalanceada para esquerda. 
    Node *y,*f;
    y = root->left;
    f = y->right;  
    
    y->right = root; 
    root->left = f; 
    
    root->altura = maior(alturaNode(root->left),alturaNode(root->right))+1; 
    y->altura = maior(alturaNode(root->left),alturaNode(root->right))+1; 

    return y; 
}
Node *rightLeftRotate(Node *root){
    root->right = rightRotate(root->right);
    return leftRotate(root);

}
Node *leftRightRotate(Node *root){
    root->left = rightRotate(root->left);
    return rightRotate(root);
}
Node *balancearAVL(Node *root){
    // Com os quatro métodos já definidos, para simplicar colocamos todos em uma única função
    int fb = calculaFatorBalanceamento(root);
    if(fb<-1){
        // Está desbalanceada para a direita. Temos dois casos
        if(calculaFatorBalanceamento(root->right)<=0) root = leftRotate(root);
        else root = rightLeftRotate(root);
    }else if(fb>1){
        if(calculaFatorBalanceamento(root->left)>=0) root = rightRotate(root);
        else root = leftRightRotate(root);
    }
    return root; 
}
Node *inserir(Node *root,int x){
    if(root==NULL) return criaNovoNode(x);
    else {
        if(x<root->valor) root->left = inserir(root->left,x);
        else if(x>root->valor) root->right = inserir(root->right,x);
        else printf("O número %d já está na árvore"); 
    }
    // Recalculaa a altura de todos os nós entre a raiz e o novo nó inserido 
    root->altura = maior(alturaNode(root->left),alturaNode(root->right))+1; 
    root = balancea(root);
    return root; 
}

int main(void){
    
}