
100%
#include <stdlib.h>
#include <stdio.h>
#include <errno.h>
#include <string.h>


struct no {
  int idade;
  char nome[50];
  long cpf;
  struct no *prox;
};

typedef struct no no;


struct lista {
  no* cabeca;
  long n;
};

typedef struct lista lista;



no pega(lista* L1, long i) {

  no* p = L1->cabeca;
  for (long j=0; j<i; j++)
    p = p->prox;

  return *p;
}


/*
  Insere um nó na lista que vai ocupar a posição i,
  convencionando que o cabeça esta na posição 0.
*/
int inserir(lista* L1, long i, char* nome, int idade, long cpf) {

  no* novo = malloc(sizeof(no));
  if (novo == NULL)
    return 0;

  strcpy(novo->nome,nome);
  novo->idade = idade;
  novo->cpf = cpf;

  if (i == 0) {
    novo->prox = L1->cabeca;
    L1->cabeca = novo;
  }
  else {
    no* p = L1->cabeca;
    long j = 0;
    while (j < i-1) {
      p = p->prox;
      j++;
    }

    novo->prox = p->prox;
    p->prox = novo;
  }

  return 1;
}



int inserir_no_fim(lista* L1, char* nome, int idade, long cpf) {

  no* novo = malloc(sizeof(no));
  if (novo == NULL)
    return 0;

  strcpy(novo->nome,nome);
  novo->idade = idade;
  novo->cpf = cpf;

  if (L1->cabeca == NULL) {
    novo->prox = NULL;
    L1->cabeca = novo;
  }
  else {
    no* p = L1->cabeca;
    while (p->prox != NULL)
      p = p->prox;

    novo->prox = NULL;
    p->prox = novo;
  }

  return 1;
}




int inserir_no_inicio(lista* L1, char* nome, int idade, long cpf) {

  no* novo = malloc(sizeof(no));
  if (novo == NULL)
    return 0;

  strcpy(novo->nome,nome);
  novo->idade = idade;
  novo->cpf = cpf;

  novo->prox = L1->cabeca;
  L1->cabeca = novo;

  return 1;
}



void imprimir(lista* L1) {

  for (no* p = L1->cabeca ; p != NULL; p = p->prox)
    printf("%s %d %ld\n",p->nome,p->idade,p->cpf);

}


void limpa(lista* L1) {

  while (L1->cabeca != NULL) {
    no* p = L1->cabeca;
    L1->cabeca = L1->cabeca->prox;
    free(p);
  }

  L1->cabeca = NULL;
}
lista* intercala(lista* A, lista* B) {

  no* a = A->cabeca;
  no* b = B->cabeca;

  lista* C = malloc(sizeof(lista));
  C->cabeca = NULL;

  no* c = NULL;
  no* ultimo = NULL;

  int de_a = 1;

  // Copia de a e b alternadamente:
  while (a != NULL && b != NULL) {

    no* novo = malloc(sizeof(no));
    if (novo == NULL)
      return 0;

    if (de_a) {
      *novo = *a;
      a = a->prox;
    }
    else {
      *novo = *b;
      b = b->prox;
    }

    de_a = !de_a;
    if (ultimo == NULL) {
      // Roda na primeira inserção 
      c = novo;
      novo->prox = NULL;
      ultimo = novo;
    }
    else {
      novo->prox = NULL;
      ultimo->prox = novo;
      ultimo = novo;
    }
  }

  // Insere a sobra de A:
  while (a != NULL) {
    // Se A já acabou, não roda 

    no* novo = malloc(sizeof(no));
    if (novo == NULL)
      return 0;

    *novo = *a;
    // Copia os registros do nó A nos registro do nó novo
    a = a->prox;

    if (ultimo == NULL) {
      c = novo;

      novo->prox = NULL;
      ultimo = novo;
    }
    else {
      novo->prox = NULL;
      ultimo->prox = novo;
      ultimo = novo;
    }
  }

  // Insere a sobra de B:
  while (b != NULL) {
    // Se B já acabou, não roda

    no* novo = malloc(sizeof(no));
    if (novo == NULL)
      return 0;

    *novo = *b;
    b = b->prox;

    if (ultimo == NULL) {
      c = novo;

      novo->prox = NULL;
      ultimo = novo;
    }
    else {
      novo->prox = NULL;
      ultimo->prox = novo;
      ultimo = novo;
    }
  }
}
lista* intercala1(lista* A, lista* B) {

  no* a = A->cabeca;
  no* b = B->cabeca;

  lista* C = malloc(sizeof(lista));
  C->cabeca = NULL;

  no* c = NULL;
  no* ultimo = NULL;

  int de_a = 1;

  // Copia de a e b alternadamente:
  while (a != NULL || b != NULL) {

    no* novo = malloc(sizeof(no));
    if (novo == NULL)
      return 0;

    if ((de_a && a != NULL) || b == NULL) {
      *novo = *a;
      a = a->prox;
    }
    else if ((!de_a && b != NULL) || a == NULL) {
      *novo = *b;
      b = b->prox;
    }

    de_a = !de_a;

    if (ultimo == NULL) {
      c = novo;

      novo->prox = NULL;
      ultimo = novo;
    }
    else {
      novo->prox = NULL;
      ultimo->prox = novo;
      ultimo = novo;
    }
  }
}
lista* intercala2(lista* A, lista* B) {
  // Utiliza lógica de um ponteiro duplo que guarda o endereço onde o próximo nó será inserido 
    no* a = A->cabeca;
    no* b = B->cabeca;

    lista* C = malloc(sizeof(lista));
    if (C == NULL) return NULL;
    C->cabeca = NULL;

    // Ponteiro duplo apontando inicialmente para onde a cabeça deve ir
    no** atual_C = &(C->cabeca);

    int de_a = 1;

    // Copia de A e B alternadamente
    while (a != NULL && b != NULL) {
        no* novo = malloc(sizeof(no));
        if (novo == NULL) return NULL;

        if (de_a) {
            *novo = *a;
            a = a->prox;
        } else {
            *novo = *b;
            b = b->prox;
        }
        novo->prox = NULL;

        // Conecta o novo nó na lista C
        *atual_C = novo;
        // Avança o ponteiro duplo para o campo 'prox' do nó recém-inserido
        atual_C = &(novo->prox);

        de_a = !de_a;
    }

    // Insere a sobra de A
    while (a != NULL) {
        no* novo = malloc(sizeof(no));
        if (novo == NULL) return NULL;

        *novo = *a;
        a = a->prox;
        novo->prox = NULL;

        *atual_C = novo;
        atual_C = &(novo->prox);
    }

    // Insere a sobra de B
    while (b != NULL) {
        no* novo = malloc(sizeof(no));
        if (novo == NULL) return NULL;

        *novo = *b;
        b = b->prox;
        novo->prox = NULL;

        *atual_C = novo;
        atual_C = &(novo->prox);
    }

    return C;
}
int main(void) {

  lista* L = malloc(sizeof(lista));
  L->cabeca = NULL;


  inserir(L,0,"Pessoa 1", 11, 123457890);
  inserir(L,1,"Pessoa 2", 21, 213457890);
  inserir(L,2,"Pessoa 3", 31, 321457890);
  inserir(L,3,"Pessoa 4", 41, 432157890);
  inserir(L,2,"Pessoa 5", 51, 543217890);

  imprimir(L);

  no x = pega(L,2);

  printf("-->%s %d %ld\n",x.nome,x.idade,x.cpf);

  limpa(L);
  L = NULL;
}