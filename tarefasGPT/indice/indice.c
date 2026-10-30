# include <stdio.h>
# include <stdlib.h>
typedef struct {
    int chave ; 
    long inicio; // indica onde começa o dado a ser lido no arquivo
    long fim; // indice onde termina o dado a ser lido no arquivo
} Entrada; 
typedef struct NodeB{
/*
    Essa abordagem permite que chave,inicio e fim sempre "se desloquem" juntos, 
    o que tende a evitar bugs nos momentos de 'split' na inserção 
*/
    Entrada *vetor_entradas; // vetor com entrada  
    struct NodeB **filhos; // Vetor de apontadores. Esses apontadores apontam para as paginas com os filhos 
    int isFolha; 
    int tamanho; // importante para verificar se está cheio 
} NodeB; 
Entrada *search(NodeB *root,int x){
    // Na busca, assuma que o vetor em cada janela já está ordenado
    /*                       IDEIA PARA A BUSCA: 
    1. Ache o primeiro índice i tal que chave[i] >= x (ou i = tamanho se nenhuma for).
    2. Agora decida: se i < tamanho e a chave em i é igual a x, achou. Senão, se é folha, não existe. Senão, desce em filhos[i].
    */ 
    if(root==NULL) return NULL; 
    int i = 0; 
    Entrada *v = root->vetor_entradas; 
    while(i<root->tamanho && v[i].chave<x) i++; 
    if(i<root->tamanho){ 
        if(v[i].chave==x) return &v[i]; 
    }
    if(root->isFolha) return NULL;
    return search(root->filhos[i],x); // Se não encontrou e não chegou em uma folha, seguimos para a busca no filho 
} 
NodeB* criaNode(int t,int isFolha){
    NodeB *novaJanela = malloc(sizeof(NodeB));
    novaJanela->vetor_entradas = malloc((2*t-1)*sizeof(Entrada));
    novaJanela->filhos = malloc(2*t*sizeof(NodeB*));
    novaJanela->isFolha = isFolha; 
    novaJanela->tamanho = 0;
    return novaJanela; 
}

void split(NodeB *pai,NodeB *filho,int t,int i){
    int mediano = t-1; 
    Entrada entrada_no_pai = (filho->vetor_entradas)[mediano];
    // Criamos um nó para que ficará a direita e copiamos os dados. Para a esquerda se mantém 
    NodeB *janelaDireita = criaNode(t,filho->isFolha); 
    for(int j = t;j<2*t-1;j++){
            janelaDireita->vetor_entradas[j-t] = (filho->vetor_entradas)[j]; 
    }

    if(!(filho->isFolha)){
       for(int j = t;j<2*t;j++){
            janelaDireita->filhos[j-t] = (filho->filhos)[j]; 
    }
    }
    // Deslocamos os elementos no vetor de entradas do nó pai para depois percorrer.
    // Depois disso, copiamos a mediana no nó do pai. 

    // Abre espaço para os filhos: de tamanho (último filho) até i+1
    for (int j = pai->tamanho; j >= i + 1; j--) {
        pai->filhos[j + 1] = pai->filhos[j];
    }
    // Abre espaço para as entradas: de tamanho-1 (última) até i
    for (int j = pai->tamanho-1 ; j >= i; j--) {
        pai->vetor_entradas[j + 1] = pai->vetor_entradas[j];    
    }
    // Encaixa a janela direita e a mediana
    pai->filhos[i + 1] = janelaDireita;
    pai->vetor_entradas[i] = entrada_no_pai;
    pai->tamanho++;

    janelaDireita->tamanho = t - 1; 
    filho->tamanho = t - 1; 
        
}
void insereNaoCheio(NodeB *root,int x,long ini,long fim,int t){
    // Iremos descer na árvore, dividindo janelas cheias 
    /*      TRATAMOS DOIS CASOS:
        1. A janela é uma folha (inserimos)
        2. Não é uma folha. Se estiver cheio, fazemos split. (não é uma folha e continuamos a descer usamos recursão)
    */
    Entrada *v = root->vetor_entradas; 
    int i = 0; 
    while(i<root->tamanho && v[i].chave<x) i++; 
    if(root->isFolha){
        // 1. Janela é uma folha. Basta adicionar ordenadamente
            for(int j = root->tamanho-1;j>=i;j--) v[j+1] = v[j]; 
                v[i].chave = x; 
                v[i].inicio = ini;
                v[i].fim = fim;
                (root->tamanho)++;
            
    } else{
        // 2. Se não for folha, descemos na árvore, realizando um procedimento similar à busca já efetuada antes:  
        if((root->filhos)[i]->tamanho==2*t-1) {
            split(root,(root->filhos)[i],t,i);
            if(x>v[i].chave) i++; 
        } 
        // Para descer comparamos com a chave mediana, que após o split está na posição i
        insereNaoCheio((root->filhos)[i],x,ini,fim,t);
    }
} 
NodeB *insert(NodeB *root,int t, int x,long ini,long fim){
    /*          IDEIA PARA A INSERÇÃO: 
        Realizamos um algoritmo similar ao da busca. No entanto, sempre que encontrarmos 
        uma janela cheia (com 2*t-1 espaços ocupados), fazemos um split. 
        IMPORTANTE: inserções sempre acontecem em folhas. Janelas intermediárias só são atualizadas quando acontece o split
                CASOS A SEREM CONSIDERADOS: 
        1. Árvore vazia
        2. Raiz cheia 
        3. Descida, com uma função auxiliar que divide nós cheios no caminho  
    */
    if(root==NULL) root = criaNode(t,1); 
    // Se encheu, fazemos o split
    if(root->tamanho==2*t-1){
        //1. Cria uma nova raiz (novo pai) 
        NodeB *novoPai = criaNode(t,0);
        (novoPai->filhos)[0] = root; 
        split(novoPai,(novoPai->filhos)[0],t,0); 
        // 0 é a posição do filho que está sendo dividido no pai. Como pai não tem ninguém inicialmente, só pode ser zero. 
        root =  novoPai;
    }
    // Com os passos acima, o nó root passado na inserção nunca está cheio! 
    insereNaoCheio(root, x, ini, fim, t); 
    
    return root; 
}
void imprimeNode(NodeB *no){
    for(int j = 0; j < no->tamanho; j++) printf("%d ", no->vetor_entradas[j].chave);
}
// Imprime um nó no formato final pedido pela questão [a,b,c]
void imprimeNodeFormatoFinal(NodeB *no){
    printf("[");
    for(int j = 0; j < no->tamanho; j++){
        if(j > 0) printf(",");
        printf("%d", no->vetor_entradas[j].chave);
    }
    printf("]");
}

