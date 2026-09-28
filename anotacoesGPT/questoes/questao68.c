# include <stdio.h>
# include <string.h>
# include <stdlib.h>
# include <ctype.h>
# define N 100

/*
    Ideia: 
    1. Usar duas pilhas(uma para as operações (SO) e outra para os números(SN))
    2. Tratamento durante a leitura:
        2.1.: Se for número, empilha em SN
        2.2.: Se for operação, empilha em SO
        2.3.: Se for '(', não faz nada
        2.4.: Se for ')', fechamos uma expressão e a tratamos ela exclusivamente: 
                desempilha o primeiro o primeiro número
                desempilha o segundo numero 
                desempilha a operacao
                realiza a operacao com os numeros 
                guarda o resultado na pilha de números

*/
int faz_conta(int op1,int op2,char op){
    int resultado;

switch (op) {
    case '+': 
        resultado = op1 + op2; 
        break;
    case '-': 
        resultado = op1 - op2; 
        break;
    case '*': 
        resultado = op1 * op2; 
        break;
    case '/': 
        if (op2 == 0) {
            printf("Erro: Divisao por zero!\n");
            return -1;
        }
        resultado = op1 / op2; 
        break;
    default:
        printf("Operador invalido: %c\n", op);
        return -1;
    }
    return resultado;
}
int calcula(char *sentenca){
    int tamanho = strlen(sentenca);
    int SO[N]; // pilha com as operacoes
    int to = 0; 
    char SN[N]; // pilha com os números
    int tn = 0; 
    char *p = sentenca;
    while((*p)!='\0'){
        if (isdigit(*p)) {
            // Se for número 
            char *p_fim;
            long valor = strtol(p, &p_fim, 10); // Converte para base 10
            p = p_fim;
            SN[tn] = valor; 
            tn++; 
        } else if((*p)=='+' || (*p)=='/'||(*p)=='-'||(*p)=='*'){
            // Se for operação
            SO[to] = (*p);
            to++;
            p++; 
        } else {
            // Se não passou pelos dois anteriores, é '(' ou ')'
            if((*p)==')'){
                int segundo = SN[tn-1];
                tn--;
                int primeiro = SN[tn-1];
                tn--;  
                char operacao = SO[to-1];
                to--; 
                int resultado = faz_conta(primeiro,segundo,operacao);
                SN[tn] = resultado; 
                tn++; 
            }
            p++; 
        }
    }
    return SN[0];  
}

int main(void){
    char *sentenca = "((9-7)+((11+3)/5))";
    int r = calcula(sentenca);
    printf("%d\n",r);

}