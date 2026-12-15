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
// 1. Caminho SEMPRE à esquerda (ignorando folhas)
void caminho_esq(Node *root) {
    if (root == NULL || ehFolha(root)) return;

    printf("%d ", root->num);

    // Anda estritamente para a esquerda, conforme o enunciado
    caminho_esq(root->left);
}

// 2. Imprime todas as folhas da esquerda para a direita
void caminho_folhas(Node *root) {
    if (root == NULL) return;

    if (ehFolha(root)) {
        printf("%d ", root->num);
        return;
    }

    caminho_folhas(root->left);
    caminho_folhas(root->right);
}

// 3. Caminho SEMPRE à direita em ordem inversa (ignorando folhas)
void caminho_dir(Node *root) {
    if (root == NULL || ehFolha(root)) return;

    // Anda estritamente para a direita primeiro
    caminho_dir(root->right);

    // Imprime na volta da pilha (ordem inversa)
    printf("%d ", root->num);
}

// --- FUNÇÃO PRINCIPAL ---
void envoltoria(Node *root) {
    if (root == NULL) return;

    // 1. Raiz
    printf("%d ", root->num);

    if (ehFolha(root)) return;

    // 2. Caminho sempre à esquerda, folhas e caminho sempre à direita
    caminho_esq(root->left);
    caminho_folhas(root);
    caminho_dir(root->right);
    printf("\n");
}
int main(void){
    Node *root = NULL;
    root = inserir(root,43);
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
    envoltoria(root);
}
