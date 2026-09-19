# include <stdio.h>
# include <stdlib.h>
# include <string.h>
typedef struct node {
    int num;               
    struct node* next;    
    int contador; 
} Node;

int insere_no_fim(Node **lista,int numero){
    Node *novo = malloc(sizeof(Node));
    if(novo==NULL) return 0; 
    
    novo->num = numero;
    novo->contador = 0; 

    //Verifica se a lista está vazia. 
    if(*lista==NULL){
        *lista = novo; 
        return 1; 
    } else {
        Node *atual = *lista;
        while(atual->next!=NULL) atual = atual->next;
        atual->next = novo;
        return 1; 
    }
}
Node* criar_lista_inicial(int n) {
    Node *lista = NULL;
    for (int i = 1; i <= n; i++) {
        insere_no_fim(&lista, i);
    }
    return lista;
}

// Função auxiliar para liberar a memória
void libera_lista(Node *lista) {
    Node *atual = lista;
    while (atual != NULL) {
        Node *temp = atual;
        atual = atual->next;
        free(temp);
    }
}
void imprime_lista(Node *lista){
    Node *atual = lista;
    while (atual != NULL) {
        printf("%d ", atual->num);
        atual = atual->next;
    }
    printf("\n");
}
int busca_sequencial(Node **lista,int chave,int *tamanho){
    Node *atual = *lista;
    int pos_encontrada = 0; 
    int achou = 0; 
    while(atual->next!=NULL){
        if(atual->num==chave){
            achou = 1; 
            break; 
        }
        atual = atual->next; 
        pos_encontrada++; 
    }
    if(atual->next==NULL && atual->num == chave) achou = 1; 
    if(!achou){
        Node *novo = malloc(sizeof(Node));
        novo->num = chave;
        novo->contador = 0; 
        atual->next = novo; 
        novo->next = NULL; 
        (*tamanho)++; 
        return (*tamanho)-1;
    }
    return pos_encontrada+1;  
}
int busca_mtf(Node **lista,int chave,int *tamanho){
    Node *atual = *lista;
    int pos_mtf = 0;   
    int achou = 0; 
    if(atual->num == chave) return 1; 
    while(atual->next!=NULL){
        //printf("%d\n",atual->num);
        if((atual->next)->num==chave){
            // Cria uma cópia
            Node *copia = malloc(sizeof(Node)); 
            copia->num =chave; 
            copia->contador = 0; 
            // Remove o nó 
            Node *removido = atual->next; 
            atual->next = removido->next; 
            free(removido); 
            // coloca a cópia no inicio
            copia->next = *lista;
            *lista = copia; 
            achou = 1;
            break;
        }
        atual = atual->next;
        pos_mtf++;  
    }
    // Se chegou ao fim do while, encontrou ou está na última posição
    if(!achou){
        Node *novo = malloc(sizeof(Node)); 
        novo->num = chave;
        novo->contador = 0; 
        novo->next = *lista;
        *lista = novo;
        (*tamanho)++; 
        return (*tamanho)-1; 
    }
    return (pos_mtf+2);  
}
int busca_transp(Node **lista,int chave,int *tamanho){
    Node *atual = *lista;
    int pos_transp = 0; 
    int achou = 0; 
    if(atual->num == chave) return 1; 
    while(atual->next!=NULL){
        if((atual->next)->num==chave){
            int temp = atual->next->num; 
            atual->next->num = atual->num; 
            atual->num = temp;   
            achou = 1; 
            break;
        }
        atual = atual->next;
        pos_transp++;  
    } 
    // Se chegou ao fim do while, encontrou ou está na última posição
    if(atual->next==NULL && atual->num==chave) achou = 1; 
    if(!achou){
        Node *novo = malloc(sizeof(Node)); 
        novo->num = chave;
        novo->contador = 0; 
        novo->next = *lista;
        *lista = novo;
        (*tamanho)++; 
        return (*tamanho)-1;
    }
    return (pos_transp+2); 
}
int acha_posicao(Node *lista,int frequencia){
    Node *atual = lista;
    int pos_encontrado = 0; 
    
        while(atual!=NULL && frequencia < (atual->contador)){
            if(atual->contador==frequencia) return pos_encontrado; 
            atual=atual->next; 
            pos_encontrado++; 
        }
     // Se no loop frequencia já for maio que atual->contador, ele não roda nenhuma vez
    // Se não encontrou, então devemos colocar antes do primeiro contador igual a 1.
    while(atual!=NULL){
            if(atual->contador==1) return pos_encontrado; 
            atual=atual->next; 
            pos_encontrado++; 
    }
    return 0; 
}
int busca_count(Node **lista,int chave,int *tamanho){
    Node *atual = *lista;
    int pos_count = 0;   
    int achou = 0; 
    if(atual->num == chave) return 1; 
    while(atual->next!=NULL){
        //printf("%d\n",atual->num);
        if((atual->next)->num==chave){
            // Cria uma cópia
            Node *copia = malloc(sizeof(Node)); 
            copia->num =chave; 
            (copia->contador)++; // Se encontrou, contador acrescenta 
            // Remove o nó 
            Node *removido = atual->next; 
            atual->next = removido->next; 
            free(removido); 
            // coloca a cópia na devida posição (antes de registros com contador menor ou igual)
            // Antes, encontremos a posicao
            int posicao = acha_posicao(*lista,copia->contador); 
            if(posicao==0){
                // Colocando no inicio da lista
                copia->next = *lista;
                *lista = copia; 
                achou = 1;
                break;
            } else {
                Node *atual_p = *lista; 
                for(int j=0;j<posicao-1;j++) atual_p=atual_p->next;
                copia->next = atual_p->next;
                atual_p->next = copia; 
                achou = 1; 
                break;
            } 
    }
        atual = atual->next;
        pos_count++;  
    } 
    if(!achou){
        Node *novo = malloc(sizeof(Node)); 
        novo->num = chave;
        novo->contador = 0; 
        novo->next = *lista;
        *lista = novo;
        (*tamanho)++; 
        return (*tamanho)-1; 
    }
    return (pos_count+2);
    
}

