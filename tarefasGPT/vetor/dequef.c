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
   // Dentro da definição do struct, temos o tamanho do deque total e o tamanho do struct.
   // O primeiro é verificar se o deque está cheio
   if(D->size == D->cap){
      int novo_tamanho = (int) ((D->cap)*(D->factor)); 
      float *temp = realloc(D->data,novo_tamanho*sizeof(float));
      if(temp==NULL) return 0; 
      D->data = temp; 
      D->cap = (int)((D->cap)*(D->factor));
   } 
   // Porque está indo para o final? 
   int posicao_adicionada = D->size;  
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
   int ultima_posicao = D->first + D->size - 1; 
   // Pegamos o último elemento
   float ultimo_elemento = (D->data)[ultima_posicao];
   (D->data)[ultima_posicao] = 0; 
   D->size--;
   // Verificação do redimensionamento
   int comparador  = (int)((D->cap)/(D->factor*D->factor));
   if(D->size == comparador){
      int novo_tamanho; 
      if((D->cap)/D->factor < D->mincap) novo_tamanho = D->mincap;
      else novo_tamanho = (int)(D->cap)/D->factor;
      float *temp = realloc(D->data,novo_tamanho*sizeof(float));
      if(temp==NULL) return 0; 
      D->data = temp; 
      D->cap = novo_tamanho;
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
   // Verifica se está cheio. Precisamos ver se dá para empurrar todo mundo para a direita
   int final = D->size + 1; 
   if(D->size == D->cap || final == D->cap){
      int novo_tamanho = (int) ((D->cap)*(D->factor)); 
      float *temp = realloc(D->data,novo_tamanho*sizeof(float));
      if(temp==NULL) return 0; 
      D->data = temp; 
      D->cap = (int)((D->cap)*(D->factor));
   }
   for(int i = D->size;i>=0;i--){
      (D->data)[i+1] = (D->data)[i]; 
   }
   (D->data)[0] = x; 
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
   // Pegamos o primeiro elemento
   float primeiro_elemento = (D->data)[0];
   for(int i = 0;i<(D->size);i++){
      (D->data)[i] = (D->data)[i+1]; 
   }
   D->size--;
   // Verificação do redimensionamento
   int comparador  = (int)((D->cap)/(D->factor*D->factor));
   if(D->size == comparador){
      int novo_tamanho; 
      if((D->cap)/D->factor < D->mincap) novo_tamanho = D->mincap;
      else novo_tamanho = (int)(D->cap)/D->factor;
      float *temp = realloc(D->data,novo_tamanho*sizeof(float));
      if(temp==NULL) return 0; 
      D->data = temp; 
      D->cap = novo_tamanho;
   }
   return primeiro_elemento;

}



/**
   Return D[i].

   If i is not in [0,|D|-1]] what happens then?
**/
float df_get(dequef* D, long i) {
   if(i<0 || i>(D->size)-1) return -1; 
   return (D->data)[i];
}



/**
   Set D[i] to x.

   If i is not in [0,|D|-1]] what happens then?
**/
void df_set(dequef* D, long i, float x) {
   if(i<0 || i>(D->size)-1) return; 
   (D->data)[i] = x;

}



/**
   Print the elements of D in a single line.
**/
void df_print(dequef* D) {
   printf("deque (%d): ",D->size);
   for(int i=0;i<(D->size);i++){
      printf("%.1f ",(D->data)[i]);
   }
   printf("\n");
}
