# include <stdio.h>
# include <string.h>
# define N 20 
int xCy(char *str){
    // Abordagem usual
    int tamanho = strlen(str); 
    // Sempre na posicao meio = tamanho/2 devemos ter um C
    int meio = tamanho/2; 
    if(str[meio]!='C') return 0; 
    for(int i=0;i<meio;i++){
        if(str[i]!=str[tamanho-1-i]) return 0; 
    }
    return 1; 
}
int xCy_pilha(char *str){
    char pilha[N];
    // Até encontra o C, empilhamos
    char *atual = str; 
    int topo = 0;
    while(*atual!='C'){
            pilha[topo]=*atual;
            topo++; 
            atual++; 
    }
    // atual aponta para 'C'. 
    atual++; // Avançamos uma posição para chegar na próxima letra depois do C. A partir de agora, vamos desempilhar
    while(*atual!='\0'){
        if(*atual == pilha[topo-1]) {
            topo--;
            atual++; 
        } 
        else return 0; 
    }
    return 1; 
    
}
int main(void){
    char teste_1[N] = "ABCBA";
    char teste_2[N] = "ABABBACAABBABA";
    printf("%d\n",xCy_pilha(teste_1));
    printf("%d\n",xCy_pilha(teste_2));


    
}