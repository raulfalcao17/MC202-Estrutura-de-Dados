# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# define N 50
typedef strutc Node{
    long id; 
    char visibilidade[N];
    char estado[N];
    struct Node *left;
    struct Node *right; 
    int altura = 0; 
} Node; 
// Antes das funções principais, criamos funções auxiliares para balancear a AVL
int maior(int a,int b){
    return (a>b)? a:b;
}
Node *leftRotate(Node *root){

}
Node *rightRotate(Node *root){

}
Node *rightLeftRotate(Node *root){

}
Node *leftRightRotate(Node *root){

}
Node *balancearArvore(Node *root){

}
Node *inserir(Node *root,long id,char visibilidade[],char estado[]){
    if(root==NULL){
        Node *novo = malloc(sizeof(Node));
        novo->id = id;
        strcpy(novo->visibilidade,visibilidade);
        strcpy(novo->estado,estado);
        novo->left = NULL;
        novo->right = NULL; 
        novo->altura = 0; 
        return novo; 
    }
    if(id<root->id) root->left = inserir(root->left,id,visibilidade,estado);
    else if(id>root->id) root->right = inserir(root->right,id,visibilidade,estado);

    root->altura = maior(root->left->altura,root->right->altura)+1; 
    root = balancear(root);
    return root; 

}
int procuraDocumento(Node *root,long id_procurado){
    int encontrado; 
    if(root==NULL) return 0; 
    if(id_procurado == root->id) return 1; 
    if(id_procurado<root->id) encontrado = procuraDocumento(root->left,id_procurado);
    else encontrado = procuraDocumento(root->right,id_procurdo);
    return encontrado;

}
Node *atualizaEstado(Node *root,long id_procurado,char novaVisibilidade[],char novoEstado[]){
    if(root==NULL) return root; 
    // Procuramos o nó a ser atualizado
    if(id_procurado<root->id) root->left = atualizaEstado(root->left,id_procurado,novaVisibilidade,novoEstado);
    else if(id_procurado>root->id) root->right = atualizaEstado(root->right,id_procurado,novaVisibilidade,novoEstado);
    else{
        // Se chegou aqui, encontrou!
        strcpy(root->visibilidade,novaVisibilidade);
        strcpy(root->estado,novoEstado); 
        }
    return root; 
}

void imprimeEmOrdem(Node *root){
    if(root!=NULL){
        imprimeEmOrdem(root->left); 
        printf("%ld ",root->id);
        imprimeEmOrdem(root->right);
    }

}


int main(void){

}