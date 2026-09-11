#include <stdio.h>
int main(void) {
    int V[5] = {100,200,300,400,500};
    printf("V[0]: %d\n", V[0]); // 100
    printf("*V: %d\n", *V); // 100
    printf("&V[0]: %p\n", &V[0]); // 0x7ffd640f9990 (endereço na memória onde V[0] está guardado)
    printf("V: %p\n", V); // 0x7ffd640f9990
    int *ptr_terceiro = &V[2];
    int valor = ptr_terceiro[2]; 
    printf("valor a duas posições de V[2]: %d\n",valor);
return 0;
}