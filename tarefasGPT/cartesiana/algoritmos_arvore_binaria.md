## Algoritmo de criação da Árvore Cartesiana a partir do vetor A 



## Algoritmo de percurso em largura 
Nesse algoritmo, utilzamos uma fila. Para ela, usamos duas variáveis de controle: inicio (que aumenta nas remoções) e fim (que aumenta nas inserções)
    Seja F uma fila vazia;
    Enquanto F não for vazia{
        Node *atual = desenfileira(F);
        printf(atual->valor);
        if(atual->left!=NULL)  enfileira(F,atual->left);
        if(atual->right!=NULL) enfileira(F,atual->right); 
    }
## Algortimo de impressão do percurso em largua
 
 Para cada iteração, o primeiro nó da fila sai e seu filhos são enfileirados logo em seguida.
    Iteração 0: Temos apenas a raiz (nos_no_nivel = 1)
    Iteração 1: Para essa iteração, a raiz sai e seus dois filhos são adicionados(nos_no_nivel = 2)
    Iteração 2: Para essa iteração, os dois filhos da raiz saem e seus filhos são adiciona (nos_no_nivel=3)
    E assim por diante... 