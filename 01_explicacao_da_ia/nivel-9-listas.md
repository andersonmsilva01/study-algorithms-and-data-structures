---
titulo: Nível 9 — Listas
categoria: conceito
tags: [lista, lista-com-vetor, lista-encadeada, lista-dupla, ponteiros, estruturas-de-dados]
fontes: [aula2_pilha_fila_lista.pdf]
atualizado: 2026-12-19
---

# Nível 9 — Listas

Este material organiza o conteúdo de listas de `aula2_pilha_fila_lista.pdf` e corresponde à Lista 9. A aula também trata de filas e pilhas, explicadas em [[nivel-8-filas|Nível 8 — Filas]] e [[nivel-7-pilhas|Nível 7 — Pilhas]]. A ideia central é simples: **a estrutura escolhida determina quais operações serão fáceis, rápidas ou restritas**.

---

## 1. Visão geral


### Explicação simples

- **Pilha:** funciona como uma pilha de pratos. O último prato colocado é o primeiro retirado.
- **Fila:** funciona como uma fila de atendimento. A primeira pessoa que entra é a primeira atendida.
- **Lista:** funciona como uma sequência de itens. É possível acessar, inserir ou remover em posições diferentes.

### Explicação técnica

Pilha, fila e lista são **tipos abstratos de dados (TADs)**. Um TAD é definido principalmente pelas operações que oferece, e não pela forma como os dados ficam guardados internamente.

| Estrutura | Regra principal | Inserção típica | Remoção típica | Exemplo |
|---|---|---|---|---|
| Pilha | LIFO | No topo | No topo | Desfazer ações, chamadas de funções |
| Fila | FIFO | No fim | No início | Atendimento, impressão, escalonamento |
| Lista | Ordem por posição | Início, fim ou meio | Início, fim ou meio | Cadastros e sequências editáveis |

**LIFO** significa *Last In, First Out*: último a entrar, primeiro a sair.

**FIFO** significa *First In, First Out*: primeiro a entrar, primeiro a sair.

Uma mesma estrutura abstrata pode ser implementada de formas diferentes:

- com **arranjo (vetor)**: memória contígua, capacidade normalmente fixa e acesso por índice;
- com **nós encadeados**: memória alocada conforme a necessidade e acesso por ponteiros.

### Interface e encapsulamento

Os exercícios dos PDFs pedem que o programa use operações como `empilha`, `desempilha`, `enfilera` e `desenfilera`, sem acessar os campos internos diretamente. Isso é importante porque:

1. impede que outras partes do programa quebrem as regras da estrutura;
2. permite trocar a implementação interna sem mudar o restante do programa;
3. concentra em um só lugar os testes de cheia, vazia e índices válidos.

```text
Programa usuário
      |
      | chama empilha(), enfilera(), insere()...
      v
Interface da estrutura
      |
      | protege os detalhes internos
      v
Vetor, índices, nós e ponteiros
```

---

## 2. Lista


### 2.1 Conceito

#### Explicação simples

Uma lista é uma sequência em que a posição dos elementos importa e as operações não ficam obrigatoriamente presas a uma única ponta.

```text
posição:   0      1      2      3
         [ 12 ][ 25 ][ 31 ][ 48 ]
```

É possível pedir, por exemplo:

- insira `20` na posição `1`;
- remova o elemento da posição `3`;
- recupere o elemento da posição `2`.

#### Explicação técnica

Uma lista pode oferecer:

- inserção e remoção no início;
- inserção e remoção no fim;
- inserção e remoção em uma posição;
- consulta por posição;
- busca por valor;
- tamanho e destruição.

A regra de acesso da lista é mais flexível que a da pilha e da fila. O custo depende fortemente da implementação escolhida.

### 2.2 Lista com vetor

Os elementos ficam lado a lado na memória:

```text
Antes de inserir 20 na posição 1:
[ 10 ][ 30 ][ 40 ][    ]

1. desloca para a direita:
[ 10 ][ 30 ][ 30 ][ 40 ]

2. grava o novo valor:
[ 10 ][ 20 ][ 30 ][ 40 ]
```

Vantagens:

