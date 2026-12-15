# include <stdio.h>
# define RED 1
# define BLACK 0 
/*  IMPLEMENTANDO ÁRVORE RUBRO NEGRA */
/* Uma árvore rubro negra é equivalente a uma 'árvore rubro negra caída a esquerda'. Como a segunda forma é mais simples,
podemos implementar uma árvore rubro negra como uma árvore rubro negra caída para a esquerda, por ser mais fácil de manipular*/

typedef struct *Node ArvLLRB

struct Node{
    int valor;
    struct *Node left;
    struct *Node right;
    int cor; 
}
int cor(struct *Node H){
    if(H==NULL) return BLACK
    else return H->cor; 
} 
void trocaCor(struct *Node H){
    H->cor = !(H->cor);
    if(H->left!=NULL) H->left->cor = !(H->left->cor);
    if(H->right!=NULL) H->right->cor = !(H->right->cor);
}

// Inserção e remoção são as funções que se altera. Busca e liberação se mantém igual a Árvore binária! 
// Para corrgir inserções e remoções que violam as regras, fazemos rotações e mudanças de cor
struct *Node leftRotate(struct *Node A){
    /*
        SEGUE A MESMA LÓGICA DA ROTAÇÃO NA AVL: 
        RECEBE UM NÓ 'A', COM 'B' COMO FILHO DIREITO
        MOVE 'B' PARA O LUGAR DE 'A', A SE TORNA FILHO ESQUERDO DE 'B'
        'B' RECEBE A COR DE 'A', 'A' FICA VERMELHO
        ESSE CASO NÃO SE PRECOCUPA COM A LÓGICA DE PRIORIDADE DAS CORES!

    */
    struct *Node B = A->right;
    struct *Node C = B->left;  
    A->right = C;
    B->left = A; 
    
    B->cor = A->cor; 
    A->cor = RED; 
    return B; 
    

}
struct *Node rightRotate(struct *Node A){
    /*
        SEGUE A MESMA LÓGICA DA ROTAÇÃO NA AVL: 
        RECEBE UM NÓ 'A', COM 'B' COMO FILHO ESQUERDO
        MOVE 'B' PARA O LUGAR DE 'A', A SE TORNA FILHO DIREITO DE 'B'
        'B' RECEBE A COR DE 'A', 'A' FICA VERMELHO
        ESSE CASO NÃO SE PRECOCUPA COM A LÓGICA DE PRIORIDADE DAS CORES!

    */
    struct *Node B = A->left;
    struct *Node C = B->right;  
    A->left = C;
    B->right = A; 
    
    B->cor = A->cor; 
    A->cor = RED; 
    return B;
}

// CORREÇÃO PARA A VIOLAÇÃO DA PRIORIDADE DE CORES NA APÓS ROTAÇÕES 


int main(void){

}