// Imprime, da esquerda para a direita, os nós que estão a "nivel" níveis abaixo de 'no'.
// 'primeiro' evita espaço sobrando no início/fim da linha (sem variável global).
void imprimeNivel(NodeB *no, int nivel, int *primeiro){
    if(nivel == 0){
        if(!(*primeiro)) printf(" ");
        imprimeNodeFormatoFinal(no);
        *primeiro = 0;
        return;
    }
    if(no->isFolha) return;
    for(int j = 0; j <= no->tamanho; j++)   // um nó com k chaves tem k+1 filhos
        imprimeNivel(no->filhos[j], nivel - 1, primeiro);
}

void imprimeArvore(NodeB *root){
    if(root == NULL || root->tamanho == 0){
        printf("A arvore esta vazia.");
        return;
    }
    // Todas as folhas têm a mesma profundidade: basta descer pela esquerda
    int altura = 0;
    for(NodeB *no = root; !no->isFolha; no = no->filhos[0]) altura++;

    for(int n = 0; n <= altura; n++){
        int primeiro = 1;
        imprimeNivel(root, n, &primeiro);
        printf("\n");
    }
}
void imprimeEmOrdem(NodeB *root){
    if(root==NULL){
        printf("A arvore esta vazia."); 
        return; 
    }    
    NodeB **f = root->filhos;
    Entrada *v = root->vetor_entradas; 
    if(!root->isFolha){
        for(int i=0;i<root->tamanho+1;i++) {
            imprimeEmOrdem(f[i]);
            if(i<root->tamanho) printf("%d ",v[i].chave); // No loop, o 'i' pode atingir valores indevidos no vetor v, printando lixo
        }   
        
    } else imprimeNode(root);
}
void liberarNode(NodeB *root){
    free(root->vetor_entradas);
    free(root->filhos);
    free(root); 
}
void liberarArvore(NodeB *root){
    if(root==NULL) return;     
    NodeB **f = root->filhos;
    Entrada *v = root->vetor_entradas; 
    if(!root->isFolha){
        for(int i=0;i<root->tamanho+1;i++) {
            liberarArvore(f[i]);
        }  
        root->isFolha = 1; 
    } else liberarNode(root);
}
int main(void){
    NodeB *root = NULL;   // tudo local, sem variável global
    int t = 0;
    char cmd;

    while(scanf(" %c", &cmd) == 1 && cmd != 'f'){
        if(cmd == 'c'){
            scanf("%d", &t);
            liberarArvore(root);   // trata NULL por dentro
            root = NULL;          // a raiz nova nasce no primeiro 'i'
        }
        else if(cmd == 'i'){
            int x;
            long ini, fim;
            scanf("%d %ld %ld", &x, &ini, &fim);
            if(search(root, x) == NULL)   // duplicata: ignora
                root = insert(root, t, x, ini, fim);
        }
        else if(cmd == 'b'){
            int x;
            scanf("%d", &x);
            Entrada *e = search(root, x);
            if(e == NULL) printf("%d nao esta na arvore\n", x);
            else printf("%d: %ld %ld\n", x, e->inicio, e->fim);
        }
        else if(cmd == 'p') imprimeArvore(root);
        else if(cmd == 'l') {
            imprimeEmOrdem(root);
            printf("\n");
        } 
    }

    liberarArvore(root);
    return 0;
}