- acesso direto por índice em **O(1)**;
- boa localidade de memória;
- implementação simples.

Desvantagens:

- capacidade fixa no vetor estático;
- inserir ou remover no meio exige deslocamentos: **O(n)**.

### 2.3 Nível fácil — lista com vetor

```c
#include <stdbool.h>
#include <stdio.h>

#define CAPACIDADE 10

typedef struct {
    int dados[CAPACIDADE];
    int tamanho;
} Lista;

void lista_inicializar(Lista *lista) {
    lista->tamanho = 0;
}

bool lista_inserir(Lista *lista, int posicao, int valor) {
    if (lista->tamanho == CAPACIDADE) return false;
    if (posicao < 0 || posicao > lista->tamanho) return false;

    for (int i = lista->tamanho; i > posicao; i--) {
        lista->dados[i] = lista->dados[i - 1];
    }

    lista->dados[posicao] = valor;
    lista->tamanho++;
    return true;
}

bool lista_remover(Lista *lista, int posicao, int *removido) {
    if (posicao < 0 || posicao >= lista->tamanho) return false;

    *removido = lista->dados[posicao];

    for (int i = posicao; i < lista->tamanho - 1; i++) {
        lista->dados[i] = lista->dados[i + 1];
    }

    lista->tamanho--;
    return true;
}

bool lista_obter(const Lista *lista, int posicao, int *valor) {
    if (posicao < 0 || posicao >= lista->tamanho) return false;
    *valor = lista->dados[posicao];
    return true;
}

void lista_imprimir(const Lista *lista) {
    for (int i = 0; i < lista->tamanho; i++) {
        printf("%d ", lista->dados[i]);
    }
    printf("\n");
}

int main(void) {
    Lista lista;
    int removido;

    lista_inicializar(&lista);
    lista_inserir(&lista, 0, 10);
    lista_inserir(&lista, 1, 30);
    lista_inserir(&lista, 2, 40);

    printf("Original: ");
    lista_imprimir(&lista);

    lista_inserir(&lista, 1, 20);
    printf("Inserção: ");
    lista_imprimir(&lista);

    lista_remover(&lista, 2, &removido);
    printf("Removido: %d\n", removido);
    printf("Final:    ");
    lista_imprimir(&lista);

    return 0;
}
```

Saída:

```text
Original: 10 30 40
Inserção: 10 20 30 40
Removido: 30
Final:    10 20 40
```

### 2.4 Lista simplesmente encadeada

Cada elemento fica em um nó que guarda o dado e o endereço do próximo nó:

```text
início
  |
  v
+------+-------+    +------+-------+    +------+------+
|  10  |   o------->|  20  |   o------->|  30  | NULL |
+------+-------+    +------+-------+    +------+------+
  dado   próximo
```

Os nós não precisam ocupar posições vizinhas na memória. O ponteiro `proximo` mantém a ordem lógica.

Vantagens:

- cresce enquanto houver memória disponível;
- inserir ou remover depois de um nó conhecido custa **O(1)**;
- não é necessário deslocar os outros elementos.

Desvantagens:

- acessar a posição `i` exige seguir os ponteiros: **O(n)**;
- cada nó ocupa memória extra para o ponteiro;
- é obrigatório controlar `malloc` e `free`.

### 2.5 Nível intermediário — lista simplesmente encadeada

Este exemplo guarda ponteiros para o início e para o fim. A remoção procura a primeira ocorrência de um valor.

