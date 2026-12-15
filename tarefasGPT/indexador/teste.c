Node *insere(Node *root,Node*e){
    if(root==NULL) return e; 
    if(e->chave < root->chave) root->prev = insere(root->prev,e);
    else if(e->chave > root->chave) root->next = insere(root->next,e);
    
    root->altura = maior(alturaNode(root->prev),alturaNode(root->next))+1; 
    root = balancearArvore(root); 
    return root; 
}
Node *ll_to_AVL(Node *root,Node *LL){
    Node *atual = LL; 
    while(atual!=NULL){
        root = insere(root,atual); 
        atual = atual->next; 
    }
    return root; 
}