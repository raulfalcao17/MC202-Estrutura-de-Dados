# include <stdio.h>
# include <stdlib.h>
// Struct que representa um elemento da matriz VC
typedef struct{
    int i;
    int j;
    int x;
} Elemento; 

int comparar_por_linha(const void *a, const void *b) {
    const Elemento *elemento1 = a;
    const Elemento *elemento2 = b;
    
    if (elemento1->i < elemento2->i) return -1;
    if (elemento1->i > elemento2->i) return 1;

    if (elemento1->j < elemento2->j) return -1;
    if (elemento1->j > elemento2->j) return 1;

    return 0;
}

void criaVetorCoordenadas(Elemento VC[],int k){
    for (int i=0;i<k;i++){
            int num1,num2,num3;
            scanf(" %d %d %d",&num1,&num2,&num3); 
            VC[i].i = num1;
            VC[i].j = num2;
            VC[i].x = num3;
    }
}
void criaVetorR(int R[],Elemento VC[],int k){ 
    // Talvez só precisemos criar até a linha do VC[k].i
    // Loop que percorre as linhas de e verifica se está no vetor de coordenadas. 
    // Por exemplo, a linha 2 não está em nenhum elemento do vetor VC e, portanto, deve receber
    // o valor da linha anterior 
    int pR = 1;
    int j = 0;
    while(j<k){
        if((pR-1)==VC[j].i){
            R[pR]++;
            j++; 
        }else if(pR-1<VC[j].i){ 
            R[pR] = R[pR] + R[pR-1];
            pR++;
        } 
    }
    // Ao fim do loop, quando j++ chega em k, o loop para e o último elemento de R (guardado na posição pR) 
    // não é somado com o anterior. Por isso,devemos implementar essa adição manualmente:
    R[pR] = R[pR] + R[pR-1]; 
}
int recuperaElemento(int i,int j,int A[],int C[],int R[],int linhaMaxima){
    if(i>linhaMaxima) return 0 ;
    if(R[i]==R[i+1]) return 0; 
    else{
        // Criamos indices para fazer a busca de j em C
        int indiceInicial = R[i]; 
        int indiceFinal = R[i+1];
        for(int k = indiceInicial; k<indiceFinal;k++){
            if(C[k]==j) return A[k];
        } 
        return 0; 
    }  
}         
int main (void){
    int k;
    scanf("%d",&k);
    Elemento  *VC = malloc(k*sizeof(Elemento));
    int *A = malloc(k*sizeof(int));
    int *C = malloc(k*sizeof(int));
    if(VC==NULL || A== NULL || C==NULL){
        free(VC);
        free(A);
        free(C);
        exit(1);
    }
    criaVetorCoordenadas(VC,k);
    qsort(VC,k,sizeof(Elemento),comparar_por_linha);
    int linhaMaxima = VC[k-1].i; 
    for(int indice=0;indice<k;indice++){
        A[indice] = VC[indice].x;
        C[indice] = VC[indice].j;  
    }
    int tamanho_R = linhaMaxima + 2; 
    int *R = malloc((tamanho_R) * sizeof *R);
    for(int i=0;i<tamanho_R;i++){
        R[i] = 0;
    }
    criaVetorR(R,VC,k);
    int indiceLinha = 0;
    int indiceColuna = 0; 
    while(1){
        scanf("%d %d",&indiceLinha,&indiceColuna); 
        int resultado = recuperaElemento(indiceLinha,indiceColuna,A,C,R,linhaMaxima); 
        if(!(indiceLinha==-1 && indiceColuna==-1)) printf("(%d,%d) = %d\n",indiceLinha,indiceColuna,resultado);
        else break;
    }
    free(A);
    free(C);
    free(R);
    free(VC);
}
    

