# include <stdio.h>
# include <stdlib.h>
# include <stdint.h>
# define MAX_FATOR_CARGA 0.7
# define LIMITE_EXPULSOES 50
#include <time.h>
#define PRIME 2147483647LL

// STRUTCT E FUNÇÃO PARA CRIAR UMA FAMÍLIA UNIVERSAL DE FUNÇÕES HASHING
typedef struct{
    long a;
    long b;
    long m;
} FuncaoHashing; 

FuncaoHashing criaFuncaoHashing(long m){
    // hashing universal: h(a,b,k) = ((a+b.k)mod p) mod M
    FuncaoHashing fh;
    fh.a = PRIME;
    fh.m = m;
    // Sorteia 'a' e 'b'
    fh.a = (rand() % (PRIME- 1)) + 1;
    fh.b = rand() % PRIME;
    return fh;
}
long calculaHash(FuncaoHashing *hf, long k){
    long long kk = k % PRIME;       // pode ser negativo
    if (kk < 0) kk += PRIME;        // agora 0 <= kk < PRIME
    long long resultado = ((long long) hf->a * kk + hf->b) % PRIME;
    return resultado % hf->m;
}
// STRUCTS PARA CONSTRUIR A TABELA HASH
typedef struct Node{
    long long chave; 
    int valor; 
    int isVazio; 
} Node;

typedef struct HashTable{
    int tamanho; // Fixo e pré-estabelecido
    int espacos_ocupados; // Varia a medida que uma nova posição é alcançada
    FuncaoHashing fh1;
    FuncaoHashing fh2;  
    Node *tabela; 
}HashTable;

Node *criaVetor(int tamanho){
    Node *novo_vetor = malloc(tamanho*sizeof(Node)); 
        for (int i = 0; i < tamanho; i++){
            novo_vetor[i].chave = 0;
            novo_vetor[i].valor = 0; 
            novo_vetor[i].isVazio = 1; 
        }
    return novo_vetor; 
}
void liberaVetor(Node *vetor){
    free(vetor); 
}

