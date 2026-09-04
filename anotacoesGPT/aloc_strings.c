#include <stdio.h>
#include <stdlib.h>

void lerNomes(char **nomes, int quantNomes, int tamanhoNome)
{
    for(int i = 0; i < quantNomes; i++){
        printf("Nome %d: ", i + 1);
        fgets(nomes[i], tamanhoNome, stdin);
    }
}

void imprimeNomes(char **nomes, int quantNomes)
{
    for(int i = 0; i < quantNomes; i++){
        printf("%s", nomes[i]);
    }
}

int main(void)
{
    char **nomes;
    int quantNomes, tamanhoNome;

    printf("Quantidade de nomes: ");
    scanf("%d", &quantNomes);

    printf("Tamanho de cada nome: ");
    scanf("%d", &tamanhoNome);

    nomes = (char**)malloc(quantNomes * sizeof(*nomes));

    for(int i = 0; i < quantNomes; i++){
        nomes[i] = malloc(tamanhoNome * sizeof(char));
    }

    // Consumir o '\n' deixado pelo scanf
    getchar();

    lerNomes(nomes, quantNomes, tamanhoNome);

    imprimeNomes(nomes, quantNomes);

    // Dealocando cada string
    for(int i = 0; i < quantNomes; i++){
        free(nomes[i]);
    }

    // Dealocando o vetor de ponteiros
    free(nomes);

    return 0;
}