---
titulo: Nível 8 — Filas
categoria: conceito
tags: [fila, fifo, fila-circular, encadeamento, ponteiros, estruturas-de-dados]
fontes: [aula2_pilha_fila_lista.pdf, lista8_fila.pdf]
atualizado: 2026-12-19
---

# Nível 8 — Filas

Este material organiza o conteúdo de filas de `aula2_pilha_fila_lista.pdf` e `lista8_fila.pdf` e corresponde à Lista 8. A aula também trata de pilhas e listas, explicadas em [[nivel-7-pilhas|Nível 7 — Pilhas]] e [[nivel-9-listas|Nível 9 — Listas]]. A ideia central é simples: **a estrutura escolhida determina quais operações serão fáceis, rápidas ou restritas**.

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

## 2. Fila


### 2.1 Conceito

#### Explicação simples

Na fila, elementos novos entram no fim e elementos antigos saem pelo início.

```text
desenfileira                                  enfileira
     <- [ A ][ B ][ C ] <-
          ^           ^
       primeiro     último elemento
```

Se `A`, `B` e `C` entrarem nessa ordem, sairão como `A`, `B`, `C`.

#### Explicação técnica

As operações básicas são:

- **inicializar/criar**;
- **enfileirar (*enqueue*):** inserir no fim;
- **desenfileirar (*dequeue*):** remover do início;
- **consultar a frente:** obter o primeiro sem remover;
- **tamanho**;
- **esvaziar/destruir**.

Todas podem custar **O(1)** quando a estrutura mantém corretamente o início, o fim e a quantidade.

### 2.2 Por que a fila precisa ser circular?

Em uma fila simples de vetor, as remoções fazem o índice inicial avançar. Mesmo que existam posições livres no começo, o índice final pode chegar ao limite do vetor.

```text
Após algumas remoções:

[ livre ][ livre ][ 30 ][ 40 ][ 50 ]
                    ^             ^
                  início         fim
```

Não é necessário deslocar os elementos. Basta tratar o vetor como um círculo:

```text
posição seguinte = (posição atual + 1) % CAPACIDADE

0 <- 1 <- 2 <- 3 <- 4
^                   |
+-------------------+
```

Quando o índice passa da última posição, volta para zero.

Para distinguir fila cheia de fila vazia, há duas estratégias comuns:

1. sacrificar uma posição do vetor;
2. guardar um contador de elementos.

Os exemplos usam um contador, pois assim todas as posições do vetor podem ser utilizadas.

### 2.3 Nível fácil — fila circular

Aqui, `fim` indica a próxima posição onde um elemento será inserido.

```c
#include <stdbool.h>
#include <stdio.h>

#define CAPACIDADE 10

typedef struct {
    int dados[CAPACIDADE];
    int inicio;
    int fim;
    int quantidade;
} Fila;

void fila_inicializar(Fila *f) {
    f->inicio = 0;
    f->fim = 0;
    f->quantidade = 0;
}

bool fila_vazia(const Fila *f) {
    return f->quantidade == 0;
}

bool fila_cheia(const Fila *f) {
    return f->quantidade == CAPACIDADE;
}

int fila_tamanho(const Fila *f) {
    return f->quantidade;
}

bool enfileirar(Fila *f, int valor) {
    if (fila_cheia(f)) {
        return false;
    }

    f->dados[f->fim] = valor;
    f->fim = (f->fim + 1) % CAPACIDADE;
    f->quantidade++;
    return true;
}

bool desenfileirar(Fila *f, int *valor) {
    if (fila_vazia(f)) {
        return false;
    }

    *valor = f->dados[f->inicio];
    f->inicio = (f->inicio + 1) % CAPACIDADE;
    f->quantidade--;
    return true;
}

bool consultar_frente(const Fila *f, int *valor) {
    if (fila_vazia(f)) {
        return false;
    }

    *valor = f->dados[f->inicio];
    return true;
}

int main(void) {
    Fila f;
    int valor;

    fila_inicializar(&f);
    enfileirar(&f, 3);
    enfileirar(&f, 7);
    enfileirar(&f, 1);
    enfileirar(&f, 9);

    consultar_frente(&f, &valor);
    printf("Frente: %d\n", valor);
    printf("Tamanho: %d\n", fila_tamanho(&f));

    while (desenfileirar(&f, &valor)) {
        printf("Saiu: %d\n", valor);
    }

    return 0;
}
```

