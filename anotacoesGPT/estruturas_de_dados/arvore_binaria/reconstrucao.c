# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# define N 11

typedef struct Node{
    char letra;
    struct Node *left;
    struct Node *right; 
} Node; 

Node *reconstrucao(char *sequencia_em_ordem,char *sequencia_pos_ordem,
    int in_inicio,int in_fim,int p_inicio,int p_fim){
    /*
        1. Descobrimos facilmente a raiz na sequencia pós-ordem (é o último elemento)
        2. Encontramos a posição da raiz na sequencia em ordem. Quem tiver a esquerda dela está na subárvore
        da esquerda. Quem estiver a direita, está na subárvore direita.
        3. root->left aponta para a subárvore gerada a partir da reconstrução de 0 até a posição da raiz
        4. root->right aponta para a subárvore gerada a partir da reconstrução da posição da raiz até o fim
        Para resolver, precisamos ainda controlar os indices em cada sequencia
        Na pós-ordem, sempre pegamos o último elemento do intervalo para ser a raiz
        Na em-ordem, sempre pegamos a quantidade de elementos antes/depois da raiz para saber o tamanho
        das sub-árvores direita e esquerda.
    */
    // inicio e fim se referem a indices na sequencia em pós ordem
    // Em pos-ordem, a árvore inicia vazia e o último char da sequencia é a raiz
    if(in_inicio>=in_fim) return NULL;
    Node *root = malloc(sizeof(Node));
    root->letra = sequencia_pos_ordem[p_fim-1];
    // printf("%c\n",root->letra);
    int pio = in_inicio;
    while(sequencia_em_ordem[pio]!=root->letra) pio++; 
    // No fim, pio estará na posição da raiz na sequencia em ordem
    int tamanho_sub_esquerdo = pio - in_inicio;
    root->left = reconstrucao(sequencia_em_ordem,sequencia_pos_ordem,in_inicio,pio,p_inicio,p_inicio+tamanho_sub_esquerdo);
    root->right = reconstrucao(sequencia_em_ordem,sequencia_pos_ordem,pio+1,in_fim,p_inicio+tamanho_sub_esquerdo,p_fim-1); 
    return root;
}
int calcula_quantidade_nos(Node *root){
    int num_nodes = 0; 
    if(root==NULL) return 0;
    num_nodes = 1 + calcula_quantidade_nos(root->left);
    num_nodes = num_nodes + calcula_quantidade_nos(root->right);
    return num_nodes; 
}
int calcula_quantidade_folhas(Node *root){
    // Folhas: nós que não tem filhos
    int num_folhas = 0; 
    if(root==NULL) return 0;
    if(root->left==NULL && root->right==NULL) return 1; 
    num_folhas = calcula_quantidade_folhas(root->left) + calcula_quantidade_folhas(root->right);
    return num_folhas;
    
}
int calcula_altura(Node *root){
    // Altura: comprimento do caminho mais longo da raiz até uma folha
    int altura_esq = 0; 
    int altura_dir = 0;
    if(root==NULL) return 0;
    altura_esq = 1 + calcula_altura(root->left);  
    altura_dir = 1 + calcula_altura(root->right);
    if(altura_dir>altura_esq) return altura_dir;
    return altura_esq;
    
    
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
void liberar_arvore(Node *root){
    if(root==NULL) return; 
    liberar_arvore(root->left);
    liberar_arvore(root->right);
    free(root);
}
int main(void){
    char sequencia_em_ordem[N] = "fjehanrkyqs";
    char sequencia_pos_ordem[N] = "fjhnaeksqyr";
    // RECONSTRUÇÃO A PARTIR DA SEQUENCIA EM-ORDEM E PÓS-ORDEM
    printf("------ÁRVORE-------\n"); 
    Node *arvore = reconstrucao(sequencia_em_ordem,sequencia_pos_ordem,0,N,0,N);
    imprime_em_largura(arvore,N);
    printf("------ INFORMAÇÕES ---------\n");
    printf("Quantidade de nós: %d\n",calcula_quantidade_nos(arvore));
    printf("Quantidade de folhas: %d\n",calcula_quantidade_folhas(arvore));
    printf("Altura : %d\n",calcula_altura(arvore));
    liberar_arvore(arvore);





}
