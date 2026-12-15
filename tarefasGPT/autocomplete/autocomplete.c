# include <stdio.h>
# include <stdlib.h>
# include <string.h>
#define MAX_WORD 100 
typedef struct Node{
    char palavra[MAX_WORD];
    long frequencia;
    struct Node *left;
    struct Node *right; 
} Node; 
typedef struct {
    Node *root;
    long total_palavras; // Mantém a contagem global de nós/palavras
} Arvore;
Node *insert(Node *root, char w[],int f,Arvore *arv){
    /*
        A inserção será feita com base na ordem alfabética. A primeira palavra será a raiz. Palavras 
        menores lexicograficamente que ela vão para a esquerda. Palavras maiores, para a direita.  
    */ 
    if(root==NULL){
        Node *novo = malloc(sizeof(Node));
        if(novo==NULL) return 0; 
        strcpy(novo->palavra,w);
        novo->frequencia = f; 
        novo->left = NULL;
        novo->right = NULL;
        (arv->total_palavras)++;
        
        return novo; 
    }
    if(strcmp(w,root->palavra)<0) root->left = insert(root->left,w,f,arv); 
    else if(strcmp(w,(root->palavra))>0) root->right = insert(root->right,w,f,arv);
    else root->frequencia = f;
    return root;
}
int search(Node *root,char w[],int *freq){
    if(root==NULL) return 0 ; // Árvore vazia 
    if(strcmp(w,root->palavra)==0) {
        *freq = root->frequencia;
        return 1; 
    }
    int encontrado;
    if(strcmp(w,root->palavra)<0) encontrado = search(root->left,w,freq);
    else if(strcmp(w,root->palavra)>0) encontrado = search(root->right,w,freq); 
    return encontrado;
}
Node *pega_predecessor(Node *root){
    // Filho mais a direita da subárvore esquerda
    Node *atual = root;
    while(atual!=NULL && atual->right!=NULL){
        atual=atual->right; 
    }
    return atual;
}
Node *remove_Node(Node *root,char w[],Arvore *arv){
    // Casos bases
    if(root==NULL) return root; 
    // Utilizamos a recursão para encontrar 
    if(strcmp(w,root->palavra)<0) root->left = remove_Node(root->left,w,arv);
    else if(strcmp(w,root->palavra)>0) root->right = remove_Node(root->right,w,arv);
    else {
        // Se caiu aqui, é porque encontramos. Agora, tratemos os casos da remoção
        if(arv!=NULL) (arv->total_palavras)--;

        // 1.Nó folha ou apenas com filho a direita ou esquerda
        if(root->left==NULL){
            Node *temp = root->right;
            free(root);
            return temp; 
        }
        else if(root->right==NULL){
            Node *temp = root->left;
            free(root);
            return temp; 
        }
        // 2. Nó com dois filhos
        else{
            Node *temp = pega_predecessor(root->left);
            strcpy(root->palavra,temp->palavra);
            root->frequencia = temp->frequencia;
            root->left = remove_Node(root->left,temp->palavra,NULL);
        }

    }
    return root;
}
/*
                            TÉCNICA DO MIN-HEAP
    Para melhorar a eficiência temporal, vamos usar uma tática chamada Min-heap.
    O uso de uma min-heap otimiza o código porque ela permite acessar o menor elemento de um conjunto e 
    atualizar a estrutura de dados de forma extremamente rápida.
                                
                                A IDEIA: 
    Você mantém um "grupo dos k melhores até agora", e o heap organiza esse grupo 
    para que o pior deles esteja sempre na raiz. Assim, cada número novo só precisa ser comparado com a raiz:
                Se é pior que a raiz (o pior do grupo), nem entra.
                Se é melhor, ele expulsa a raiz e ocupa o lugar dela.
    Para realizar essa técnica utilizamos a ideia da representação implicta de uma árvore binária,
    em que os filhos de um nó na posição i estão na posição 2*i+1 e 2*i+2
*/

// A é melhor que B? (maior frequência; empate: ordem alfabética)
int melhor(Node *A, Node *B){
    if(A->frequencia != B->frequencia) return A->frequencia > B->frequencia;
    return strcmp(A->palavra, B->palavra) < 0;
}

void troca(Node **h, int a, int b){
    Node *t = h[a]; 
    h[a] = h[b]; 
    h[b] = t;
}