Saída:

```text
Frente: 3
Tamanho: 4
Saiu: 3
Saiu: 7
Saiu: 1
Saiu: 9
```

### 2.4 Nível intermediário — remover todas as ocorrências

A função abaixo usa somente a interface da fila. Ela guarda o tamanho inicial porque os elementos mantidos voltam para o fim.

```c
void remover_valor(Fila *f, int procurado) {
    int quantidade_inicial = fila_tamanho(f);

    for (int i = 0; i < quantidade_inicial; i++) {
        int atual;
        desenfileirar(f, &atual);

        if (atual != procurado) {
            enfileirar(f, atual);
        }
    }
}

void imprimir_fila(Fila *f) {
    int quantidade_inicial = fila_tamanho(f);

    for (int i = 0; i < quantidade_inicial; i++) {
        int atual;
        desenfileirar(f, &atual);
        printf("%d ", atual);
        enfileirar(f, atual);
    }
    printf("\n");
}
```

Uso, acrescentado ao exemplo anterior:

```c
enfileirar(&f, 4);
enfileirar(&f, 2);
enfileirar(&f, 4);
enfileirar(&f, 8);
enfileirar(&f, 4);

printf("Antes:  ");
imprimir_fila(&f);

remover_valor(&f, 4);

printf("Depois: ");
imprimir_fila(&f);
```

Saída:

```text
Antes:  4 2 4 8 4
Depois: 2 8
```

Complexidade: **O(n)**. A ordem relativa dos valores mantidos não muda.

### 2.5 Nível difícil — escalonamento round-robin

No round-robin, cada processo recebe no máximo um intervalo chamado **quantum**. Se não terminar, volta para o fim da fila.

```text
Fila inicial: P1(5) -> P2(3) -> P3(7)
Quantum: 2

P1 usa 2 e volta com 3 restantes
P2 usa 2 e volta com 1 restante
P3 usa 2 e volta com 5 restantes
...
```

```c
#include <stdbool.h>
#include <stdio.h>

#define MAX_PROCESSOS 20

typedef struct {
    int id;
    int restante;
} Processo;

typedef struct {
    Processo dados[MAX_PROCESSOS];
    int inicio;
    int fim;
    int quantidade;
} FilaProcessos;

void inicializar(FilaProcessos *f) {
    f->inicio = 0;
    f->fim = 0;
    f->quantidade = 0;
}

bool enfileirar(FilaProcessos *f, Processo p) {
    if (f->quantidade == MAX_PROCESSOS) return false;
    f->dados[f->fim] = p;
    f->fim = (f->fim + 1) % MAX_PROCESSOS;
    f->quantidade++;
    return true;
}

bool desenfileirar(FilaProcessos *f, Processo *p) {
    if (f->quantidade == 0) return false;
    *p = f->dados[f->inicio];
    f->inicio = (f->inicio + 1) % MAX_PROCESSOS;
    f->quantidade--;
    return true;
}

void executar_round_robin(FilaProcessos *f, int quantum) {
    int tempo = 0;
    Processo atual;

    while (desenfileirar(f, &atual)) {
        int executado = atual.restante < quantum
                      ? atual.restante
                      : quantum;

        printf("t=%d: P%d executa %d", tempo, atual.id, executado);
        tempo += executado;
        atual.restante -= executado;

        if (atual.restante > 0) {
            printf("; faltam %d\n", atual.restante);
            enfileirar(f, atual);
        } else {
            printf("; termina em t=%d\n", tempo);
        }
    }
}

int main(void) {
    FilaProcessos fila;

    inicializar(&fila);
    enfileirar(&fila, (Processo){.id = 1, .restante = 5});
    enfileirar(&fila, (Processo){.id = 2, .restante = 3});
    enfileirar(&fila, (Processo){.id = 3, .restante = 7});

    executar_round_robin(&fila, 2);
    return 0;
}
```

Saída:

