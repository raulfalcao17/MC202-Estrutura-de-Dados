// Verifica se uma lista encadeada é zuada (cíclica)
int is_zoada(Node *lista){ 
    if(lista==NULL) return 0;
    /*A ideia é usar dois ponteiros que avançam em velocidade diferentes*/
    Node *lento = lista; 
    Node *rapido = lista;
    while(rapido!=NULL && rapido->next!=NULL){
        lento = lento->next; // lento avança de 1 em 1 
        rapido=rapido_.next->next; // rápido de 2 em 2
        if(lento==rapido) return 1; 
    }
    return 0;
}
