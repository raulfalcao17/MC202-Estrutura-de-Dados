# include <stdio.h>
# include <string.h>
#include <ctype.h>  
#include <stdlib.h>
# define N 300000
void alteraPalavra(char palavra[]){
    int tamanhoPalavra = strlen(palavra); 
    if(palavra[0]=='a'||palavra[0]=='e'||palavra[0]=='i'
    ||palavra[0]=='o'||palavra[0]=='u'||palavra[0]=='A'||palavra[0]=='E'||palavra[0]=='I'||
      palavra[0]=='O'||palavra[0]=='U'){
        palavra[tamanhoPalavra] = 'm'; 
        palavra[tamanhoPalavra+1] = 'a'; 
    } else {
        char primeiraLetra = palavra[0];

        // Move a primeira letra para o final da palavra
        for(int i = 0; i < tamanhoPalavra - 1; i++){
            palavra[i] = palavra[i + 1];
        }
        palavra[tamanhoPalavra - 1] = primeiraLetra;
        palavra[tamanhoPalavra] = 'm';
        palavra[tamanhoPalavra + 1] = 'a';
    }
    for(int i = 0; i < tamanhoPalavra; i++){
            palavra[tamanhoPalavra + 2 + i] = 'a';
        }
        palavra[tamanhoPalavra * 2 + 2] = '\0';
}
int contaSomaNaFrase(char frase[]){
    // Função que recebe uma frase e conta soma dos números que aparecem nela 
    int soma = 0;
    int i=0; 
    while(frase[i]!='\0'){
        char numero[10]="\0";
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
void tiraEspeciaisPalavra(char palavra[]){ 
    // Verifica se tem algum digito ou caracter especial em uma palavra (!,%,@). 
    int indiceLeitura = 0;
    int indiceEscrita = 0;  
    while(palavra[indiceLeitura] != '\0'){
        // Com esse if registramos apenas os caracteres que não são números nem especiais 
        if(isalpha(palavra[indiceLeitura])){   
            palavra[indiceEscrita] = palavra[indiceLeitura];
            indiceEscrita = indiceEscrita+1;
    }
        indiceLeitura = indiceLeitura + 1; 
    }
        palavra[indiceEscrita]='\0';
}
void tiraEspeciaisFrase(char frase[],char fraseSemEspeciais[]){
    // Apaga da frase palavra com dígitos ou caracteres especiais 
    int indiceFrase = 0; 
    int indiceNovaFrase = 0; 
    while(frase[indiceFrase]!='\0'){
        char novaPalavra[205] = ""; 
        int indicePalavra = 0; 
        while(frase[indiceFrase]!=' ' && frase[indiceFrase]!='\0'){
            novaPalavra[indicePalavra] = frase[indiceFrase];
            indiceFrase = indiceFrase + 1;
            indicePalavra = indicePalavra+1; 
        }
        novaPalavra[indicePalavra]='\0';
        if(frase[indiceFrase] == ' '){
            indiceFrase++;  
        } 

        tiraEspeciaisPalavra(novaPalavra);
        int tamanho = strlen(novaPalavra);
        if(strlen(novaPalavra) > 0){
            novaPalavra[tamanho] = ' ';
            novaPalavra[tamanho + 1] = '\0';
        }

        for(int i = 0; novaPalavra[i] != '\0'; i++){
            fraseSemEspeciais[indiceNovaFrase] = novaPalavra[i];
            indiceNovaFrase++;
        } 
    
        fraseSemEspeciais[indiceNovaFrase] = '\0';
    }
} 

void alteraFrase(char frase[],char novaFrase[]){
    int indiceFrase = 0; 
    int indiceNovaFrase = 0; 
    while(frase[indiceFrase]!='\0'){
        char novaPalavra[205] = ""; 
        int indicePalavra = 0; 
        while(frase[indiceFrase]!=' ' && frase[indiceFrase]!='\0'){
            novaPalavra[indicePalavra] = frase[indiceFrase];
            indiceFrase = indiceFrase + 1;
            indicePalavra = indicePalavra+1; 
        }
        novaPalavra[indicePalavra]='\0';
        // Após sairmos do loop o indiceFrase deve ser acrescido para garantir que ele não encontre um espaço e rode novamente
        if(frase[indiceFrase] == ' '){
                indiceFrase++;
        } 
         alteraPalavra(novaPalavra);
         int tamanho = strlen(novaPalavra);
         novaPalavra[tamanho] = ' ';
         novaPalavra[tamanho + 1] = '\0';

        for(int i = 0; novaPalavra[i] != '\0'; i++){
            novaFrase[indiceNovaFrase] = novaPalavra[i];
            indiceNovaFrase++;
        } 
    }
    novaFrase[indiceNovaFrase] = '\0';
    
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
    char fraseInicial[500005];
    if(soma==1){
        sprintf(fraseInicial,"%d goat says: ",soma);
    } else{
        sprintf(fraseInicial,"%d goats say: ",soma);
    } 
    // Após esse bloco if-else, o enunciado fica guardado na variável fraseInicial
    // Agora, basta alterar a frase de entrada 
    char fraseSemEspeciais[200005] = "";
    char novaFrase[500005]=""; 
    tiraEspeciaisFrase(frase,fraseSemEspeciais);  
    alteraFrase(fraseSemEspeciais,novaFrase);
    strcat(fraseInicial,novaFrase);
    imprimeSaida(fraseInicial);   
}
int main(){
    char frase[N];
    while(fgets(frase,sizeof(frase),stdin)!=NULL){
        frase[strcspn(frase,"\r\n")]='\0';
        if(frase[0]!='\0'){
            criaFrase(frase);
        }
    }
    
    return 0; 
}