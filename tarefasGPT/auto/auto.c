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
    novo->next = NULL;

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
        printf("%d ",atual->contador);
        atual = atual->next;
    }
    printf("\n");
}
int busca_sequencial(Node **lista,int chave,int *tamanho){
    Node *atual = *lista;
    int pos_encontrada = 0; 
    int achou = 0; 
    if(atual==NULL) return 0; 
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
    if(atual==NULL) return 0; 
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
    if(atual==NULL) return 0; 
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
int busca_count(Node **lista, int chave, int *tamanho) {
    Node *atual = *lista;
    if(atual==NULL) return 0; 
    // 1. Caso seja o PRIMEIRO elemento da lista
    if (atual != NULL && atual->num == chave) {
        atual->contador++;
        return 1;
    }

    int pos = 1;

    // 2. Busca no restante da lista
    while (atual != NULL && atual->next != NULL) {
        pos++;
        if (atual->next->num == chave) {
            Node *encontrado = atual->next;
            encontrado->contador++; // Incrementa a frequência

            // Desconecta o nó da posição onde ele estava
            atual->next = encontrado->next;

            // Regra de inserção: movido para uma posição anterior a todos os registros com contador menor ou igual ao dele.
            /*A partir daqui, fazemos um procedimento similiar ao de inserção ordenada.
            1. Insere no INÍCIO se o novo contador for MAIOR OU IGUAL ao da cabeça. Já consideramos que a lista
            está ordenada com base nos contadores*/ 
            if (encontrado->contador >= (*lista)->contador) {
                encontrado->next = *lista;
                *lista = encontrado;
            } 
            // 2. Se não é maior ou igual ao primeiro, avançamos até a posição escolhida. 
            // Lembrete: ele deve ficar ANTES dos nós com contador menor ou igual ao dele.
            else {
                Node *p = *lista;
                while (p->next != NULL && ((p->next)->contador) > encontrado->contador) p = p->next;
                encontrado->next = p->next;
                p->next = encontrado;
            }
            return pos;
        }
        atual = atual->next;
    }

    // 3. Se NÃO ENCONTROU a chave na lista
    Node *novo = malloc(sizeof(Node));
    novo->num = chave;
    novo->contador = 0;

    // Se a lista estiver vazia ou se o primeiro nó tiver contador >= 1,
    // Se estiver vazia, ou todosjá foram procurados ao menos uma vez. 
    if (*lista == NULL || (*lista)->contador == 1) {
        novo->next = *lista;
        *lista = novo;
    // Senão, procura o último nó que ainda tem contador >= 1
    } else {
        Node *p = *lista;
        while (p->next != NULL && p->next->contador!=0) {
            p = p->next;
        }
        novo->next = p->next;
        p->next = novo;
    }

    int comparacoes = *tamanho;
    (*tamanho)++;

    return comparacoes;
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
    //imprime_lista(lista);
    printf("Count: %d\n",qtd_count);
    libera_lista(lista); 
    free(procurados);
    
}