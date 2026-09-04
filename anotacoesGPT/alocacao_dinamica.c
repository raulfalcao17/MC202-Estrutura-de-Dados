# include <stdio.h>
# include <stdlib.h>
int main(void){
    int *numeros;
    int n;
    printf("Quantidade de inteiros: ");
    scanf("%d",&n);
    numeros = (int*)malloc(n*sizeof(int)); 
    // malloc retorna um apontador para o inicio da região de memória alocada. Caso não tenha memória, ele retorna NULL
    if(numeros==NULL) printf("Sem memória\n");
    
    for(int i=0;i<n;i++){
        printf("Número %d:\n",i+1);
        scanf("%d",numeros+i);
    }
    printf("Numeros lidos:");
    for(int i=0;i<n;i++){
        printf("%d ",*(numeros+i));
    }
    printf("\n");
    free(numeros);


}