# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# define N 15 

void pega_filhos(char arvore_implicita[],int Node){
    char filho_esq = arvore_implicita[2*Node+1];
    char filho_dir = arvore_implicita[2*Node+2]; 
    printf("Filhos do nó %d: [",Node);
    if(filho_esq=='0') printf("NULL,");
    else printf("%c,",filho_esq);
    if(filho_dir=='0') printf("NULL");
    else printf("%c",filho_dir);
    printf("]\n");

    

}
void pega_pai(char arvore_implicita[],int Node){
    printf("Pai do nós %d:",Node);
    int  pos_pai = (int)((Node-1)/2);
    if(Node==0){
        printf("Raiz não tem pai\n");
        return; 
    } 
    printf("%c\n",arvore_implicita[pos_pai]);

}
int main(void){
    char arvore_implicita[N] = {'r','e','y','j','a','k','q','f','0','h','n','0','0','0','s'};
    pega_filhos(arvore_implicita,3);
    pega_pai(arvore_implicita,7);
    pega_pai(arvore_implicita,6);
    pega_pai(arvore_implicita,0);

}