```text
t=0: P1 executa 2; faltam 3
t=2: P2 executa 2; faltam 1
t=4: P3 executa 2; faltam 5
t=6: P1 executa 2; faltam 1
t=8: P2 executa 1; termina em t=9
t=9: P3 executa 2; faltam 3
t=11: P1 executa 1; termina em t=12
t=12: P3 executa 2; faltam 1
t=14: P3 executa 1; termina em t=15
```

Se a capacidade da fila for suficiente, cada retirada e reinserção custa **O(1)**. O tempo total depende da quantidade de fatias de CPU executadas.

### 2.6 Fila encadeada

Uma fila também pode usar nós:

```text
primeiro                                  último
   |                                         |
   v                                         v
+----+------+    +----+------+    +----+------+
| 10 |   o------>| 20 |   o------>| 30 | NULL |
+----+------+    +----+------+    +----+------+
```

- remover o primeiro nó: **O(1)**;
- inserir depois do último nó: **O(1)**;
- guardar `ultimo` é essencial; sem ele, seria necessário percorrer toda a fila para inserir, custando **O(n)**;
- não existe uma capacidade fixa, mas `malloc` ainda pode falhar quando não houver memória.

### 2.7 Aplicações de fila citadas nos PDFs

- fila de banco;
- geração de números binários;
- problema de Josephus/batata quente;
- escalonamento round-robin;
- fila feita com duas pilhas;
- deque, com inserção e remoção nas duas pontas;
- fila genérica com `void *`;
- fila de prioridade.

---

## 3. Comparação de complexidade

### Operações típicas

| Estrutura/implementação | Consultar extremidade | Inserir na extremidade usada | Remover na extremidade usada | Buscar valor |
|---|---:|---:|---:|---:|
| Fila circular com vetor | O(1) | O(1) | O(1) | O(n) |
| Fila encadeada com início e fim | O(1) | O(1) | O(1) | O(n) |

### Vetor versus encadeamento

| Critério | Vetor | Nós encadeados |
|---|---|---|
| Memória | Contígua | Nós podem ficar separados |
| Capacidade | Normalmente fixa | Cresce enquanto houver memória |
| Acesso por índice | O(1) | O(n) |
| Inserção/remoção no meio | Desloca elementos, O(n) | O(1) se a posição/nó adequado já for conhecido |
| Memória extra | Pouca | Ponteiro(s) em cada nó |
| Falha típica | Índice fora do limite | Ponteiro inválido ou vazamento |

---

## 4. Erros e casos-limite que sempre devem ser testados

- desenfileirar uma fila vazia;
- enfileirar em uma fila cheia;
- esquecer a volta circular do índice;
- confundir fila cheia com vazia quando `inicio == fim`;
- alterar a ordem ao imprimir ou copiar.

---

## 5. Observações e correções dos slides

Os conceitos apresentados nos PDFs estão corretos, mas alguns trechos de código têm pequenos erros de digitação ou dependem de uma convenção que precisa ficar explícita:

1. Na fila circular, a expressão `ultimo + 1 == primeiro` não basta quando `ultimo` está na última posição. É preciso aplicar o módulo, sacrificar uma posição ou guardar a quantidade. Nesta nota foi usada a quantidade.
2. Funções que devolvem um valor devem ser declaradas com o tipo correto. Por exemplo, uma função que retorna um elemento não pode ser `void`.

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

- banco, binários, Josephus e round-robin.

### Etapa 4 — desafios de implementação

- fila feita com duas pilhas;
- fila com nós;
- deque;
- fila de prioridade.

---

## 8. Checklist antes de considerar um exercício pronto

- [ ] A regra FIFO foi respeitada?
- [ ] A fila vazia foi testada?
- [ ] A capacidade máxima foi testada, quando existe?
- [ ] Os índices circulares voltam corretamente para zero?
- [ ] A função altera somente o que promete alterar?
- [ ] Uma impressão, cópia ou comparação deixa a fila original intacta?
- [ ] Todo `malloc` correspondente é liberado com `free`?
- [ ] `inicio`, `fim` e `tamanho` continuam coerentes?
- [ ] Os casos com zero, um e vários elementos funcionam?
- [ ] A complexidade está de acordo com a estrutura escolhida?

---

## Resumo final

