#include <stdlib.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>

#include "dequef.h"


/**
   Create an empty deque of floats.

   capacity is both the initial and minimum capacity.
   factor is the resizing factor, larger than 1.0.

   On success it returns the address of a new dequef.
   On failure it returns NULL.
**/
/* 
                           TORNANDO AS OPERAÇÕES O(1): 
   Em vez de deslocar os elementos nas funcões inject e eject, podemos utilizar o registro 
   first do deque que guarda a posição do primeiro elemento. Com isso, algumas funções que dependem 
   de indices terão que ser modificadas 
    
*/
dequef* df_alloc(long capacity, double factor) {
   dequef *D = malloc(sizeof(dequef)); 
   D->data = calloc(capacity,sizeof(float)); 
   D->first = 0;
   D->size = 0;  
   D->cap = capacity;
   D->mincap = capacity; 
   D->factor = factor; 
   return D; 
}
/* 
                     CRIAÇÃO DE UMA FUNÇÃO AUXILIAR DE REDIMENSIONAMENTO
Com a nova abordagem, o uso de realloc diretamente nas funções de inserção e remoção causa a quebra
da continuida de lógica. Assim, precisamos de uma função que "deserola" o novo vetor

*/
int redimensiona_circular(dequef *D,long nova_capacidade){
   float *vetor_aux = malloc(nova_capacidade*sizeof(float));
   if(vetor_aux == NULL) return 0; 
   // "Desenrolamos o vetor original", copiando os elementos na ordem correta
   for(int i=0;i<D->size;i++){
      vetor_aux[i] = (D->data)[(D->first+ i)%(D->cap)];
   }
   free(D->data);
   D->data = vetor_aux;
   D->first = 0;
   D->cap = nova_capacidade;
   return 1; 
}



/**
  Release a dequef and its data.
**/
void df_free(dequef* D) {
   if(D!=NULL){
      free(D->data);
      free(D);
}
   return; 
}



/**
   The size of the deque.
**/
long df_size(dequef* D) {
   return D->size; 
}
/**
   Add x to the end of D.

   If the array is full, it first tries to increase the array size to
   capacity*factor.

   On success it returns 1.
   If attempting to resize the array fails then it returns 0 and D remains unchanged.
**/
int df_push(dequef* D, float x) {
   if(D->size == D->cap){
      long novo_tamanho = (long) ((D->cap)*(D->factor));
      int deu_certo_redimensionar = redimensiona_circular(D,novo_tamanho);
      if(!deu_certo_redimensionar) return 0; 
   } 
   // Alterando a logica da posição para abordagem otimizada 
   int posicao_adicionada = (D->first+D->size)%(D->cap);  
   (D->data)[posicao_adicionada] = x;
   D->size++;
   return 1;  
}
/**
   Remove a float from the end of D and return it.

   If the deque has capacity/(factor^2) elements it tries to reduce the array size to
   capacity/factor.  If capacity/factor is smaller than the minimum capacity,
   the minimum capacity is used instead.  If it is not possible to resize, then
   the array size remains unchanged.

   It returns the float removed from D.
   What happens if D is empty before the call?
**/
float df_pop(dequef* D) {
   int ultima_posicao = (D->first+D->size-1)%(D->cap); 
   // Pegamos o último elemento
   float ultimo_elemento = (D->data)[ultima_posicao];
   D->size--;
   // Verificação do redimensionamento
   int comparador  = (int)((D->cap)/(D->factor*D->factor));
   if(D->size == comparador){
      long novo_tamanho = (long) ((D->cap)*(D->factor));
      if((D->cap)/D->factor < D->mincap) novo_tamanho = D->mincap;
      else novo_tamanho = (long)(D->cap)/D->factor;
      int deu_certo_redimensionar = redimensiona_circular(D,novo_tamanho);
      if(!deu_certo_redimensionar) return 0; 
   }
   return ultimo_elemento; 
}



/**
   Add x to the beginning of D.

   If the array is full, it first tries to increase the array size to
   capacity*factor.

   On success it returns 1.
   If attempting to resize the array fails then it returns 0 and D remains unchanged.
**/
int df_inject(dequef* D, float x) {
   // Verifica se está cheio.
   if(D->size == D->cap){
      long novo_tamanho = (long) ((D->cap)*(D->factor));
      int deu_certo_redimensionar = redimensiona_circular(D,novo_tamanho);
      if(!deu_certo_redimensionar) return 0; 
   }
   int pos_adicionada = (D->first - 1 + D->cap)%(D->cap);
   (D->data)[pos_adicionada] = x;
   D->first = pos_adicionada;  
   D->size ++; 
   return 1; 

}



/**
   Remove a float from the beginning of D and return it.

   If the deque has capacity/(factor^2) elements, this function tries to reduce
   the array size to capacity/factor.  If capacity/factor is smaller than the
   minimum capacity, the minimum capacity is used instead.

   If it is not possible to resize, then the array size remains unchanged.

   It returns the float removed from D.
   What happens if D is empty before the call?
**/
float df_eject(dequef* D) {
   /* Em vez de deslocar os elementos um posição para esquerda, podemos utilizar o registro 
   first do deque que guarda a posição do primeiro elemento. Futuramente, na função de impressão devemos
   alterar a lógica de iteração para garantir que a saída dê correta.  
   */
   int primeiro_elemento = (D->data)[D->first];
   D->first = (D->first + 1)%(D->cap);
   D->size--;
   // Verificação do redimensionamento
   int comparador  = (int)((D->cap)/(D->factor*D->factor));
   if(D->size == comparador){
      // resize 
   }
   return primeiro_elemento;

}



/**
   Return D[i].

   If i is not in [0,|D|-1]] what happens then?
**/
float df_get(dequef* D, long i) {
   if(i<0 || i>(D->size)-1) return -1; 
   return (D->data)[(D->first+i)%(D->cap)];
}



/**
   Set D[i] to x.

   If i is not in [0,|D|-1]] what happens then?
**/
void df_set(dequef* D, long i, float x) {
   if(i<0 || i>(D->size)-1) return; 
   (D->data)[(D->first+i)%(D->cap)] = x;

}



/**
   Print the elements of D in a single line.
**/
void df_print(dequef* D) {
   printf("deque (%ld): ",D->size);
   for(int i=0;i<(D->size);i++){
      printf("%.1f ",(D->data)[(D->first+i)%(D->cap)]);
   }
   printf("\n");
}
