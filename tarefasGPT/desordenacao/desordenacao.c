# include <stdio.h>
# include <string.h>
# include <stdlib.h>
typedef struct {
    char sequencia[55]; 
    int desordem; 
} Sequencia; 

void contaDesordem(Sequencia *ptrSeq,int tamanhoSequencia){
    
    for(int i=0;i<(tamanhoSequencia-1);i++){
        int contador = 0; 
        for(int j=i+1;j<tamanhoSequencia;j++){
            if((ptrSeq->sequencia)[j]<(ptrSeq->sequencia)[i]) contador ++; 
        }
        ptrSeq->desordem = ptrSeq->desordem + contador; 
    } 
}
int comparar_por_desordem(const void *a, const void *b) {
    const Sequencia *seq1 = a;
    const Sequencia *seq2 = b;
    
    if (seq1->desordem < seq2->desordem) return -1;
    if (seq1->desordem > seq2->desordem) return 1;

    if (seq1->desordem < seq2->desordem) return -1;
    if (seq1->desordem > seq2->desordem) return 1;

    return 0;
}



int main(void){
    int C; // Quantidade de conjuntos
    scanf("%d",&C);
    for(int cont = 0;cont<C;cont++){
        int j, k;
        scanf("%d %d", &j, &k);
        Sequencia MS[k]; // MS = matriz de sequencias 
        for(int i=0;i<k;i++){
            Sequencia s;
            s.desordem = 0; 
            Sequencia *ptrSeq = &s;  
            scanf("%s",s.sequencia); 
            contaDesordem(ptrSeq,j);
            MS[i] = s;
        }
        qsort(MS,k,sizeof(Sequencia),comparar_por_desordem);
        for(int i=0;i<k;i++){
            printf("%s\n",MS[i].sequencia);
        }
            printf("\n");
        }
}