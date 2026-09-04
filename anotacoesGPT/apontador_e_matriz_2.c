#include <stdio.h>
int main(void) {
int M[3][4] = {{11,12,13,14},
               {21,22,23,24},
               {31,32,33,34}};
    printf("endereço de M[0][0]%p\n",*M);  
    printf("**M %i\n",**M); // *M aponta para a primeira linha e **M aponta para o primeiro elemento da primeira linha
    printf("*M %i\n", *(M[0]));
    printf("*(*M+2) %i\n",*(*M+2));
    printf("*(&M[0][0]+2) %i\n",*(&M[0][0]+2)); 
    /*
    (&M[0][0]+2) pega o enderenço de M[0][0] 
    soma duas posicções, gerando um novo enderenço. Depois pega o valor guardado nesse endereço
    */ 
    printf("*(M[2]+1) %i\n",*(M[2]+1));
    /*
    (M[2]+1) Pega o primeiro elemento da última linha, soma uma posição e pega o valor guardado
    */ 

}