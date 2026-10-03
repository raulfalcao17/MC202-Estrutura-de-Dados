# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# define N 15 

void pre_ordem_implicita(char arvore_implicita[],int inicio){
    if(inicio>=N || arvore_implicita[0]=='0') return; 
    printf("%c",arvore_implicita[inicio]);
    pre_ordem_implicita(arvore_implicita,2*inicio+1);
    pre_ordem_implicita(arvore_implicita,2*inicio+2);
}
int main(void){
    char arvore_implicita[15] = {'r','e','y','j','a','k','q','f','0','h','n','0','0','0','s'};
    pre_ordem_implicita(arvore_implicita,0);
    printf("\n");

}