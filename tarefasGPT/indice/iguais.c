void pisoTeto(root *A,int k,Node *p,Node *t){
    p = NULL;
    t = NULL; 
    if(k==A->num){
        p=A;
        t=A;
        return; 
    }else if(K<A->num){
        t = A; 
        p = A->left;
        if(p) pisoTeto;
    }
}