#include <stdio.h>
#include <string.h>

#define MAX_WORD 100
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
            printf("%s ",atual->palavra); 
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


int main() {
    char comando[20];
    char w[MAX_WORD];
    char x[MAX_WORD];
    int f, k;

    while (scanf("%s", comando) != EOF) {
        if (strcmp(comando, "INSERT") == 0) {
            scanf("%s %d", w, &f);
            // TODO: Inserir a palavra 'w' com freq 'f' na ABB ou atualizar a frequencia
        } 
        else if (strcmp(comando, "SEARCH") == 0) {
            scanf("%s", w);
            // TODO: Buscar a palavra 'w' na ABB e imprimir o resultado
        } 
        else if (strcmp(comando, "AUTOCOMPLETE") == 0) {
            scanf("%s %d", x, &k);
            // TODO: Buscar as 'k' palavras mais frequentes com prefixo 'x'
        } 
        else if (strcmp(comando, "DELETE") == 0) {
            scanf("%s", w);
            // TODO: Remover a palavra 'w' da ABB
        } 
        else if (strcmp(comando, "PRINT") == 0) {
            // TODO: Imprimir as palavras do dicionario em ordem lexicografica (em-ordem)
        } 
        else if (strcmp(comando, "EXIT") == 0) {
            break;
        }
    }

    // TODO: Liberar a memoria da ABB antes de finalizar

    return 0;
}