```text
FILA: duas pontas; primeiro entra, primeiro sai; FIFO.

VETOR: índice rápido, capacidade limitada, deslocamentos no meio.
ENCADEADA: tamanho flexível, ponteiros, acesso sequencial.
```

O aprendizado mais importante não é decorar o código. É entender e manter os **invariantes**: na fila, início, fim e quantidade precisam descrever o mesmo estado.

## Vídeos recomendados

> [!tip] Como usar
> Leia primeiro a seção do guia e depois assista ao vídeo correspondente. Se ficar alguma dúvida, volte ao guia. Todos os links foram conferidos em 19/12/2026.

**Em português — canal Programação Descomplicada** (Prof. André Backes, UFU). Aulas curtas, uma ideia por vídeo, com código em C.

| Vídeo | O que ajuda a entender |
|---|---|
| [Fila Estática (animação)](https://www.youtube.com/watch?v=jquOnHHS8-A) | Animação: fila com vetor (circular) passo a passo |
| [Fila Dinâmica (animação)](https://www.youtube.com/watch?v=uc5NreZFDmU) | Animação: fila com nós encadeados |
| [Aula 01 — TAD (Tipo Abstrato de Dado)](https://www.youtube.com/watch?v=bryesHll0vY) | TAD: por que usar só as funções da estrutura |
| [Aula 31 — Fila: Definição](https://www.youtube.com/watch?v=aEfOzz_KXl8) | Conceito de fila e FIFO |
| [Aula 32 — Criando e Destruindo uma Fila Estática](https://www.youtube.com/watch?v=y93DzmBskGQ) | Criar e destruir fila com vetor |
| [Aula 33 — Informações da Fila Estática](https://www.youtube.com/watch?v=RLu9QLd_xpY) | Tamanho, cheia e vazia |
| [Aula 34 — Inserção e Remoção na Fila Estática](https://www.youtube.com/watch?v=0KXFoxSCEJE) | Enfileirar e desenfileirar com vetor circular |
| [Aula 35 — Criando e Destruindo uma Fila Dinâmica](https://www.youtube.com/watch?v=4YXnrKJCWrE) | Fila com nós (alocação dinâmica) |
| [Aula 37 — Inserção e Remoção na Fila Dinâmica](https://www.youtube.com/watch?v=yOjgEXbKtME) | Enfileirar e desenfileirar com nós |
| [Aula 115 — Deque: Definição](https://www.youtube.com/watch?v=0MxItm1z5xU) | Deque (exercício 4.3 da lista) |
| [Aula 85 — Fila de Prioridades: Definição](https://www.youtube.com/watch?v=cwi5U5jaBeI) | Fila de prioridade (exercício 4.5 da lista) |

Playlists: [Estrutura de Dados em C — Curso Completo](https://www.youtube.com/playlist?list=PL8iN9FQ7_jt6H5m4Gm0H89sybzR9yaaka) (fila nas aulas 31 a 37) e [Animações](https://www.youtube.com/playlist?list=PL8iN9FQ7_jt5ODMi3uD36ZgDf3DPtqXeM)

**Complemento — CS50 em português** (canal oficial do CS50, curso de Introdução à Ciência da Computação de Harvard). Aula longa, ótima para ver o assunto com outra abordagem.

| Vídeo | O que ajuda a entender |
|---|---|
| [Aula 5 — Estruturas de Dados](https://www.youtube.com/watch?v=pttqNxchp9k) | Pilhas, filas e listas encadeadas com exemplos visuais |

> [!note] Diferença em relação à lista
> O código dos vídeos pode usar nomes de campos e uma organização diferentes dos da lista (por exemplo, a estrutura separada em arquivos `.h` e `.c`). Foque na ideia e nas operações, que são as mesmas do guia.

---

## Ver também

- [[nivel-7-pilhas]] e [[nivel-9-listas]] — as outras estruturas da mesma aula
- [[nivel-6-structs]] — `struct`, ponteiros e passagem por referência
- [[nivel-5-vetores-matrizes]] — base das implementações com arranjo
- [[nivel-4-funcoes]] — funções e parâmetros por ponteiro
- [[referencia-sintaxe-c]] — consulta rápida da linguagem C
