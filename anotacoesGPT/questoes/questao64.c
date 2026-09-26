# include <stdio.h>
# include <stdlib.h> 
# define N 20
typedef struct{
    char *pilha;  
    int topo; 
} pilha;

// Pilha utiliza apenas uma variavel de controle, já que a inserção/remoção acontece apenas em uma extremidade
pilha *cria_pilha(){
    pilha *S = malloc(sizeof(pilha));
    S->pilha = malloc(N*sizeof(char));
    S->topo = 0;  

}

void push(pilha *S,char letra){
    // Adiciona ao fim da pilha 
    (S->pilha)[S->topo] = letra;
    (S->topo)++; 
}
char pop(pilha *S){
    (S->topo)--; 
    return (S->pilha)[S->topo];
}

int main() {
    pilha*S = cria_pilha();
    push(S,'E');
    push(S,'A');
    push(S,'S');
    printf("%c ", pop(S)); // Deve imprimir E

    push(S,'Y');
    printf("%c ", pop(S)); // Deve imprimir A

    push(S,'Q');
    push(S,'U');
    push(S,'E');
    printf("%c ", pop(S)); // Deve imprimir S
    printf("%c ", pop(S)); // Deve imprimir Y
    printf("%c ", pop(S)); // Deve imprimir S

    push(S,'S');
    push(S,'T');
    printf("%c ", pop(S)); // Deve imprimir U
    printf("%c ", pop(S)); // Deve imprimir E
    printf("%c ", pop(S)); // Deve imprimir S

    push(S,'I');
    push(S,'O');
    printf("%c ", pop(S)); // Deve imprimir T

    push(S,'N');
    printf("%c ", pop(S)); // Deve imprimir I
    printf("%c ", pop(S)); // Deve imprimir O
    printf("%c ", pop(S)); // Deve imprimir N

    printf("\n");
    return 0;
}