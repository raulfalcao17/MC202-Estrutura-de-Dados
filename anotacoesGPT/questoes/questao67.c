# include <stdio.h>
# include <string.h>
# define N 100
int is_bem_formada(char *sequencia){
    /* Regra: 
       Para essa questão, usaremos uma pilha
       Se encontrou '(','[','}', empilha
       Se encontrou ')',']','{', desempilha. Se o que foi desempilhada não combina com o topo, não é bem formada
       Se a pilha ficar vazia antes da hora, é mal formada
    */
    int tamanho = strlen(sequencia); 
    char pilha[100] = {'0'}; 
    int topo = 0; 
    int i = 0; 
    while(i<tamanho){
        if(sequencia[i]=='('||sequencia[i]=='['||sequencia[i]=='{'){
            // Se for de abertura, empilha
            pilha[topo] = sequencia[i]; 
            topo++; 
        } else if(sequencia[i]==')'||sequencia[i]==']'||sequencia[i]=='}'){ 
            // desempilha
            topo--;
            if(pilha[topo]=='('){
                if(sequencia[i]!=')') return 0;  
            }else if(pilha[topo]=='['){
                if(sequencia[i]!=']') return 0; 
            } else if(pilha[topo]=='{'){
                if(sequencia[i]!='}') return 0;  
            }  
    }
     if(topo<0) return 0; 
        i++;
}
    return 1;
}  
int main(void){
    char sequencia[] = "[](){{{}}}";
    int resultado = is_bem_formada(sequencia);
    printf("%d\n",resultado);

}