// Novo elemento em h[i]: sobe enquanto for pior que o pai
void sobe(Node **h, int i){
    while(i > 0){
        int pai = (i-1)/2;
        if(melhor(h[pai], h[i])){ 
            troca(h, pai, i); 
            i = pai; }
        else break;
    }
}

// Raiz substituída: desce enquanto algum filho for pior que ela
void desce(Node **h, int n, int i){
    while(1){
        int e = 2*i+1; 
        int d = 2*i+2;
        int pior = i;
        if(e < n && melhor(h[pior], h[e])) pior = e;
        if(d < n && melhor(h[pior], h[d])) pior = d;
        if(pior == i) break;
        troca(h, i, pior);
        i = pior;
    }
}

void autocomplete(Node *root, char prefixo[], int len, int k, int *n, Node **heap){
    if(root == NULL) return;
    int c = strncmp(prefixo, root->palavra, len);
    if(c == 0){
        if(*n < k){
            heap[*n] = root;
            sobe(heap, *n);
            (*n)++;
        } else if(melhor(root, heap[0])){
            heap[0] = root;
            desce(heap, *n, 0);
        }
    }
    if(c >= 0) autocomplete(root->right, prefixo, len, k, n, heap);
    if(c <= 0) autocomplete(root->left,  prefixo, len, k, n, heap);
}

// Comparador do qsort (melhor primeiro), sem o overflow da subtração
int compara_nodes(const void *a, const void *b){
    Node *A = *(Node **)a, *B = *(Node **)b;
    if(A->frequencia != B->frequencia)
        return (B->frequencia > A->frequencia) - (B->frequencia < A->frequencia);
    return strcmp(A->palavra, B->palavra);
}

void print_autocomplete(Node **vetor_Nodes,int k){

    for(int i=0;i<k;i++){
        printf("(%s,%ld) ", vetor_Nodes[i]->palavra, vetor_Nodes[i]->frequencia);
    }
    printf("\n");
}
void imprime_arvore_em_ordem(Node *root){
    if(root==NULL) return; 
    imprime_arvore_em_ordem(root->left);
    printf("%s ",root->palavra);
    imprime_arvore_em_ordem(root->right);
}
void limpa_arvore(Node *root){
    if(root==NULL) return;
    limpa_arvore(root->left);
    limpa_arvore(root->right);
    free(root);
}
int main(void){
    Node *root = NULL;
    Arvore *arv = malloc(sizeof(Arvore));
    arv->root = root;
    arv->total_palavras = 0;
    char comando[20];
    char w[MAX_WORD];
    char x[MAX_WORD];
    int f, k;

    while (scanf("%s", comando) != EOF) {
        if (strcmp(comando, "INSERT") == 0) {
            scanf("%s %d", w, &f);
            root = insert(root,w,f,arv);
        } 
        else if (strcmp(comando, "SEARCH") == 0) {
            scanf("%s", w);
            int *freq = calloc(1,sizeof(int));
            if(search(root,w,freq)) printf("%s %d\n",w,*freq); 
            else printf("%s not found.\n",w);
            free(freq);
        } 
        else if (strcmp(comando, "AUTOCOMPLETE") == 0) {
         scanf("%s %d", x, &k);
         int cap = (k < arv->total_palavras) ? k : (int)arv->total_palavras;
         if (cap <= 0) {
             printf("nothing for %s.\n", x);
        } else {
            Node **heap = malloc(cap * sizeof(Node*));
            int n = 0;
            autocomplete(root, x, strlen(x), cap, &n, heap);
            if (n == 0) printf("nothing for %s.\n", x);
            else {
                qsort(heap, n, sizeof(Node*), compara_nodes);
                print_autocomplete(heap, n);
            }
        free(heap);
        }
        }else if (strcmp(comando, "DELETE") == 0) {
            scanf("%s", w);
            root = remove_Node(root, w, arv);
            
        } 
        else if (strcmp(comando, "PRINT") == 0) {
            if(arv->total_palavras==0) printf("the dictionary is empty.\n");
            else {
                imprime_arvore_em_ordem(root); 
                printf("\n");
            }
        } 
        else if (strcmp(comando, "EXIT") == 0) {
            break;
        }
    }
    free(arv);
    limpa_arvore(root);

    return 0;
}