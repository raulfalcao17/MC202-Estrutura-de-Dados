# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# define TAM_PALAVRA 50
typedef struct Node{
    long id; 
    unsigned char visibilidade; // 0 restrito,1 interno,2 publico, 3 bloqueado  
    unsigned char estado; // 0 atualizado, 1 desatualizado, 2 obsoleto
    struct Node *left;
    struct Node *right; 
    int altura; 
} Node; 

/* 
Agora que 'visibilidade' e 'estado' foram codificados em dígitos pequenos fazemos funções auxiliares que fazem esse conversão. 
Observe que agora como eses dois campos são guardados como códigos menores, evitamos operações temporalmente custososa que envolvem strings,
como strcmp/strcpy nas operações. 
*/
// FUNÇÕES AUXILIARES PARA CODIFICAÇÃO 
int codigoVisibilidade(const char *s)
{
    if (strcmp(s, "restrito") == 0) return 0;
    if (strcmp(s, "interno") == 0) return 1;
    if (strcmp(s, "publico") == 0) return 2;
    return 3;			/* bloqueado */
}

int codigoEstado(const char *s)
{
    if (strcmp(s, "atualizado") == 0) return 0;
    if (strcmp(s, "desatualizado") == 0) return 1;
    return 2;			/* obsoleto */
}

const char *nomeVisibilidade(int v)
{
    if(v==0) return "restrito";
    else if(v==1) return "interno";
    else if(v==2) return "publico";
    return "bloqueado";
    
}

const char *nomeEstado(int e){
    if(e==0)return "atualizado";
    else if(e==1) return "desatualizado";
    return "obsoleto";
    
}
// FUNÇÕES AUXILIARES PARA BALANCEAR A AVL
int maior(int a,int b){
    return (a>b)? a:b;
}
int alturaNode(Node *root){
    if(root==NULL) return -1; 
    else return root->altura;
}
int calculaFatorBalanceamento(Node *root){
    if(root==NULL) return 0;
    return(alturaNode(root->left) - alturaNode(root->right));
}


Node *leftRotate(Node *root){
    Node *y = root->right; // Nó a direita da raiz da aresta a ser rotacionada
    Node *filho_y = y->left; // Filho a esquerda de 'direita'. Precisamos guardá-lo pois 'root' será seu pai no fim

    // Trocamos os apontadores: 
    y->left = root;
    root->right = filho_y; 

    // Atualizamos a altura:
    root->altura = maior(alturaNode(root->left),alturaNode(root->right))+1; 
    y->altura = maior(alturaNode(y->left), alturaNode(y->right)) + 1;

    return y; 
}
Node *rightRotate(Node *root){
    Node *y = root->left; // Nó a esquerda da raiz da aresta a ser rotacionada
    Node *filho_y = y->right; // Filho a direita de 'y'. Precisamos guardá-lo pois 'root' será seu pai no fim

    // Trocamos os apontadores: 
    y->right = root;
    root->left = filho_y; 
    
    // Atualizamos a altura:
    root->altura = maior(alturaNode(root->left),alturaNode(root->right))+1; 
    y->altura = maior(alturaNode(y->left), alturaNode(y->right)) + 1; 

    return y; 

}
Node *rightLeftRotate(Node *root){
    // Primeiro rotacionamos a direita 
    root->right = rightRotate(root->right);
    // Depois rotacionamos a raiz desbalanceada de fato. 
    return leftRotate(root);
}
Node *leftRightRotate(Node *root){
    // Primeiro rotacionamos a esquerda 
    root->left = leftRotate(root->left);
    // Depois rotacionamos a raiz desbalanceada de fato. 
    return rightRotate(root);

}
Node *balancearArvore(Node *root){
    int fb = calculaFatorBalanceamento(root);
    if(fb<-1){
        // Rotação a esquerda ou direita-esquerda, depende do fb do filho
        int fbDireita = calculaFatorBalanceamento(root->right);
        if(fbDireita<=0) return leftRotate(root); 
        else return rightLeftRotate(root); 
    } else if(fb>1){
        // Rotação a direita ou direita-esquerda, depende do fb do filho 
        int fbEsquerda = calculaFatorBalanceamento(root->left); 
        if(fbEsquerda>=0) return rightRotate(root); 
        else return leftRightRotate(root);
    }
    return root;
}
Node *inserir(Node *root,long id,int vis,int est,int *inserido){
    if(root==NULL){
        Node *novo = malloc(sizeof(Node));
        novo->id = id;
        novo->visibilidade = vis;
        novo->estado = est; 
        novo->left = NULL;
        novo->right = NULL; 
        novo->altura = 0; 
        *inserido = 1; // Se inseriu, inserido recebe 1. Caso não insira, ele se mantém como foi inicializado na main (0)
        return novo; 
    }
    if(id<root->id) root->left = inserir(root->left,id,vis,est,inserido);
    else if(id>root->id) root->right = inserir(root->right,id,vis,est,inserido);
    else return root; // Valores duplicados não são válidos

    root->altura = maior(alturaNode(root->left),alturaNode(root->right))+1; 
    root = balancearArvore(root);
    return root;

}
/*
 Antes tínhamos duas funções que faziam praticamente a mesma coisa ('procuraDocumento' e 'atualizaDocumento)'
 Centralizamos essas duas em uma única. O que vai diferenciar as duas é a forma como elas são tratadas na main
*/
Node *buscar(Node *root, long id){
    if (root == NULL) return NULL;            
    if (id == root->id) return root;            
    if (id < root->id) return buscar(root->left, id);
    return buscar(root->right, id);
}
/*
                            OTIMIZANDO A IMPRESSÃO:  
A impressão é um problema. Percorrer a ordem e imprimir cada vez que um comando 'l' é feito demora e custa 
tempo. Para corrigir isso, criamos um cache, que fica armazenado em um buffer (um vetor de char) que nos permite reutilizar impressões anteriores.
Observe que lista de ids só muda quando uma inserção tem sucesso. O comando a altera visibilidade e estado, não o id. 
Então, se entre dois l não entrou nenhum id novo, a saída é idêntica à anterior. Em vez de recalcular, guardamos o texto pronto e só o reimprimimos. 
É a mesma ideia de memorização: guardar o resultado de uma conta cara para não refazê-la.Para que essa técnica funcione bem, criamos uma função auxiliar
*/
/* Conta quantos dígitos decimais o id tem (o id 0 tem 1 dígito). Essa função ajuda a saber a quantidade de memória que será "pedida" ao malloc do buffer na main */
int contaDigitos(long id){
    int digitos = 1;
    while (id >= 10) {
        id /= 10;
        digitos++;
    }
    return digitos;
}

