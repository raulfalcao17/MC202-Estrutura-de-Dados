
# include <stdio.h>
# define N 10 

/*
                                    PILHA(STACK):  
     Estrutura de dados que segue a lógica do FIFO (Last in,first). O último a entrar é o primeiro a sair. 
*/
void adicionar_na_pilha(int pilha[],int num,int *ptr_topo){
    int pos = *ptr_topo+1; 
    pilha[pos] = num; 
    (*ptr_topo)++; 
}
void imprime_na_pilha(int pilha[],int *ptr_topo){
    for(int i=0;i<(*ptr_topo+1);i++) printf("%d ",pilha[i]);
    printf("\n");
}
int main(void){
    int pilha[N];
    int topo = -1; 
    int *ptr_topo = &topo; 
    adicionar_na_pilha(pilha,1,ptr_topo);  
    adicionar_na_pilha(pilha,3,ptr_topo); 
    adicionar_na_pilha(pilha,2,ptr_topo);
    imprime_na_pilha(pilha,ptr_topo); 

}