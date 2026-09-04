#include <stdio.h>
#include <stdlib.h>
int f(int ** i) {
    *i = malloc ( sizeof ( int ));
        if (* i ) return 1;
        else return 0;
}
int main(void){
    int *ptr;
    int resultado = f(&ptr);
    printf("resultado: %d\n",resultado);
    free(ptr);
}