int main(void){
    int N;
    scanf("%d",&N); 
    int n = N;  
    int r; 
    scanf("%d",&r); 
    int *tamanho_lista = &n;
    int *procurados = malloc(r*sizeof(int)); // Declarando na heap para não ter perigo 
    for(int i = 0;i<r;i++){
        scanf("%d", &procurados[i]);
    }
    Node *lista = criar_lista_inicial(N); 
    // ------- BUSCA SEQUENCIAL ---------------
    int qtd_seq =  0 ;
    for (int i =0;i<r;i++){
        // printf("%d\n",busca_sequencial(lista,procurados[i]));
        qtd_seq = qtd_seq + busca_sequencial(&lista,procurados[i],tamanho_lista);
    }
    printf("Sequencial: %d\n",qtd_seq);
    libera_lista(lista); 

    // ------- MOVE TO FRONT ---------------
    n = N;
    lista = criar_lista_inicial(N);
    // imprime_lista(lista);
    int qtd_mtf =  0 ;
    for (int i =0;i<r;i++){
        //printf("%d\n",qtd_mtf);
        qtd_mtf = qtd_mtf + busca_mtf(&lista,procurados[i],tamanho_lista);
    }
    // imprime_lista(lista);
    printf("MTF: %d\n",qtd_mtf); 
    libera_lista(lista);
    
    // ------- TRANSPOSE --------------- 
    n = N;
    lista = criar_lista_inicial(N);
    // imprime_lista(lista);
    int qtd_transp = 0 ; 
    for (int i =0;i<r;i++){
        //printf("%d\n",busca_transp(&lista,procurados[i]));
        qtd_transp = qtd_transp + busca_transp(&lista,procurados[i],tamanho_lista);
    }
     printf("Transpose: %d\n",qtd_transp);
     libera_lista(lista); 
    // --------- COUNT ---------
    n = N;
    lista = criar_lista_inicial(N);
    // imprime_lista(lista);
    int qtd_count = 0 ; 
    for (int i =0;i<r;i++){
        //printf("%d\n",busca_count(&lista,procurados[i]));
        qtd_count = qtd_count + busca_count(&lista,procurados[i],tamanho_lista);
    }
    // imprime_lista(lista);
    printf("Count: %d\n",qtd_count);
    libera_lista(lista); 
    free(procurados);
    
}