# include <stdio.h>
# include <stdlib.h> 
# define N 20
typedef struct{
    char *fila;
    int inicio;   
    int fim; 
} fila;

/* 
Ideia da fila: uma variavel auxiliar para inicio, outra para o fim, 
pois a inserção/remoção acontecem em extremidades distintas
*/
fila *cria_fila(){
    fila *Q = malloc(sizeof(fila));
    Q->fila = malloc(N*sizeof(char));
    Q->inicio = 0; 
    Q->fim = 0;  

}

void put(fila *Q,char letra){
    // Adiciona ao fim da fila 
    (Q->fila)[Q->fim] = letra; 
    Q->fim = (Q->fim+1)%N;
}
char get(fila *Q){
    // Pega o último elemento da fila 
    char primeiro_elemento = (Q->fila)[Q->inicio];
    (Q->inicio) = (Q->inicio + 1)%N; 
    return primeiro_elemento;
}
int main() {
    fila *Q = cria_fila();
    put(Q,'E');
    put(Q,'A');
    put(Q,'S');
    printf("%c ", get(Q)); // Deve imprimir E

    put(Q,'Y');
    printf("%c ", get(Q)); // Deve imprimir A

    put(Q,'Q');
    put(Q,'U');
    put(Q,'E');
    printf("%c ", get(Q)); // Deve imprimir S
    printf("%c ", get(Q)); // Deve imprimir Y
    printf("%c ", get(Q)); // Deve imprimir Q

    put(Q,'S');
    put(Q,'T');
    printf("%c ", get(Q)); // Deve imprimir U
    printf("%c ", get(Q)); // Deve imprimir E
    printf("%c ", get(Q)); // Deve imprimir S

    put(Q,'I');
    put(Q,'O');
    printf("%c ", get(Q)); // Deve imprimir T

    put(Q,'N');
    printf("%c ", get(Q)); // Deve imprimir I
    printf("%c ", get(Q)); // Deve imprimir O
    printf("%c ", get(Q)); // Deve imprimir N

    printf("\n");
    return 0;
}