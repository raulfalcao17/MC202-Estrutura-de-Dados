# include <stdio.h>
# include <stdlib.h> 
# define N 3
typedef struct{
    int *pilha;  
    int topo; 
} pilha;

typedef struct{
    pilha *S1;
    pilha *S2;
} vetor_de_pilha;

// Nessa questão, temos um vetor VP com duas pilhas (S1,S2). S1 cresce a partir de 0 e S2 a partir de N-1
vetor_de_pilha *cria_vetor(int topo1,int topo2){
    vetor_de_pilha *V = malloc(sizeof(vetor_de_pilha));
    V->S1 = malloc(sizeof(pilha)); 
    V->S2 = malloc(sizeof(pilha)); 
    (V->S1)->pilha = malloc(N*sizeof(int));
    (V->S2)->pilha = malloc(N*sizeof(int));
    (V->S1)->topo = 0;
    (V->S2)->topo = 2*N-1;  

    return V; 
}
void push(pilha *S,int num,int sentido){
    // Adiciona ao fim da pilha 
    (S->pilha)[S->topo] = num;
    (S->topo) = (S->topo)+sentido; 
}

int push_no_vetor(pilha **S,int num,vetor_de_pilha *V){   
   if(*S == (V->S1)){
    if((*S)->topo == N) return 0; 
    push(*S,num,1);
   }
   else {
    if((*S)->topo == N-1) return 0;
    push(*S,num,-1);
}
    return 1; 
}
void imprime_pilha(pilha *S,int inicio,int fim){
    for(int i=inicio;i<fim;i++){
        printf("%d ",(S->pilha)[i]);
    }
}
void imprime_vetor_de_pilha(vetor_de_pilha *V){
    pilha *pilha1 = (V->S1);
    pilha *pilha2 = (V->S2); 
    imprime_pilha(pilha1,0,pilha1->topo);
    imprime_pilha(pilha2,pilha2->topo+1,2*N);
    printf("topo 1: %d\n",pilha1->topo); 
    printf("topo 2: %d\n",pilha2->topo); 

    printf("\n");

}

int main(void){
   vetor_de_pilha *V = cria_vetor(0,2*N-1);
   pilha **pilha1 = &(V->S1); 
   pilha **pilha2 = &(V->S2); 
   push_no_vetor(pilha1,1,V);
   push_no_vetor(pilha1,2,V);
   push_no_vetor(pilha1,3,V);

   push_no_vetor(pilha2,1,V);
   push_no_vetor(pilha2,2,V);
   push_no_vetor(pilha2,3,V);

   imprime_vetor_de_pilha(V);



}