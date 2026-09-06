#include <stdio.h>

int main()
{
    int entradausuario;
    int quantTestes = 1;
    scanf("%d", &entradausuario);
    while (entradausuario != 0) {
	int diferencaAtual = 0;
	printf("Teste %d\n", quantTestes);
	for (int i = 0; i < entradausuario; i++) {
	    int pote2;
	    int pote1;
	    scanf("%d %d", &pote1, &pote2);
	    diferencaAtual = diferencaAtual + (pote1 - pote2);
	    printf("%d\n", diferencaAtual);
	}
	printf("\n");
	quantTestes = quantTestes + 1;

	scanf("%d", &entradausuario);
    }
    return 0;

}