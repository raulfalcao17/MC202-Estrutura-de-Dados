# include <stdio.h>
# include <string.h>
# define N 50  
/*
    Ideia: 
    Para caracteres diferentes de letras ou '<', empilhamos
    Já para '>', desempilhamos até encontrar '>'
*/ 
void inverte_biblioteca(char *prateleira){
    char *atual = prateleira;  
    char pilha[N];
    int topo = 0; 
    while(*atual!='\0'){
        if(*atual!='>'){
            pilha[topo]=*atual; 
            topo++; 
        } else {
            // Se for '>', encontramos o fim de um prateleira desempilhamos até encontrar '>'
            // Utilizamos um vetor temporario para ajudar no empilhamento dos livros de uma prateleira na ordem conveniente 
            int tamanho = 0; 
            char aux[N];
            while(pilha[topo]!='<'){
                topo--; 
                aux[tamanho] = pilha[topo]; // salva na ordem invertida: tira a do topo, tira b e depois c --> aux = {a,b,c}
                tamanho++; 
            }
            // No fim do loop, pilha[topo] é '<'. Agora devemos tirar esse '<' e empilhar os valores desempilhados. 
            // Os valores empilhados estão entre topo e atual. Vamos empilhar de um modo esperto para atender as exigencias do problema
            for(int i = 0;i<tamanho;i++){
                pilha[topo] = aux[i];
                topo++;
            }
        }
        atual++; 
    }
    for(int i=0;i<topo;i++) {
        // Indice que permite imprimir invertido
        int indice_impressao = topo - i; 
        if(pilha[indice_impressao]!='<') printf("%c",pilha[indice_impressao]); 
    }
    printf("\n");
} 
int main(void){ 
    char prateleira[N] = "<z<cba>yw>"; 
    inverte_biblioteca(prateleira);

}