HashTable *criaTabelaHash(int n){
    // Na tabela, as posições de 0 a 2*n+1 serão relativas a tabela 1. Já de 2*n+2 até 4*n-1 serão relativas a tabela 2 
    HashTable *h = malloc(sizeof(HashTable));
    if(n>0){
    h->tamanho = 4*n;
    h->tabela = criaVetor(h->tamanho);  // Consideramos que a tabela tem tamanho 2*(quantidade_de_elementos)+1
    h->fh1 = criaFuncaoHashing((h->tamanho)/2); // A função vai gerar sempre uma posição entre 0 e 2*n+1. 
    h->fh2 = criaFuncaoHashing((h->tamanho)/2);
    h->espacos_ocupados = 0;
    }
    return h;
}
int buscar(HashTable *h,long long chaveBuscada){
    Node *tabela = h->tabela;
    // Primeiro procura na tabela 1
    int pos = calculaHash(&(h->fh1),chaveBuscada);
    if(tabela[pos].chave==chaveBuscada && !tabela[pos].isVazio) return 1;

    // Se não encontrou, procura na tabela 2 
    pos = h->tamanho/2 + calculaHash(&(h->fh2),chaveBuscada);
    if(tabela[pos].chave==chaveBuscada && !tabela[pos].isVazio) return 2;

    // Se não encontrou em nenhuma, retorna 0 
    return 0; 
}
void remover(HashTable *h,long long chaveRemovida){
    Node *tabela = h->tabela;
    if(buscar(h,chaveRemovida)==1){
        int pos = calculaHash(&(h->fh1),chaveRemovida);
        tabela[pos].chave = 0; 
        tabela[pos].valor = 0;
        tabela[pos].isVazio = 1; 
        h->espacos_ocupados--;  
    }
    if(buscar(h,chaveRemovida)==2){
        int pos = h->tamanho/2 + calculaHash(&(h->fh2),chaveRemovida);
        tabela[pos].isVazio = 1; 
        h->espacos_ocupados--; 
    }
}
int insercaoSimples(HashTable *h,long long *chaveInserida,int *valorInserido){
    // FUNÇÃO QUE TENTA INSERIR E PARA QUANDO O LIMITE DE EXPULSÕES É ATINGIDO
    // Chave já existe, e está ou na tabela 1 ou na 2: apenas atualizamos
    Node *tabela = h->tabela;
    if(buscar(h,*chaveInserida)==1){
        int pos = calculaHash(&(h->fh1),*chaveInserida);
        tabela[pos].chave = *chaveInserida;
        tabela[pos].valor = *valorInserido; 
        tabela[pos].isVazio = 0;
        return 1; 
    }
    if(buscar(h,*chaveInserida)==2){
        int pos = h->tamanho/2 + calculaHash(&(h->fh2),*chaveInserida);
        tabela[pos].chave = *chaveInserida;
        tabela[pos].valor = *valorInserido;
        tabela[pos].isVazio = 0; 
        return 1; 
    }
    // Chave não está na tabela: procuramos posições válidas 
    int contador_expulsoes = 0; 
    int t = 0; // 0 se refere a tabela 1, e 1 se refere a tabela 2. 
    while(contador_expulsoes<LIMITE_EXPULSOES){
        int pos = calculaHash(&h->fh1,*chaveInserida);
        if(!t) pos = calculaHash(&h->fh1,*chaveInserida);  
        else pos = h->tamanho/2 + calculaHash(&h->fh2,*chaveInserida);
        if(tabela[pos].isVazio ){ 
            tabela[pos].chave = *chaveInserida;
            tabela[pos].valor = *valorInserido; 
            tabela[pos].isVazio = 0;
            (h->espacos_ocupados)++;
            return 1; // Inseriu ou atualizou 
        }
        // Se não está vazia, substitui e o elemento expulso vai ser inserido na outra tabela. Ou seja, trocamos os elementos
        long long temp_chave = tabela[pos].chave;
        tabela[pos].chave = *chaveInserida; 
        *chaveInserida = temp_chave;
        
        int temp_valor = tabela[pos].valor;
        tabela[pos].valor = *valorInserido; 
        *valorInserido = temp_valor; 
        t = !t; 
        contador_expulsoes++; 
    }
    return 0; // Se retornar 0, é porque estourou o limite 
}
void redimensiona(HashTable *h)
{
    int novo_tamanho = 2 * (h->tamanho);
    Node *novo_vetor = criaVetor(novo_tamanho);

    Node *tabela_antiga = h->tabela;
    int tamanho_antigo = h->tamanho;

    h->tabela = novo_vetor;
    h->tamanho = novo_tamanho;
    h->espacos_ocupados = 0;

    // Cria novas funções de hashing para o novo tamanho
    h->fh1 = criaFuncaoHashing(novo_tamanho / 2);
    h->fh2 = criaFuncaoHashing(novo_tamanho / 2);

    // Reinsere os elementos válidos da tabela antiga na nova tabela
    for (int i = 0; i < tamanho_antigo; i++) {
	if (!tabela_antiga[i].isVazio) {
	    long long chave = tabela_antiga[i].chave;
	    int valor = tabela_antiga[i].valor;

	    // Tenta inserir na nova tabela. 
	    // Caso estoure o limite de expulsões durante o rehash, redimensionamos novamente de forma segura.
	    while (insercaoSimples(h, &chave, &valor) == 0) {
		int novo_tam_extra = 2 * h->tamanho;
		Node *extra_vetor = criaVetor(novo_tam_extra);
		liberaVetor(h->tabela);
		h->tabela = extra_vetor;
		h->tamanho = novo_tam_extra;
		h->fh1 = criaFuncaoHashing(novo_tam_extra / 2);
		h->fh2 = criaFuncaoHashing(novo_tam_extra / 2);
		h->espacos_ocupados = 0;
	    }
	}
    }
    // Libera a memória do vetor antigo 
    liberaVetor(tabela_antiga);
}
void insercao(HashTable *h, long long chaveInserida, int valorInserido)
{
    if ((double) (h->espacos_ocupados + 1) / h->tamanho >= MAX_FATOR_CARGA)
	redimensiona(h);
    // Se falhar, o elemento que sobrou ainda não está na tabela: redimensiona e reinsere
    while (!insercaoSimples(h, &chaveInserida, &valorInserido))
	redimensiona(h);
}
void liberaHashTable(HashTable *h){
    liberaVetor(h->tabela);
    free(h);
}
int main(void){
    srand(time(NULL));
    HashTable *h = NULL; 
    char comando; 
    // Lemos um comando por vez, até encontrar 'f' (ou acabar a entrada)
    while(scanf(" %c",&comando)==1 && comando!='f'){
        if(comando=='c'){
            int n; 
            scanf("%d",&n);
            // Se já havia uma tabela, ela é descartada e dá lugar a nova
            if(h!=NULL) liberaHashTable(h);
            h = criaTabelaHash(n);
        }
        else if(comando=='i'){
            long long chave;
            int valor;
            scanf("%lld %d",&chave,&valor);
            insercao(h,chave,valor); // Se a chave já existe, o valor é atualizado
        }
        else if(comando=='r'){
            long long chave;
            scanf("%lld",&chave);
            remover(h,chave); 
        }
        else if(comando=='b'){
            long long chave;
            scanf("%lld",&chave);
            int onde = buscar(h,chave); // 0: não está; 1: tabela 1; 2: tabela 2
            if(onde==0) printf("%lld -> !E\n",chave);
            else{
                // A buscar só diz em qual tabela está, então calculamos a posição para ler o valor
                int pos;
                if(onde==1) pos = calculaHash(&(h->fh1),chave);
                else pos = h->tamanho/2 + calculaHash(&(h->fh2),chave);
                printf("%lld -> %d\n",chave,(h->tabela)[pos].valor);
            } 
        }
    }
    if(h!=NULL) liberaHashTable(h);
    // Comando 'f': liberamos toda a memória alocada
    return 0;
}