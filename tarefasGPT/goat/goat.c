# include <stdio.h>
# include <string.h>
#include <ctype.h>  
#include <stdlib.h>
# define MAX_ENTRADA 300000
# define MAX_SAIDA 700005

/*
    Toda a lógica da solução gira em torno de ponteiros. Nas funções principais, inicializamos dois
    ponteiros: um que lê o caracter na frase e outro responsável escrever caracteres no vetor de saída.
    Nas funções, verificamos se o caracter apontado pelo ponteiro de leitura é válido. Se for, o conteúdo
    apontado pelo ponteiro de escrita é devidamente atualizado. Se não for, nada ocorre. Em ambos os casos,
    a cada iteração o ponteiro de leitura avança, até apontar para um endereço que contém um '\0'. Desse modo, vamos 
    percocorrendo a cadeia e a modificando conforme especificado no programa
*/
int contaSomaNaFrase(char frase[]){
    // Função que recebe uma frase e conta soma dos números que aparecem nela 
    int soma = 0;
    int i=0; 
    while(frase[i]!='\0'){
        if(isdigit(frase[i])){
            int numero = 0;  
            while(isdigit(frase[i])){
                numero = numero * 10 + (frase[i] - '0');
                i++;
            }
            soma = soma + numero;
        }
        i=i+1; 
    }
    return soma; 
}
void tiraEspeciaisFrase(char frase[],char fraseSemEspeciais[]){
    char *leitura = frase;
    char *escrita = fraseSemEspeciais; 
    int temLetra = 0; // Vai dizer se, antes de um espaço, tinha uma palavra permitida (não constituida exclusivamente de digitou e/ou caracteres especias )
    while(*leitura!='\0'){
        if(isalpha(*leitura)){
            *escrita = *leitura; 
            escrita++;
            temLetra = 1; 
        } else if(*leitura==' '){
            if(temLetra){
                *escrita = ' ';
                escrita++; 
                temLetra = 0; // Como temLetra é alterado para 0, signfica que chegamos ao fim de uma palavra permitida 
            }
        }
        leitura++ ;// Ignora se não for do alfabeto
    }
    *escrita = '\0';
}
void alteraFrase(char fraseSemEspeciais[],char fraseFinal[]){
    char *leitura = fraseSemEspeciais;
    char *escrita = fraseFinal; 
    while(*leitura != '\0'){
        char *inicio = leitura; 
        while(*leitura != ' ' && *leitura != '\0'){
            leitura++;
        }
        int tamanhoPalavra = leitura - inicio; 
        if(*inicio=='a'||*inicio=='e'||*inicio=='i'
            ||*inicio=='o'||*inicio=='u'||*inicio=='A'||
              *inicio=='E'||*inicio=='I'||
              *inicio=='O'||*inicio=='U'){
                int i = 0;
            while(i<tamanhoPalavra){
                *escrita = inicio[i];
                escrita++;
                i++; 
        } 
        *escrita = 'm';
        escrita++;
        *escrita = 'a';
        escrita++;
        }else{
        char primeiraLetra = *inicio;
        int i = 1;
        while(i<tamanhoPalavra){
            *escrita = inicio[i];
            escrita++;
            i++; 
        }
        *escrita = primeiraLetra; 
        escrita++;
      }
      for(int i=0;i<tamanhoPalavra;i++){
        *escrita='a';
        escrita++;
      }
       if(*leitura == ' '){
            leitura++;
        }
        *escrita = ' ';
        escrita++;
}
    *escrita = '\0';
}
void imprimeSaida(char frase[]){
    int tamanho = strlen(frase);
    if(tamanho > 0 && frase[tamanho - 1] == ' '){
        frase[tamanho - 1] = '\0';
    }
    printf("%s\n", frase);
}
void criaFrase(char frase[]){
    int soma = contaSomaNaFrase(frase); 
    char fraseInicial[700005];
    if(soma==1){
        sprintf(fraseInicial,"%d goat says: ",soma);
    } else{
        sprintf(fraseInicial,"%d goats say: ",soma);
    }  
    char fraseSemEspeciais[200005];
    char fraseFinal[700005];
    tiraEspeciaisFrase(frase,fraseSemEspeciais);
    alteraFrase(fraseSemEspeciais,fraseFinal);
    strcat(fraseInicial,fraseFinal);
    imprimeSaida(fraseInicial);

}
int main(){
    char frase[MAX_ENTRADA];
    while(fgets(frase,sizeof(frase),stdin)!=NULL){
        frase[strcspn(frase,"\r\n")]='\0';
        if(frase[0]!='\0'){
            criaFrase(frase);
        }
    }
    return 0; 
}