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
        A inserção será feita com base na frequencia. A primeira palavra será a raiz. Palavras 
        menores que ela vão para a esquerda. Palavras maiores, para a direita.  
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

void autocomplete(Node *root, char prefixo[],int *pos,Node **vetor_Nodes){
    /*
    Para essa função, podemos usar a função strstr, que verifica se uma palavra está dentro de outra. Se ela
    estiver, a função retorna um ponteiro para o primeiro caractere da ocorrência    
    */
    // Quando a função é chamada pos é acrescida
    if(root==NULL) return;
    if(strncmp(root->palavra, prefixo, strlen(prefixo)) == 0 ){
        vetor_Nodes[*pos] = root;
        (*pos)++; 
        // procura na esquerda
        autocomplete(root->left,prefixo,pos,vetor_Nodes);
        // procura na direita
        autocomplete(root->right,prefixo,pos,vetor_Nodes);

    } else{
        if(strncmp(prefixo,root->palavra,strlen(prefixo))>0){
            // Se eu encontro alguém que é menor, eu só posso ir para direita; 
            autocomplete(root->right,prefixo,pos,vetor_Nodes);
        }else if(strncmp(prefixo,root->palavra,strlen(prefixo))<0){
            // Se eu encontro alguém que é maior, eu só posso ir para a esquerda; 
            autocomplete(root->left,prefixo,pos,vetor_Nodes);
            
        }
    }
    
}
int compara_nodes(const void *a, const void *b) {
    Node *nodeA = *(Node **)a;
    Node *nodeB = *(Node **)b;

    // Prioridade é a freuqencia 
    if (nodeA->frequencia != nodeB->frequencia) {
        return nodeB->frequencia - nodeA->frequencia;
    }

    // Se der empate, a ordem alfabética é considerada
    return strcmp(nodeA->palavra, nodeB->palavra);
}
void print_autocomplete(Node **vetor_Nodes,int k,int pos){
    qsort(vetor_Nodes, pos, sizeof(Node*), compara_nodes);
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

            if (arv->total_palavras == 0) {
                printf("no words found with prefix.%s\n", x); // Ajustar texto conforme o enunciado
                continue;
            }

            Node **vetor = malloc(arv->total_palavras * sizeof(Node*));
            int pos = 0;

            autocomplete(root, x, &pos, vetor); 

            if (pos == 0) {
                printf("nothing for %s.\n", x); 
            } else {
                qsort(vetor, pos, sizeof(Node*), compara_nodes);
                if(pos<k) print_autocomplete(vetor, pos, pos);
                else print_autocomplete(vetor, k, pos);
            }

            free(vetor); 
        }else if (strcmp(comando, "DELETE") == 0) {
            scanf("%s", w);
            root = remove_Node(root, w, arv);
            
        } 
        else if (strcmp(comando, "PRINT") == 0) {
            if(arv->total_palavras==0) printf("the dictionary is empty\n");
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