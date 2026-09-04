# include <stdio.h>
# include <math.h>
void atualizar(int V[], int R[],int i,int x,int tamanho_R){
    // Para não ficar repetindo a criação de R, atualizamos ele logo aqui
    int bloco_I = i/tamanho_R;
    R[bloco_I] = R[bloco_I] - V[i] + x; 
    V[i] = x; 
}
void criaVetorR(int V[],int R[],int tamanhoVetor){
  int tamanho_R = (int)ceil(sqrt(tamanhoVetor));
  int posicao_V = 0; 
  while(posicao_V<tamanhoVetor){
    int posicao_em_R = posicao_V/tamanho_R; 
    R[posicao_em_R] = R[posicao_em_R] + V[posicao_V];
    posicao_V = posicao_V+1;  
  }
} 
int Somar(int V[],int R[],int tamanho_R,int i,int j){
    int bloco_I = i/tamanho_R;// indica em qual bloco (0 a r-1) de R está o índice i
    int bloco_J = j/tamanho_R; // indice em qual bloco de R (0 a r-1) está o indice j 
    int soma = 0;
    if(bloco_I!=bloco_J){
    // Pegamos agora a apenas de blocos completos (blocos_I+1 até blocos_J-1)
    for(int k = bloco_I+1;k<bloco_J;k++){
        soma = soma + R[k]; 
    }
    // Basta agora pegar os faltantes em V
    int finalBloco_I = tamanho_R*(bloco_I+1); 
    int inicioBloco_J = tamanho_R*bloco_J; 
    for(int k=i;k<finalBloco_I;k++){
        soma = soma + V[k]; 
    }
    for(int k=inicioBloco_J;k<=j;k++){
        soma = soma + V[k];
    }
    }else{
        for(int k=i;k<=j;k++){
            soma = soma+V[k]; 
    }
}
    return soma;
}

int main(){
    // Entradas iniciais
    int n; 
    scanf("%d",&n);
    int V[n]; 
    for(int i = 0;i<n;i++){
        scanf("%d",&V[i]);
    }
     int tamanho_R = (int)ceil(sqrt(n));
     int R[tamanho_R]; 
     for(int i=0;i<tamanho_R;i++){
        R[i]=0; 
    }   
    criaVetorR(V,R,n); // Altera o vetor R da forma como enunciado pelo problema
    char operacao;
    int i,j;
    while(scanf(" %c %d %d", &operacao, &i, &j) == 3) {
     // Devemos colocar um espaço antes do %c para limpar a entrada e não bugar
        if(operacao=='s')printf("%d\n",Somar(V,R,tamanho_R,i,j));
        else atualizar(V,R,i,j,tamanho_R); 
    }



}