```c
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    int dado;
    struct No *proximo;
} No;

typedef struct {
    No *inicio;
    No *fim;
    int tamanho;
} Lista;

void lista_inicializar(Lista *lista) {
    lista->inicio = NULL;
    lista->fim = NULL;
    lista->tamanho = 0;
}

bool inserir_fim(Lista *lista, int valor) {
    No *novo = malloc(sizeof *novo);
    if (novo == NULL) return false;

    novo->dado = valor;
    novo->proximo = NULL;

    if (lista->fim == NULL) {
        lista->inicio = novo; /* era uma lista vazia */
    } else {
        lista->fim->proximo = novo;
    }

    lista->fim = novo;
    lista->tamanho++;
    return true;
}

bool remover_valor(Lista *lista, int valor) {
    No *anterior = NULL;
    No *atual = lista->inicio;

    while (atual != NULL && atual->dado != valor) {
        anterior = atual;
        atual = atual->proximo;
    }

    if (atual == NULL) return false;

    if (anterior == NULL) {
        lista->inicio = atual->proximo; /* removeu o primeiro */
    } else {
        anterior->proximo = atual->proximo;
    }

    if (lista->fim == atual) {
        lista->fim = anterior; /* removeu o último */
    }

    free(atual);
    lista->tamanho--;
    return true;
}

void lista_imprimir(const Lista *lista) {
    for (No *no = lista->inicio; no != NULL; no = no->proximo) {
        printf("%d ", no->dado);
    }
    printf("\n");
}

void lista_destruir(Lista *lista) {
    No *atual = lista->inicio;

    while (atual != NULL) {
        No *proximo = atual->proximo;
        free(atual);
        atual = proximo;
    }

    lista->inicio = NULL;
    lista->fim = NULL;
    lista->tamanho = 0;
}

int main(void) {
    Lista lista;

    lista_inicializar(&lista);
    inserir_fim(&lista, 10);
    inserir_fim(&lista, 20);
    inserir_fim(&lista, 30);

    printf("Antes:  ");
    lista_imprimir(&lista);

    remover_valor(&lista, 20);

    printf("Depois: ");
    lista_imprimir(&lista);
    printf("Tamanho: %d\n", lista.tamanho);

    lista_destruir(&lista);
    return 0;
}
```

Saída:

```text
Antes:  10 20 30
Depois: 10 30
Tamanho: 2
```

A procura custa **O(n)**. Depois que o nó é encontrado, a ligação e a liberação custam **O(1)**.

### 2.6 Lista duplamente encadeada

Cada nó conhece o anterior e o próximo:

```text
             +-------------------+
             |                   |
             v                   |
NULL <- [ 10 ] <-> [ 20 ] <-> [ 30 ] -> NULL
          ^                         ^
        início                     fim
```

Isso permite caminhar nos dois sentidos e remover um nó conhecido em **O(1)**, mas exige mais memória e mais cuidado ao atualizar os ponteiros.

Ao inserir `20` entre `10` e `30`, quatro ligações precisam ficar coerentes:

```text
10.proximo  = 20
20.anterior = 10
20.proximo  = 30
30.anterior = 20
```

### 2.7 Nível difícil — lista dupla ordenada

O exemplo insere valores em ordem crescente e permite percorrer a lista nos dois sentidos.

```c
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    int dado;
    struct No *anterior;
    struct No *proximo;
} No;

typedef struct {
    No *inicio;
    No *fim;
    int tamanho;
} ListaDupla;

void inicializar(ListaDupla *lista) {
    lista->inicio = NULL;
    lista->fim = NULL;
    lista->tamanho = 0;
}

bool inserir_ordenado(ListaDupla *lista, int valor) {
    No *novo = malloc(sizeof *novo);
    if (novo == NULL) return false;

    novo->dado = valor;

    No *sucessor = lista->inicio;
    while (sucessor != NULL && sucessor->dado < valor) {
        sucessor = sucessor->proximo;
    }

    if (sucessor == NULL) {
        /* insere no fim */
        novo->anterior = lista->fim;
        novo->proximo = NULL;

        if (lista->fim != NULL) {
            lista->fim->proximo = novo;
        } else {
            lista->inicio = novo;
        }
        lista->fim = novo;
    } else {
        /* insere antes de sucessor */
        novo->proximo = sucessor;
        novo->anterior = sucessor->anterior;

        if (sucessor->anterior != NULL) {
            sucessor->anterior->proximo = novo;
        } else {
            lista->inicio = novo;
        }
        sucessor->anterior = novo;
    }

    lista->tamanho++;
    return true;
}

bool remover_valor(ListaDupla *lista, int valor) {
    No *atual = lista->inicio;

    while (atual != NULL && atual->dado != valor) {
        atual = atual->proximo;
    }

    if (atual == NULL) return false;

    if (atual->anterior != NULL) {
        atual->anterior->proximo = atual->proximo;
    } else {
        lista->inicio = atual->proximo;
    }

    if (atual->proximo != NULL) {
        atual->proximo->anterior = atual->anterior;
    } else {
        lista->fim = atual->anterior;
    }

    free(atual);
    lista->tamanho--;
    return true;
}

void imprimir_crescente(const ListaDupla *lista) {
    for (No *no = lista->inicio; no != NULL; no = no->proximo) {
        printf("%d ", no->dado);
    }
    printf("\n");
}

void imprimir_decrescente(const ListaDupla *lista) {
    for (No *no = lista->fim; no != NULL; no = no->anterior) {
        printf("%d ", no->dado);
    }
    printf("\n");
}

void destruir(ListaDupla *lista) {
    No *atual = lista->inicio;

    while (atual != NULL) {
        No *proximo = atual->proximo;
        free(atual);
        atual = proximo;
    }

    lista->inicio = NULL;
    lista->fim = NULL;
    lista->tamanho = 0;
}

int main(void) {
    ListaDupla lista;

    inicializar(&lista);
    inserir_ordenado(&lista, 30);
    inserir_ordenado(&lista, 10);
    inserir_ordenado(&lista, 40);
    inserir_ordenado(&lista, 20);

    printf("Crescente:   ");
    imprimir_crescente(&lista);

    printf("Decrescente: ");
    imprimir_decrescente(&lista);

    remover_valor(&lista, 30);
    printf("Sem o 30:    ");
    imprimir_crescente(&lista);

    destruir(&lista);
    return 0;
}
```

