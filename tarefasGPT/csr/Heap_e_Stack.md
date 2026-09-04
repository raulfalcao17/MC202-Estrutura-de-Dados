# Memória Stack e Heap

Quando um programa é executado, o sistema operacional fornece a ele um **espaço de endereçamento virtual**. Esse espaço é organizado em diferentes regiões, entre elas a **Stack** e o **Heap**.

É importante entender que Stack e Heap **não são tipos diferentes de RAM**. São regiões do espaço de memória virtual de um processo, que são posteriormente mapeadas para a memória física (RAM) pelo sistema operacional e pelo hardware.

## Memória Virtual

Cada processo possui seu próprio espaço de endereçamento virtual. O programa trabalha com esses endereços virtuais, enquanto o sistema operacional e o hardware fazem a tradução para endereços da memória física.

De forma simplificada:

              PROGRAMA
                  │
                  ↓
       ┌─────────────────────┐
       │   MEMÓRIA VIRTUAL   │
       │                     │
       │       Stack         │
       │                     │
       │       Heap          │
       │                     │
       │   Dados globais     │
       │                     │
       │      Código         │
       └─────────────────────┘
                  │
                  │ tradução
                  ↓
       ┌─────────────────────┐
       │    MEMÓRIA FÍSICA   │
       │        (RAM)        │
       └─────────────────────┘

Isso significa que um endereço como `0x55a8c3f12010`, visto por um programa, é normalmente um **endereço virtual**, e não diretamente uma posição física na RAM.

---

# Stack

A **Stack (pilha)** é uma região utilizada principalmente para armazenar informações relacionadas à execução das funções.

Por exemplo:

```c
void funcao(void) {
    int x = 10;
    int y = 20;
}
```

As variáveis locais `x` e `y` normalmente ficam na Stack.

A Stack possui gerenciamento **automático**. Quando uma função é chamada, espaço é reservado para suas informações; quando ela termina, esse espaço pode ser reutilizado.

função começa
      ↓
espaço para variáveis locais
      ↓
função executa
      ↓
função termina
      ↓
espaço pode ser reutilizado
```

Por isso, não precisamos fazer:


free(x);
```

para uma variável local como `x`.

## Exemplo de vetor na Stack

```c
void funcao(void) {
    int A[5];
}
```

Nesse caso, os elementos do vetor são armazenados na Stack.

---
# Heap
O **Heap** é uma região utilizada para **alocação dinâmica de memória**.
Em C, podemos solicitar memória utilizando funções como:
```c
malloc()
calloc()
realloc()
```
Por exemplo:

```c
int *A = malloc(5 * sizeof(int));
```

Nesse caso, temos duas coisas diferentes:

```text
STACK                         HEAP

┌──────────────┐              ┌─────┬─────┬─────┬─────┬─────┐
│ A            │─────────────→│ int │ int │ int │ int │ int │
└──────────────┘              └─────┴─────┴─────┴─────┴─────┘
```

A variável `A` é um **ponteiro** e normalmente fica na Stack.

O espaço reservado pelo `malloc` fica no Heap.

Assim:

* `A` → contém um endereço;
* `*A` → acessa o conteúdo armazenado nesse endereço.

---

# Stack × Heap

| Característica       | Stack                                         | Heap                          |
| -------------------- | --------------------------------------------- | ----------------------------- |
| Gerenciamento        | Automático                                    | Manual                        |
| Alocação dinâmica    | Não é sua finalidade                          | Sim                           |
| Funções relacionadas | Chamadas de função e variáveis locais         | `malloc`, `calloc`, `realloc` |
| Liberação            | Automática                                    | `free()`                      |
| Tempo de vida        | Geralmente ligado ao escopo/chamada da função | Até a memória ser liberada    |
| Exemplo              | `int A[10];`                                  | `int *A = malloc(...);`       |

---

# Uma diferença importante

Compare:

```c
int A[5];
```

com:

```c
int *A = malloc(5 * sizeof(int));
```

Na primeira situação:

```text
STACK

┌─────┬─────┬─────┬─────┬─────┐
│ int │ int │ int │ int │ int │
└─────┴─────┴─────┴─────┴─────┘
```

Na segunda:

```text
STACK                         HEAP

┌──────────┐                 ┌─────┬─────┬─────┬─────┬─────┐
│ A        │────────────────→│ int │ int │ int │ int │ int │
└──────────┘                 └─────┴─────┴─────┴─────┴─────┘
```

Essa diferença é fundamental para entender ponteiros e alocação dinâmica em C.

---

# Por que usar o Heap?

Uma das principais vantagens da alocação dinâmica é poder controlar **quanto tempo a memória continuará existindo**.

Por exemplo:

```c
int *criaVetor(int n) {
    int *A = malloc(n * sizeof(int));

    return A;
}
```

A memória alocada continua existindo mesmo depois que `criaVetor()` termina.

Isso é diferente de:

```c
int *criaVetor(int n) {
    int A[n];

    return A; // ERRO
}
```

Nesse caso, `A` é um vetor local na Stack. Quando a função termina, sua existência como variável local acaba. Retornar seu endereço resulta em comportamento indefinido.

---

# `free()` e gerenciamento do Heap

Como a memória do Heap é gerenciada manualmente, precisamos liberá-la quando não for mais necessária:

```c
int *A = malloc(100 * sizeof(int));

/* usa A */

free(A);
```

Esquecer de liberar memória pode causar um **memory leak**.

Por outro lado, acessar a memória depois de liberá-la também é um erro:

```c
free(A);

A[0] = 10; // ERRO
```

Esse tipo de problema é chamado de **use-after-free** e resulta em comportamento indefinido.

---

# Stack, Heap e RAM

É importante separar três conceitos:

### 1. Stack e Heap

São regiões utilizadas dentro do espaço de memória de um processo.

### 2. Memória virtual

É o espaço de endereços que o processo enxerga e utiliza.

### 3. Memória física

É a memória real da máquina, como a RAM.

A relação pode ser representada assim:

```text
              PROCESSO
                 │
                 ↓
        MEMÓRIA VIRTUAL
        ┌───────────────┐
        │    Stack      │
        │               │
        │     Heap      │
        │               │
        │    Dados      │
        │    Código     │
        └───────────────┘
                 │
                 │
                 ↓
        MEMÓRIA FÍSICA
              (RAM)
```

Portanto, **não existe necessariamente um pedaço físico da RAM permanentemente reservado como "Stack" e outro como "Heap"**. A organização em Stack e Heap é feita no espaço de memória do processo, e o sistema operacional gerencia o mapeamento para a memória física.

---

# Resumo

> **Stack e Heap são regiões da memória virtual de um processo.**

* **Stack:** usada principalmente para chamadas de função e variáveis locais; seu gerenciamento é automático.
* **Heap:** usada para alocação dinâmica; em C, normalmente é gerenciada através de `malloc()` e `free()`.
* Um **ponteiro** pode estar na Stack enquanto aponta para uma região do Heap.
* Os endereços utilizados pelo programa são normalmente **endereços virtuais**, que são traduzidos para a memória física.
* Stack e Heap **não são dois tipos diferentes de RAM**.
* A RAM é a memória física que fica por trás do sistema de memória virtual.

Uma forma simples de lembrar:

```text
Stack → memória automática, ligada à execução das funções

Heap  → memória dinâmica, controlada pelo programa

RAM   → memória física da máquina

Memória virtual → espaço de endereços que o processo enxerga
```
