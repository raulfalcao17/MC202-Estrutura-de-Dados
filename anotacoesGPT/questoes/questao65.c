# include <stdio.h>
# include <stdlib.h> 
# define N 4
typedef struct{
    int *pilha;  
    int topo; 
} pilha;

typedef struct{
    pilha *S1;
    pilha *S2;
} vetor_de_pilha;

// Nessa questão, temos um vetor VP com duas pilhas (S1,S2). S1 cresce a partir de 0 e S2 a partir de N-1
vetor_de_pilha *cria_vetor(){
    vetor_de_pilha *V = malloc(sizeof(vetor_de_pilha));
    int *vetor = calloc(N,sizeof(int));
    V->S1 = malloc(sizeof(pilha));  
    V->S2 = malloc(sizeof(pilha));
    // Agora S1 e S2 "gerenciam" o mesmo vetor
    (V->S1)->pilha = vetor;
    (V->S2)->pilha = vetor;
    (V->S1)->topo = 0;
    (V->S2)->topo = N-1;    

    return V; 
}

int push_no_vetor(pilha *S,int num,vetor_de_pilha *V){   

    if (V->S1->topo > V->S2->topo) return 0; 
   if (S == V->S1) {
        (S->pilha)[S->topo] = num;
        S->topo++;
        return 1;
    } 
    else if (S == V->S2) {
        (S->pilha)[S->topo] = num;
        S->topo--;
        return 1;
    }
}
void imprime_vetor_de_pilha(vetor_de_pilha *V) {
    for (int i = 0; i < N; i++) {
        printf("%d ", V->S1->pilha[i]);
    }
    printf("\n");
}

int main(void){
   vetor_de_pilha *V = cria_vetor();
   push_no_vetor(V->S1,1,V);
   push_no_vetor(V->S1,2,V);
   push_no_vetor(V->S1,3,V);

   push_no_vetor(V->S2,1,V);
   push_no_vetor(V->S2,2,V);
   push_no_vetor(V->S2,3,V);
   push_no_vetor(V->S2,4,V);

   imprime_vetor_de_pilha(V);



}