# include <stdio.h>
# define N 10 

/*
                                    FILA (QUEUE):  
     Estrutura de dados que segue a lógica do FIFO (First in, first out). O primeiro a entrar é 
     o primeiro a sair. 
*/

void adicionar_na_fila(int fila[],int num,int *ptr_tamanho,int *ptr_primeiro){
    // Adicionamos "atrás" (sempre antes do primeiro) 
    int pos_primeiro = *ptr_primeiro;
    int pos_adicionada = (pos_primeiro-1+N)%N;   
    fila[pos_adicionada] = num; 
    *ptr_primeiro = pos_adicionada; 
    (*ptr_tamanho)++; 

}
void imprime_fila(int fila[],int *ptr_tamanho,int *ptr_primeiro){
    for(int i=0;i<(*ptr_tamanho);i++) printf("%d ",fila[(*ptr_primeiro+i)%N]);
    printf("\n");
}

int main(void){
    // Utilizaremos um vetor para representar uma fila
    // Em uma fila, o primeiro a entrar é o primeiro a sair
    int fila[N];
    int tamanho = 0;
    int *ptr_tamanho = &tamanho; 
    int primeiro = 0; 
    int *ptr_primeiro = &primeiro; 
    adicionar_na_fila(fila,1,ptr_tamanho,ptr_primeiro);  
    adicionar_na_fila(fila,2,ptr_tamanho,ptr_primeiro); 
    adicionar_na_fila(fila,3,ptr_tamanho,ptr_primeiro);
    adicionar_na_fila(fila,4,ptr_tamanho,ptr_primeiro);
    adicionar_na_fila(fila,5,ptr_tamanho,ptr_primeiro);
    imprime_fila(fila,ptr_tamanho,ptr_primeiro); 
    // printf("posição do primeiro = %d\n",*ptr_primeiro);


}