/* Escreve os ids em ordem crescente no buffer p e devolve a nova posição. */
char *escreveEmOrdem(Node *root, char *p){
    if (root == NULL)
	return p;
    p = escreveEmOrdem(root->left, p);
    p += sprintf(p, "%ld ", root->id);
    return escreveEmOrdem(root->right, p);
}


void liberarArvore(Node *root){
    if(root==NULL) return;
    liberarArvore(root->left);
    liberarArvore(root->right);
    free(root);
}
int main(void){
    char comando;
    Node *root = NULL;
    int totalDocumentos = 0;
    int contagemEstados[3] = { 0 };	/* atualizados, desatualizados, obsoletos */

    /* Utilizamos a estratégia de criar um cache, que evita que a impressão tenha que percorrer toda a árvore sempre*/
    char *cache = NULL;
    size_t tamCache = 0;
    size_t totalCaracteres = 0;   /* tamanho exato do texto da lista: dígitos + espaços */
    int cacheDesatualizado = 1; /*vale 1 quando a lista guardada deixou de ser válida (houve inserção nova) e 0 quando ainda dá para reaproveitar.*/

    while (scanf(" %c", &comando) == 1) {
	if (comando == 'f') {
	    break;
	} else if (comando == 'i') {
	    long x;
	    char nivel[TAM_PALAVRA], estado[TAM_PALAVRA];
	    scanf("%ld %49s %49s", &x, nivel, estado);
	    int vis = codigoVisibilidade(nivel);
	    int est = codigoEstado(estado);
	    int inseriu = 0;
	    root = inserir(root, x, vis, est, &inseriu);
	    if (inseriu) {
		    totalDocumentos++;
            contagemEstados[est]++;
            totalCaracteres += contaDigitos(x) + 1;   /* +1 do espaço depois do id */
            cacheDesatualizado = 1;
	    }
	} else if (comando == 'a') {
	    long x;
	    char nivel[TAM_PALAVRA], estado[TAM_PALAVRA];
	    scanf("%ld %49s %49s", &x, nivel, estado);
	    Node *n = buscar(root, x);
	    if (n != NULL) {
		int est = codigoEstado(estado);
		contagemEstados[n->estado]--;
		contagemEstados[est]++;
		n->visibilidade = codigoVisibilidade(nivel);
		n->estado = est;
	    }
	} else if (comando == 'b') {
	    long x;
	    scanf("%ld", &x);
	    Node *n = buscar(root, x);
	    if (n == NULL)
		printf("%ld nao existe\n", x);
	    else
		printf("%ld, %s, %s\n", x, nomeVisibilidade(n->visibilidade),
		       nomeEstado(n->estado));
	} else if (comando == 'l') {
	    if (totalDocumentos == 0) {
		printf("indice vazio\n");
	    } else {
		if (cacheDesatualizado) {
		    /* Não precisamos do conteúdo antigo, então free + malloc
                evita o pico de memória que o realloc causaria ao copiar. */
                free(cache);
                cache = malloc(totalCaracteres + 1);   /* +1 do '\0' que o sprintf escreve */
                char *fim = escreveEmOrdem(root, cache);
                tamCache = fim - cache;
                cacheDesatualizado = 0;
		}
		fputs("documentos: ", stdout);
		fwrite(cache, 1, tamCache, stdout);
		putchar('\n');
	    }
	} else if (comando == 't') {
	    printf("atualizado: %d, desatualizado: %d, obsoleto: %d\n",
		   contagemEstados[0], contagemEstados[1], contagemEstados[2]);
	}
    }

    free(cache);
    liberarArvore(root);
    return 0;
}