Saída:

```text
Crescente:   10 20 30 40
Decrescente: 40 30 20 10
Sem o 30:    10 20 40
```

A busca da posição de inserção ou do valor custa **O(n)**. Se o nó já fosse conhecido, inserir antes dele ou removê-lo custaria **O(1)**.

### 2.8 Lista genérica com `void *`

Os slides também apresentam nós capazes de guardar endereços de qualquer tipo:

```c
typedef struct No {
    void *dado;
    struct No *anterior;
    struct No *proximo;
} No;
```

Isso torna a estrutura reutilizável, mas cria uma responsabilidade importante: o código precisa definir **quem libera o objeto apontado por `dado`**.

```text
free(no);        -> libera apenas o nó
free(no->dado);  -> libera o objeto, se ele foi criado com malloc
```

Uma solução robusta é a função de destruição receber um ponteiro para função:

```c
void lista_destruir(Lista *lista, void (*destruir_dado)(void *));
```

Assim, a lista pode liberar cada dado da maneira correta antes de liberar o nó.

---

## 3. Comparação de complexidade

### Operações típicas

| Estrutura/implementação | Consultar extremidade | Inserir na extremidade usada | Remover na extremidade usada | Buscar valor |
|---|---:|---:|---:|---:|
| Lista com vetor | O(1) por índice | O(1) no fim; O(n) no meio | O(1) no fim; O(n) no meio | O(n) |
| Lista simplesmente encadeada | O(1) no início | O(1) após nó conhecido | O(1) após antecessor conhecido | O(n) |
| Lista duplamente encadeada | O(1) nas pontas | O(1) perto de nó conhecido | O(1) para nó conhecido | O(n) |

### Vetor versus encadeamento

| Critério | Vetor | Nós encadeados |
|---|---|---|
| Memória | Contígua | Nós podem ficar separados |
| Capacidade | Normalmente fixa | Cresce enquanto houver memória |
| Acesso por índice | O(1) | O(n) |
| Inserção/remoção no meio | Desloca elementos, O(n) | O(1) se a posição/nó adequado já for conhecido |
| Memória extra | Pouca | Ponteiro(s) em cada nó |
| Falha típica | Índice fora do limite | Ponteiro inválido ou vazamento |

> **Atenção:** localizar a posição em uma lista encadeada continua custando O(n). Dizer que “inserir no meio custa O(1)” só é correto quando o nó anterior/sucessor já é conhecido.

---

## 4. Erros e casos-limite que sempre devem ser testados

