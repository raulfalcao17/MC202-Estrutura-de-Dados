# include <stdio.h>
# include <stdlib.h>
typedef struct {
    float* data; // The array of floats.
    long first; // The index of the first element in the deque.
    long size; // The deque size.
    long cap; // The array size.
} dequef;

dequef* df_alloc(long capacity) {
   dequef *D = malloc(sizeof(dequef)); 
   D->data = calloc(capacity,sizeof(float)); 
   D->first = 0;
   D->size = 0;  
   D->cap = capacity; 
   return D; 
}



int df_push(dequef* D, float x) {
   // Alterando a logica da posição para abordagem otimizada 
   int posicao_adicionada = (D->first+D->size)%(D->cap);  
   (D->data)[posicao_adicionada] = x;
   D->size++;
   return 1;  
}

void df_print(dequef* D) {
   printf("deque (%ld): ",D->size);
   for(int i=0;i<(D->size);i++){
      printf("%.1f ",(D->data)[(D->first+i)%(D->cap)]);
   }
   printf("\n");
} 
int reverte_i(dequef *D,int i){
    // Inverte os elementos da posição i até a posicao D->size - 1 de um deque
    /* 1. inicialmente, devemos descobrir a posição que de fato a posição i representa. */
    int indice_inicial = (D->first + i)%(D->cap); 
    int indice_final = (D->first + D->size -1)%(D->cap); 
    int metade = (indice_inicial+indice_final)/2;  
    for(int i = 0; i <= (metade - indice_inicial);i++){
        int indice_troca_inicial = indice_inicial + i; 
        int indice_troca_final = indice_final - i; 
        int temp = (D->data)[indice_troca_inicial]; 
        (D->data)[indice_troca_inicial] = (D->data)[indice_troca_final];
        (D->data)[indice_troca_final] = temp; 
        
          
    }
    return (indice_final - indice_inicial + 1);

}


int main(void){
    dequef *D = df_alloc(10);
    df_push(D,1); 
    df_push(D,2); 
    df_push(D,3); 
    df_push(D,4); 
    df_push(D,5); 
    df_push(D,6); 
    df_push(D,7); 
    df_push(D,8); 
    df_print(D);
    int envolvidos = reverte_i(D,3); 
    df_print(D);
    printf("%d elementos foram envolvidos\n",envolvidos);

}
