# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# define N 50
typedef struct Node{
    long id; 
    char visibilidade[N];
    char estado[N];
    struct Node *left;
    struct Node *right; 
    int altura; 
} Node; 

// Antes das funções principais, criamos funções auxiliares para balancear a AVL
int maior(int a,int b){
    return (a>b)? a:b;
}
int alturaNode(Node *root){
    if(root==NULL) return -1; 
    else return root->altura;
}
int calculaFatorBalanceamento(Node *root){
    if(root==NULL) return -1;
    return(alturaNode(root->left) - alturaNode(root->right));
}


Node *leftRotate(Node *root){
    Node *y = root->right; // Nó a direita da raiz da aresta a ser rotacionada
    Node *filho_y = y->left; // Filho a esquerda de 'direita'. Precisamos guardá-lo pois 'root' será seu pai no fim

    // Trocamos os apontadores: 
    y->left = root;
    root->right = filho_y; 

    // Atualizamos a altura:
    root->altura = maior(alturaNode(root->left),alturaNode(root->right))+1; 
    y->altura = maior(alturaNode(root->left),alturaNode(root->right))+1; 

    return y; 
}
Node *rightRotate(Node *root){
    Node *y = root->left; // Nó a esquerda da raiz da aresta a ser rotacionada
    Node *filho_y = y->right; // Filho a direita de 'y'. Precisamos guardá-lo pois 'root' será seu pai no fim

    // Trocamos os apontadores: 
    y->right = root;
    root->left = filho_y; 
    
    // Atualizamos a altura:
    root->altura = maior(alturaNode(root->left),alturaNode(root->right))+1; 
    y->altura = maior(alturaNode(root->left),alturaNode(root->right))+1; 

    return y; 

}
Node *rightLeftRotate(Node *root){
    // Primeiro rotacionamos a direita 
    Node *rotacao_Direita = rightRotate(root->right);
    // Depois rotacionamos a raiz desbalanceada de fato. 
    return leftRotate(root);


}
Node *leftRightRotate(Node *root){
    // Primeiro rotacionamos a esquerda 
    Node *rotacao_Esquerda = leftRotate(root->right);
    // Depois rotacionamos a raiz desbalanceada de fato. 
    return rightRotate(root);

}
Node *balancearArvore(Node *root){
    int fb = calculaFatorBalanceamento(root);
    if(fb<-1){
        // Rotação a esquerda ou direita-esquerda, depende do fb do filho
        int fbDireita = calculaFatorBalanceamento(root->right);
        if(fbDireita<=0) rightRotate(root); 
        else rightLeftRotate(root); 
    } else if(fb>1){
        // Rotação a direita ou direita-esquerda, depende do fb do filho 
        int fbEsquerda = calculaFatorBalanceamento(root->left); 
        if(fbEsquerda>=0) rightRotate(root); 
        else rightLeftRotate(root);
    }
    return root;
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
    else return root; // Valores duplicados não são válidos

    root->altura = maior(alturaNode(root->left),alturaNode(root->right))+1; 
    root = balancearArvore(root);

}
int procuraDocumento(Node *root,long id_procurado,char visibilidadeAtual[],char estadoAtual[]){
    int encontrado; 
    if(root==NULL) return 0; 
    if(id_procurado == root->id) {
        strcpy(visibilidadeAtual,root->visibilidade);
        strcpy(estadoAtual,root->estado);
        return 1;
    } 
    if(id_procurado<root->id) encontrado = procuraDocumento(root->left,id_procurado,visibilidadeAtual,estadoAtual);
    else encontrado = procuraDocumento(root->right,id_procurado,visibilidadeAtual,estadoAtual);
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
    char comando;
    Node *root = NULL; 
    int totalDocumentos = 0;  
    // Continua lendo até encontrar o comando 'f' (fim) ou o final da entrada
    while (scanf(" %c", &comando) == 1) {
        if (comando == 'f') {
            break;
        } 
        else if (comando == 'i') {
            long x;
            char nivel[50], estado[50]; 
            scanf("%ld %s %s", &x, nivel, estado);
            root = inserir(root,x,nivel,estado);
            totalDocumentos++;
        } 
        else if (comando == 'a') {
            long x;
            char nivel[N], estado[N];
            scanf("%ld %s %s", &x, nivel, estado);
            atualizaEstado(root,x,nivel,estado);
            
        } 
        else if (comando == 'b') {
            long x;
            scanf("%ld", &x);
            char visibilidadeAtual[50]; 
            char estadoAtual[50];
            int encontrado = procuraDocumento(root,x,visibilidadeAtual,estadoAtual);
            if(!encontrado) printf("%ld nao existe\n");
            else printf("%ld, %s, %s\n",x,visibilidadeAtual,estadoAtual);
            
            
        } 
        else if (comando == 'l') {
            if(totalDocumentos==0) printf("indice vazio");
            else {
                printf("documentos: ");
                imprimeEmOrdem(root);
            }
            printf("\n");
            
        } 
        else if (comando == 't') {
           printf("Ainda vai ser implementado...");
            
        }
    }

    return 0;

}
