# include <stdio.h>
# include <string.h>
# include <stdlib.h>
//Criar o struct Contato 
typedef struct{
    char nome[55];
    char endereco[105];
    char telefone[20];
    char aniversario[10];
} Contato;

void imprimir(Contato listaContatos[],int *ptrContatos){
    printf("Listagem:\n"); 
    int achou = 0;
    for(int i=0;i<*ptrContatos;i++){
            printf("(%d) %s\t%s\t%s\t%s\n",
                    i+1,listaContatos[i].nome,
                    listaContatos[i].endereco,listaContatos[i].telefone,
                    listaContatos[i].aniversario);
                achou = 1;  
            }
    if(!achou) printf("Nenhum contato.\n");
    printf("\n");

}
void inserir(Contato listaContatos[],Contato c,int *ptrContatos){
    listaContatos[*ptrContatos] = c;
}
int remover(Contato listaContatos[],char nome[],int *ptrContatos){
    int numerosRemovidos = 0; 
    for(int i=0;i<*ptrContatos;i++){
        if( strcmp(listaContatos[i].nome, nome) == 0){
            for(int j=i;j<*ptrContatos-1;j++){
                listaContatos[j] = listaContatos[j+1];
            }
            (*ptrContatos)--;
            numerosRemovidos++; 
            i--; 
            }
    }
    return numerosRemovidos;
}
void buscar(Contato listaContato[],char nome[],int *ptrContatos){
    printf("Resultado da busca:\n");
    int achou = 0;
    int indice = 1;  
    for(int i=0;i<*ptrContatos;i++){
        if(strstr(listaContato[i].nome, nome) != NULL){
                    printf("(%d) %s\t%s\t%s\t%s\n",
                    indice,listaContato[i].nome,
                    listaContato[i].endereco,listaContato[i].telefone,
                    listaContato[i].aniversario);
            achou=1; 
            printf("\n");
        }
        indice++;  
}
    if(achou==0) printf("Nenhum contato.\n\n");

}
void finalizar(){
    exit(0);
}

int main(void) {
    Contato listaContatos[10010];
    char entrada[105];
    int numeroContatos=0;
    int *ptrContatos = &numeroContatos;  

    while (scanf("%104s", entrada) == 1) {

        if (strcmp(entrada, "i") == 0) {
            Contato c;

            scanf(" %54[^\n]", c.nome);
            scanf(" %104[^\n]", c.endereco);
            scanf(" %19[^\n]", c.telefone);
            scanf(" %9[^\n]", c.aniversario);

            inserir(listaContatos, c, ptrContatos);
            (*ptrContatos)++;

            printf("Contato para %s inserido.\n\n", c.nome);

        } else if (strcmp(entrada, "r") == 0) {
            char nomeRemovido[55];

            scanf(" %54[^\n]", nomeRemovido);

            int removidos = remover(
                listaContatos,
                nomeRemovido,
                ptrContatos
            );
            printf(
                "Contatos de %s removidos: %d.\n\n",
                nomeRemovido,
                removidos
            );

        } else if (strcmp(entrada, "b") == 0) {
            char nomeProcurado[55];

            scanf(" %54[^\n]", nomeProcurado);

            buscar(
                listaContatos,
                nomeProcurado,
                ptrContatos
            );

        } else if (strcmp(entrada, "p") == 0) {
            imprimir(listaContatos, ptrContatos);

        } else if (strcmp(entrada, "f") == 0) {
            finalizar();
            break;
        }
    }

    return 0;
}