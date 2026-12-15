// A entrada lê 'n' até encontrar o valor 0
    while (scanf("%d", &n) == 1 && n != 0) {
        int *A = (int *)malloc(n * sizeof(int));
        if (A == NULL) {
            return 1;
        }

        // Lê os n elementos do vetor A
        for (int i = 0; i < n; i++) {
            scanf("%d", &A[i]);
        }

        // Chamada da função com a lógica do seu algoritmo
        int *AC = calloc(tamanho*sizeof(int));
        cartesiana(A,AC,0,n);

        free(A);
    }

    return 0;