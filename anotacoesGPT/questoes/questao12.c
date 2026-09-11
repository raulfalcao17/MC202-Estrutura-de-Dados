# include <stdio.h>
# include <string.h>
# include <stdlib.h>

char * duplica ( const char * p ) {
    char * q = (char*)malloc(10*sizeof(char));
    // Erro 1: ponteiro inicilializado, mas nenhum espaço de memória foi alocado para ele
    strcpy (q , p );
    return q;
}
char * dobraPalavra( const char *p){
    /*Função que "dobra" uma string. Ex.: "amor" vira "amoramor"*/
    char * q = (char*)malloc(20*sizeof(char));
    strcpy (q , p );
    int tamanhoPalavra = strlen(p);
    int i = 0;
    while(*p!='\0'){
        q[tamanhoPalavra+i] = *p;
        p++;
        i=i+1; 
    }
    return q;
}

int main(void){
    char origem[10] = "raul";
    //char *destino = = duplica(origem);
    //printf("%s\n",destino);
    char *palavraDobrada = dobraPalavra(origem);
    printf("%s\n",palavraDobrada);
    

    

}