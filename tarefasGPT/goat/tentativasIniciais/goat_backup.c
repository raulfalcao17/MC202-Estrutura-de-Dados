#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#define N 300000
void alteraPalavra(char palavra[])
{
    int tamanhoPalavra = strlen(palavra);
    if (palavra[0] == 'a' || palavra[0] == 'e' || palavra[0] == 'i'
	|| palavra[0] == 'o' || palavra[0] == 'u' || palavra[0] == 'A'
	|| palavra[0] == 'E' || palavra[0] == 'I' || palavra[0] == 'O'
	|| palavra[0] == 'U') {
	palavra[tamanhoPalavra] = 'm';
	palavra[tamanhoPalavra + 1] = 'a';
	palavra[tamanhoPalavra + 2] = '\0';
    } else {
	char primeiraLetra = palavra[0];
	palavra[0] = ' ';
	palavra[tamanhoPalavra] = primeiraLetra;
	palavra[tamanhoPalavra + 1] = 'm';
	palavra[tamanhoPalavra + 2] = 'a';
	palavra[tamanhoPalavra + 3] = '\0';
	int i = 0;
	// Quando movemos a primeira letra para o fim, devemos tirar o espaço deixado no inicio
	while (palavra[i] != '\0') {
	    palavra[i] = palavra[i + 1];
	    i++;
	}
    }
    char sufixo[tamanhoPalavra + 1];	// +1 considerando o '\0'
    memset(sufixo, 'a', tamanhoPalavra);	// função de string.h que cria uma string com os mesmos chars
    sufixo[tamanhoPalavra] = '\0';	// Adiciona o terminador nulo
    strcat(palavra, sufixo);
}

int contaSomaNaFrase(char frase[])
{
    // Função que recebe uma frase e conta soma dos números que aparecem nela 
    int soma = 0;
    int i = 0;
    while (frase[i] != '\0') {
	char numero[10] = "\0";
	if (isdigit(frase[i]) != 0 && frase[i] != '\0') {
	    int j = i + 1;
	    int indiceNumero = 1;
	    numero[0] = frase[i];
	    while (isdigit(frase[j]) != 0) {
		numero[indiceNumero] = frase[j];
		indiceNumero = indiceNumero + 1;
		j = j + 1;
	    }
	    soma = soma + atoi(numero);
	    i = j;
	}
	i = i + 1;
    }
    return soma;
}

void tiraEspeciaisPalavra(char palavra[])
{
    // Verifica se tem algum digito ou caracter especial em uma palavra (!,%,@). 
    int i = 0;
    while (palavra[i] != '\0') {
	if (!isalpha(palavra[i])) {

	    int j = i;
	    // Nesse loop, jogamos a palavra da frente para a posição correta. 
	    while (palavra[j] != '\0') {
		palavra[j] = palavra[j + 1];
		j++;
	    }
	} else {
	    i = i + 1;
	}
    }
}

void tiraEspeciaisFrase(char frase[], char fraseSemEspeciais[])
{
    // Apaga da frase palavra com dígitos ou caracteres especiais 
    int indiceFrase = 0;
    while (frase[indiceFrase] != '\0') {
	char novaPalavra[205] = "";
	int indicePalavra = 0;
	while (frase[indiceFrase] != ' ' && frase[indiceFrase] != '\0') {
	    novaPalavra[indicePalavra] = frase[indiceFrase];
	    indiceFrase = indiceFrase + 1;
	    indicePalavra = indicePalavra + 1;
	}
	novaPalavra[indicePalavra] = '\0';
	if (frase[indiceFrase] == ' ') {
	    indiceFrase++;
	}

	tiraEspeciaisPalavra(novaPalavra);

	if (strlen(novaPalavra) > 0) {
	    strcat(fraseSemEspeciais, novaPalavra);
	    strcat(fraseSemEspeciais, " ");

	}
    }
}

void alteraFrase(char frase[], char novaFrase[])
{
    int indiceFrase = 0;
    while (frase[indiceFrase] != '\0') {
	char novaPalavra[205] = "";
	int indicePalavra = 0;
	while (frase[indiceFrase] != ' ' && frase[indiceFrase] != '\0') {
	    novaPalavra[indicePalavra] = frase[indiceFrase];
	    indiceFrase = indiceFrase + 1;
	    indicePalavra = indicePalavra + 1;
	}
	novaPalavra[indicePalavra] = '\0';
	// Após sairmos do loop o indiceFrase deve ser acrescido para garantir que ele não encontre um espaço e rode novamente
	if (frase[indiceFrase] == ' ') {
	    indiceFrase++;
	}
	alteraPalavra(novaPalavra);
	int tamanho = strlen(novaPalavra);
	novaPalavra[tamanho] = ' ';
	novaPalavra[tamanho + 1] = '\0';
	strcat(novaFrase, novaPalavra);
    }

}

void imprimeSaida(char frase[])
{
    int i = 0;
    while (frase[i] != '\0') {
	// Verifica se é espaço e se o próximo é o fim da string
	if (frase[i] == ' ' && frase[i + 1] == '\0') {
	    // Não faz nada, ignorando o último espaço
	} else {
	    printf("%c", frase[i]);
	}
	i++;
    }
    printf("\n");
}
void criaFrase(char frase[])
{
    int soma = contaSomaNaFrase(frase);
    char fraseInicial[500005];
    if (soma == 1) {
	sprintf(fraseInicial, "%d goat says: ", soma);
    } else {
	sprintf(fraseInicial, "%d goats say: ", soma);
    }
    // Após esse bloco if-else, o enunciado fica guardado na variável fraseInicial
    // Agora, basta alterar a frase de entrada 
    char fraseSemEspeciais[200005] = "";
    char novaFrase[500005] = "";
    tiraEspeciaisFrase(frase, fraseSemEspeciais);
    alteraFrase(fraseSemEspeciais, novaFrase);
    strcat(fraseInicial, novaFrase);
    //printf("%s\n",fraseInicial);
    imprimeSaida(fraseInicial);
}

int main()
{
    char frase[N];
    while (fgets(frase, sizeof(frase), stdin) != NULL) {
	frase[strcspn(frase, "\r\n")] = '\0';
	if (frase[0] != '\0') {
	    criaFrase(frase);
	}
    }
    return 0;

}