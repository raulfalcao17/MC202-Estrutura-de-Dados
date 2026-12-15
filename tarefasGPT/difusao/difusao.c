# include <stdio.h>
# include <stdlib.h>
# include <math.h>
# define MIN_CHANGE 0.0001


 /*                      LISTA DE ADJACÊNCIAS: 
    Cada posição do vetor aponta para uma lista (ligada ou dinâmica) contendo os 
    vértices adjacentes. A ordem dos vizinhos na lista geralmente não importa. 
 */

// Ajutes: 1. como guardar estados antigos; 2. Implementar a questão da MIN_CHANGE

 typedef struct Node{
    int id; 
    double estado; 
    struct Node *next;  
} Node; 
typedef struct{
    double estado;
    Node *head; 
    int tamanho; // O tamanho será a quantidade de vizinhos
    int marcado; 
} Lista; 
typedef struct {
    Lista *grafo; // Guarda um vetor de listas
}Grafo; 

void insereNaLista(Lista *lista,Node *nodeInserido){
    nodeInserido->next = lista->head; 
    lista->head = nodeInserido;
    (lista->tamanho)++; 
}
// Para cada vizinho de um vértice, usamos o id para avançarmos para o próximo (pois o id tá mapeado no vetor).
// A cada vizinho, aumenta-se uma distância. Faz-se isso até d chegar a ao D. 

Grafo *criaGrafo(int N,int E){
    Grafo *grafo = malloc(sizeof(Grafo));
    Lista *lista = calloc(N,sizeof(Lista));
    for (int i = 0; i < N; i++) {
        int id;
        double val;
        scanf("%d %lf", &id, &val);
        lista[id].estado= val;  
    }
    for (int i = 0; i < E; i++) {
        int id_u, id_v;
        scanf("%d %d", &id_u, &id_v);

        Node *u = malloc(sizeof(Node));
        Node *v = malloc(sizeof(Node));
        
        u->id = id_u; 
        u->estado = lista[id_u].estado; 
        
        u->next = NULL; 

        v->id = id_v; 
        v->estado = lista[id_v].estado; 
        v->next = NULL; 

        insereNaLista(&lista[id_u],v);
        insereNaLista(&lista[id_v],u);
    }
    grafo->grafo = lista; 
    return grafo;
}
void atualizaNode(Grafo *grafo,int id,int N,int D){
    Lista *listaAdj = grafo->grafo;
    for(int i=0;i<N;i++) listaAdj[i].marcado = 0; 
    listaAdj[id].marcado = 1; 
    double soma_estados = listaAdj[id].estado; 
    int quant_vertices = 1; // Começa em 1 pois contamos o vértice em si  
    
    int  Fila[2*N];
    int inicio = 0;
    int topo = 0; 
    
    Fila[inicio] = id; 
    listaAdj[id].marcado = 1; 
    topo++; 
    int tn = 1; 
    int nivel = 1; 
    while(inicio<topo && nivel<=D){
        int add = 0; 
        for(int num_ver = 0;num_ver < tn; num_ver++){
        int id_atual = Fila[inicio];
        inicio++; 
        Node *vizinho_atual = listaAdj[id_atual].head;
        // Esse loop deve rodar a mesma quantidade de vezes que o tamanho do nivel atual
            for(int i=0;i<listaAdj[id_atual].tamanho;i++){
                int id_vizinho = vizinho_atual->id; 
                if(!listaAdj[id_vizinho].marcado){
                    listaAdj[id_vizinho].marcado = 1;
                    soma_estados = soma_estados + vizinho_atual->estado;
                    quant_vertices = quant_vertices + 1; 
                    Fila[topo] = id_vizinho; 
                    topo++; 
                    add ++; 
                }
            vizinho_atual = vizinho_atual->next; 
            }
        }
        tn = add; 
        nivel++; 
    }
 
    listaAdj[id].estado = listaAdj[id].estado;
    listaAdj[id].estado = (soma_estados)/quant_vertices;
    // printf("Novo estado de %d: %.2f\n",id,listaAdj[id].estado);
}
void atualizaSatelites(Grafo *grafo,int id,int N){
    Lista *listaAdj = grafo->grafo;

    Node *atual = listaAdj[id].head; 
    for(int i=0;i<listaAdj[id].tamanho;i++){
        int id_viz = atual->id;
        double novo_estado = listaAdj[id_viz].estado;
        atual->estado = novo_estado;
        atual = atual->next; 
    }
}

int atualizaGrafo(Grafo *grafo,int N,int E,int K, int D){
    Lista *listaAdj = grafo->grafo;
    for(int i=0;i<K;i++){
        double max_change = 0; 
        for(int id=0;id<N;id++){
            double estado_inicial = listaAdj[id].estado; 
            atualizaNode(grafo,id,N,D); 
            double estado_final = listaAdj[id].estado; 
            if(fabs(estado_final-estado_inicial)>max_change) max_change = fabs(estado_final-estado_inicial);
        } 
        // Depois de atualizar o estado dos nós 'principal', é necessário atualizar os nós 'satélites' que ficam na lista
        for(int id=0;id<N;id++) atualizaSatelites(grafo,id,N);
        if(max_change<MIN_CHANGE){
            return i+1;  
            break; 
    }
}
    return K; 
}


void imprimeGrafo(Grafo *g,int N){
    Lista *listaAdj = g->grafo; 
    for(int i=0;i<N;i++){
        printf("Vertice %d: %.2f\n",i,listaAdj[i].estado); 
    }
}


int main(void) {
    int N, E, K, D;
    if (scanf("%d %d %d %d", &N, &E, &K, &D) != 4) {
        return 1;
    }
    Grafo *g = criaGrafo(N,E);
    int iteracoes = atualizaGrafo(g,N,E,K,D);
    imprimeGrafo(g,N);
    printf("Iteracoes: %d\n",iteracoes);

    return 0;
}