- inserir em posição negativa ou maior que o tamanho;
- remover de lista vazia;
- atualizar apenas um dos ponteiros;
- esquecer de atualizar `inicio` ou `fim` ao remover uma ponta;
- perder a referência de um nó antes de executar `free`;
- esquecer de liberar todos os nós.

### Sequência segura para remover um nó

```text
1. guardar o endereço necessário para continuar;
2. religar os vizinhos;
3. atualizar início/fim se necessário;
4. liberar o nó;
5. atualizar o tamanho.
```

---

## 5. Observações e correções dos slides

Os conceitos apresentados nos PDFs estão corretos, mas alguns trechos de código têm pequenos erros de digitação ou dependem de uma convenção que precisa ficar explícita:

1. Na lista com vetor dos slides, aparecem nomes trocados como `x`/`posicao` e `elemtos`/`elementos`. Os exemplos desta nota usam um único nome de forma consistente.
2. Em uma lista simplesmente encadeada, guardar apenas o ponteiro para o último nó torna a **inserção** no fim O(1), mas não torna a **remoção** do fim O(1), porque ainda é preciso encontrar o penúltimo nó. Uma lista dupla resolve isso.
3. Ao inserir o primeiro nó de uma lista encadeada vazia, normalmente é necessário atualizar tanto `inicio` quanto `fim`.
4. Funções que devolvem um valor devem ser declaradas com o tipo correto. Por exemplo, uma função que retorna um elemento não pode ser `void`.

Essas correções não mudam o conceito estudado; apenas evitam acesso fora do vetor, perda de capacidade ou ponteiros inconsistentes.

---

## 6. Como escolher a estrutura

Use esta sequência de perguntas:

```text
Só preciso inserir e remover no mesmo lado?
    |
    +-- sim --> PILHA
    |
    +-- não
         |
         +-- preciso respeitar a ordem de chegada?
         |       |
         |       +-- sim --> FILA
         |       +-- não
         |
         +-- preciso acessar/inserir/remover em posições variadas?
                 |
                 +-- sim --> LISTA
```

Depois escolha a implementação:

- **vetor:** melhor quando a capacidade é conhecida e o acesso por posição é importante;
- **encadeada:** melhor quando o tamanho varia e inserções/remoções por nós conhecidos são frequentes;
- **lista dupla:** melhor quando é necessário caminhar nos dois sentidos ou remover nós conhecidos sem procurar o anterior.

---

## 7. Roteiro de estudo

### Etapa 1 — dominar a interface

Faça primeiro:

- criar/inicializar;
- testar vazia e cheia;
- inserir;
- remover;
- consultar sem remover;
- tamanho;
- esvaziar e destruir.

### Etapa 2 — preservar a estrutura

Pratique:

- imprimir sem destruir;
- copiar;
- comparar;
- inverter;
- remover ocorrências mantendo a ordem.

O ponto principal é conseguir retirar temporariamente os elementos e depois reconstruir a estrutura na mesma ordem.

### Etapa 3 — aplicações clássicas

- inserção/remoção por posição e busca.

### Etapa 4 — desafios de implementação

- lista dupla;
- estruturas genéricas com `void *`.

---

## 8. Checklist antes de considerar um exercício pronto

- [ ] A lista vazia foi testada?
- [ ] A capacidade máxima foi testada, quando existe?
- [ ] As posições inválidas (negativas ou maiores que o tamanho) são recusadas?
- [ ] A função altera somente o que promete alterar?
- [ ] Uma impressão, cópia ou comparação deixa a lista original intacta?
- [ ] Todo `malloc` correspondente é liberado com `free`?
- [ ] `inicio`, `fim` e `tamanho` continuam coerentes?
- [ ] Os casos com zero, um e vários elementos funcionam?
- [ ] A complexidade está de acordo com a estrutura escolhida?

---

## Resumo final

```text
LISTA: acesso flexível por posição ou por nós.

VETOR: índice rápido, capacidade limitada, deslocamentos no meio.
ENCADEADA: tamanho flexível, ponteiros, acesso sequencial.
```

O aprendizado mais importante não é decorar o código. É entender e manter os **invariantes**: na lista, todos os ponteiros precisam formar uma cadeia válida, sem perder nós.

