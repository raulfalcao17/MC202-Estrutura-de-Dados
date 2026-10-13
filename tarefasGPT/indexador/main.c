# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# define N 50

int main() {
    char comando;

    // Continua lendo até encontrar o comando 'f' (fim) ou o final da entrada
    while (scanf(" %c", &comando) == 1) {
        if (comando == 'f') {
            break;
        } 
        else if (comando == 'i') {
        
            long x;
            char nivel[50], estado[50]; 
            scanf("%ld %s %s", &x, nivel, estado);
        } 
        else if (comando == 'a') {
            long x;
            char nivel[N], estado[N];
            scanf("%ld %s %s", &x, nivel, estado);
            
        } 
        else if (comando == 'b') {
            long x;
            scanf("%ld", &x);
            
            
        } 
        else if (comando == 'l') {
            imprime
            
        } 
        else if (comando == 't') {
            
        }
    }

    return 0;
}