# include <stdio.h>
# include <string.h>
# define N 20 
int xCy(char *str){
    int tamanho = strlen(str); 
    // Sempre na posicao meio = tamanho/2 devemos ter um C
    int meio = tamanho/2; 
    if(str[meio]!='C') return 0; 
    for(int i=0;i<meio;i++){
        if(str[i]!=str[tamanho-1-i]) return 0; 
    }
    return 1; 
}
int main(void){
    char teste_1[N] = "ABBEDCDEF";
    char teste_2[N] = "ABABBACABBABA";
    printf("%d\n",xCy(teste_1));
    printf("%d\n",xCy(teste_2));


    
}