## Vídeos recomendados

> [!tip] Como usar
> Leia primeiro a seção do guia e depois assista ao vídeo correspondente. Se ficar alguma dúvida, volte ao guia. Todos os links foram conferidos em 19/12/2026.

**Em português — canal Programação Descomplicada** (Prof. André Backes, UFU). Aulas curtas, uma ideia por vídeo, com código em C.

| Vídeo | O que ajuda a entender |
|---|---|
| [Aula 03 — Listas: Definição](https://www.youtube.com/watch?v=S6rOYN-UiAA) | O que é uma lista |
| [Aula 04 — Lista Estática Sequencial](https://www.youtube.com/watch?v=rxVrRdF0MTE) | Lista com vetor (sequencial) |
| [Aula 05 — Implementação da Lista Estática](https://www.youtube.com/watch?v=UCDCEjRDYrE) | Implementação da lista com vetor |
| [Aula 06 — Informações da Lista Estática](https://www.youtube.com/watch?v=zO8JAxb1GmA) | Tamanho, cheia e vazia |
| [Aula 07 — Inserção na Lista Estática](https://www.youtube.com/watch?v=IpL31ZkVZSI) | Inserir no início, no meio e no fim |
| [Aula 08 — Remoção na Lista Estática](https://www.youtube.com/watch?v=3KwG_OAB98g) | Remover deslocando os elementos |
| [Aula 60 — Alocação Dinâmica: Introdução](https://www.youtube.com/watch?v=ErOmueylikM) | Pré-requisito: alocação dinâmica |
| [Aula 62 — Alocação Dinâmica: malloc()](https://www.youtube.com/watch?v=iU9CL5d-P5U) | Pré-requisito: `malloc` |
| [Aula 10 — Lista Dinâmica Encadeada](https://www.youtube.com/watch?v=0BDMqra4D94) | Lista encadeada: ideia dos nós |
| [Aula 11 — Implementação da Lista Dinâmica Encadeada](https://www.youtube.com/watch?v=wfC61zUVaos) | Implementação da lista encadeada |
| [Aula 14 — Remoção da Lista Dinâmica Encadeada](https://www.youtube.com/watch?v=67KZx_Rcfgw) | Remover nós sem perder a cadeia |
| [Aula 16 — Lista Dinâmica Duplamente Encadeada](https://www.youtube.com/watch?v=pWh_nJ66Rrk) | Lista duplamente encadeada |
| [Aula 22 — Listas Circulares](https://www.youtube.com/watch?v=p8OxiV4FYK4) | Lista circular |

Playlists: [Lista Sequencial Estática](https://www.youtube.com/playlist?list=PL8iN9FQ7_jt42Gd1GKeIVKL9NIvsH3_kE), [Lista Dinâmica Encadeada](https://www.youtube.com/playlist?list=PL8iN9FQ7_jt5L1c-bXpix5v0ValjahZw5) e [Alocação Dinâmica](https://www.youtube.com/playlist?list=PL8iN9FQ7_jt4d-7uQNQeh3JSkAieMQR5a)

**Complemento — CS50 em português** (canal oficial do CS50, curso de Introdução à Ciência da Computação de Harvard). Aula longa, ótima para ver o assunto com outra abordagem.

| Vídeo | O que ajuda a entender |
|---|---|
| [Aula 5 — Estruturas de Dados](https://www.youtube.com/watch?v=pttqNxchp9k) | Listas encadeadas desenhadas nó por nó |

> [!note] Diferença em relação à lista
> O código dos vídeos pode usar nomes de campos e uma organização diferentes dos da lista (por exemplo, a estrutura separada em arquivos `.h` e `.c`). Foque na ideia e nas operações, que são as mesmas do guia.

---

## Ver também

- [[nivel-7-pilhas]] e [[nivel-8-filas]] — as outras estruturas da mesma aula
- [[nivel-6-structs]] — `struct`, ponteiros e passagem por referência
- [[nivel-5-vetores-matrizes]] — base das implementações com arranjo
- [[nivel-4-funcoes]] — funções e parâmetros por ponteiro
- [[referencia-sintaxe-c]] — consulta rápida da linguagem C
