---
titulo: Nível 7 — Pilhas
categoria: conceito
tags: [pilha, lifo, estruturas-de-dados]
fontes: [aula2_pilha_fila_lista.pdf, lista7_pilha.pdf]
atualizado: 2026-12-19
---

# Nível 7 — Pilhas

Este material organiza o conteúdo de pilhas de `aula2_pilha_fila_lista.pdf` e `lista7_pilha.pdf` e corresponde à Lista 7. A aula também trata de filas e listas, explicadas em [[nivel-8-filas|Nível 8 — Filas]] e [[nivel-9-listas|Nível 9 — Listas]]. A ideia central é simples: **a estrutura escolhida determina quais operações serão fáceis, rápidas ou restritas**.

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

## 2. Pilha


### 2.1 Conceito

#### Explicação simples

Em uma pilha, só se trabalha diretamente com o **topo**.

```text
            topo
              |
              v
          +-------+
          |   C   |  <- último que entrou; primeiro que sai
          +-------+
          |   B   |
          +-------+
          |   A   |
          +-------+
             fundo
```

Se `A`, `B` e `C` forem empilhados nessa ordem, eles serão removidos como `C`, `B`, `A`.

#### Explicação técnica

As operações básicas são:

- **inicializar/criar:** deixa a pilha vazia;
- **empilhar (*push*):** insere no topo;
- **desempilhar (*pop*):** remove e devolve o topo;
- **consultar o topo (*peek*):** devolve o topo sem removê-lo;
- **tamanho:** informa quantos elementos existem;
- **esvaziar/destruir:** remove os elementos ou libera a estrutura.

Com um vetor, o campo `topo` pode representar a **próxima posição livre**. Essa será a convenção usada aqui:

```text
dados: [ 3 ][ 7 ][ 1 ][   ][   ]
índice:   0    1    2    3    4
                         ^
                         topo = 3
```

Assim:

- pilha vazia: `topo == 0`;
- pilha cheia: `topo == CAPACIDADE`;
- elemento do topo: `dados[topo - 1]`.

Todas as operações básicas têm custo **O(1)**.

### 2.2 Nível fácil — operações básicas

O exemplo usa retorno `bool` para informar se a operação deu certo. Isso evita encerrar o programa dentro da estrutura e evita usar um número especial que talvez também seja um dado válido.

```c
#include <stdbool.h>
#include <stdio.h>

#define CAPACIDADE 10

typedef struct {
    int dados[CAPACIDADE];
    int topo; /* quantidade de elementos e próxima posição livre */
} Pilha;

void pilha_inicializar(Pilha *p) {
    p->topo = 0;
}

bool pilha_vazia(const Pilha *p) {
    return p->topo == 0;
}

bool pilha_cheia(const Pilha *p) {
    return p->topo == CAPACIDADE;
}

int pilha_tamanho(const Pilha *p) {
    return p->topo;
}

bool empilhar(Pilha *p, int valor) {
    if (pilha_cheia(p)) {
        return false;
    }

    p->dados[p->topo] = valor;
    p->topo++;
    return true;
}

bool desempilhar(Pilha *p, int *valor) {
    if (pilha_vazia(p)) {
        return false;
    }

    p->topo--;
    *valor = p->dados[p->topo];
    return true;
}

bool consultar_topo(const Pilha *p, int *valor) {
    if (pilha_vazia(p)) {
        return false;
    }

    *valor = p->dados[p->topo - 1];
    return true;
}

int main(void) {
    Pilha p;
    int valor;

    pilha_inicializar(&p);
    empilhar(&p, 3);
    empilhar(&p, 7);
    empilhar(&p, 1);
    empilhar(&p, 9);

    consultar_topo(&p, &valor);
    printf("Topo: %d\n", valor);
    printf("Tamanho: %d\n", pilha_tamanho(&p));

    while (desempilhar(&p, &valor)) {
        printf("Saiu: %d\n", valor);
    }

    return 0;
}
```

Saída:

```text
Topo: 9
Tamanho: 4
Saiu: 9
Saiu: 1
Saiu: 7
Saiu: 3
```

Observe a ordem inversa: `9` foi o último valor empilhado e o primeiro desempilhado.

### 2.3 Nível intermediário — parênteses balanceados

Uma expressão está balanceada quando cada símbolo de abertura é fechado pelo símbolo correto e na ordem correta.

```text
( a + [ b * c ] )
^     ^       ^ ^
|     +-------+ |
+---------------+
```

A pilha guarda os símbolos de abertura. Ao encontrar um fechamento, o algoritmo verifica o topo:

1. `(`, `[` ou `{` → empilha;
2. `)`, `]` ou `}` → desempilha e compara;
3. se faltar abertura ou o tipo for diferente → expressão inválida;
4. no final, a pilha precisa estar vazia.

```c
#include <stdbool.h>
#include <stdio.h>

#define MAX_SIMBOLOS 100

typedef struct {
    char dados[MAX_SIMBOLOS];
    int topo;
} PilhaChar;

bool abertura(char c) {
    return c == '(' || c == '[' || c == '{';
}

bool fechamento(char c) {
    return c == ')' || c == ']' || c == '}';
}

bool forma_par(char abre, char fecha) {
    return (abre == '(' && fecha == ')') ||
           (abre == '[' && fecha == ']') ||
           (abre == '{' && fecha == '}');
}

bool balanceada(const char *texto) {
    PilhaChar p = {.topo = 0};

    for (int i = 0; texto[i] != '\0'; i++) {
        char atual = texto[i];

        if (abertura(atual)) {
            if (p.topo == MAX_SIMBOLOS) {
                return false; /* expressão excedeu a capacidade */
            }
            p.dados[p.topo++] = atual;
        } else if (fechamento(atual)) {
            if (p.topo == 0) {
                return false; /* fechamento sem abertura */
            }

            char abre = p.dados[--p.topo];
            if (!forma_par(abre, atual)) {
                return false;
            }
        }
    }

    return p.topo == 0;
}

int main(void) {
    const char *a = "(a+[b*c])";
    const char *b = "(a+[b)]";
    const char *c = ")(";

    printf("%s -> %s\n", a, balanceada(a) ? "válida" : "inválida");
    printf("%s -> %s\n", b, balanceada(b) ? "válida" : "inválida");
    printf("%s -> %s\n", c, balanceada(c) ? "válida" : "inválida");

    return 0;
}
```

Saída:

```text
(a+[b*c]) -> válida
(a+[b)] -> inválida
)( -> inválida
```

Complexidade: **O(n)** no tempo e **O(n)** de memória no pior caso.

### 2.4 Nível difícil — avaliar expressão pós-fixada

Na notação pós-fixada, o operador aparece depois dos operandos:

```text
Infixa:     3 + 4
Pós-fixada: 3 4 +
```

Para cada operador, o programa desempilha primeiro o operando da direita e depois o da esquerda:

```text
Pilha antes de '-': [ 8 ][ 3 ] <- topo

direita  = 3
esquerda = 8
resultado = 8 - 3 = 5
```

```c
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_VALORES 100

typedef struct {
    int dados[MAX_VALORES];
    int topo;
} Pilha;

bool empilhar(Pilha *p, int valor) {
    if (p->topo == MAX_VALORES) return false;
    p->dados[p->topo++] = valor;
    return true;
}

bool desempilhar(Pilha *p, int *valor) {
    if (p->topo == 0) return false;
    *valor = p->dados[--p->topo];
    return true;
}

bool avaliar_posfixa(const char *expressao, int *resposta) {
    Pilha p = {.topo = 0};
    const char *cursor = expressao;

    while (*cursor != '\0') {
        if (*cursor == ' ') {
            cursor++;
            continue;
        }

        if ((*cursor >= '0' && *cursor <= '9') ||
            (*cursor == '-' && cursor[1] >= '0' && cursor[1] <= '9')) {
            char *fim;
            long numero = strtol(cursor, &fim, 10);

            if (!empilhar(&p, (int)numero)) return false;
            cursor = fim;
            continue;
        }

        if (*cursor == '+' || *cursor == '-' ||
            *cursor == '*' || *cursor == '/') {
            int esquerda, direita, resultado;

            if (!desempilhar(&p, &direita) ||
                !desempilhar(&p, &esquerda)) {
                return false;
            }

            switch (*cursor) {
                case '+': resultado = esquerda + direita; break;
                case '-': resultado = esquerda - direita; break;
                case '*': resultado = esquerda * direita; break;
                case '/':
                    if (direita == 0) return false;
                    resultado = esquerda / direita;
                    break;
                default: return false;
            }

            if (!empilhar(&p, resultado)) return false;
            cursor++;
            continue;
        }

        return false; /* caractere desconhecido */
    }

    if (p.topo != 1) return false;
    return desempilhar(&p, resposta);
}

int main(void) {
    const char *expressao = "5 1 2 + 4 * + 3 -";
    int resultado;

    if (avaliar_posfixa(expressao, &resultado)) {
        printf("%s = %d\n", expressao, resultado);
    } else {
        printf("Expressão inválida.\n");
    }

    return 0;
}
```

Saída:

```text
5 1 2 + 4 * + 3 - = 14
```

Complexidade: **O(n)**, pois cada item é processado uma vez.

### 2.5 Aplicações de pilha citadas nos PDFs

- histórico de desfazer/refazer;
- chamadas de funções e variáveis locais da recursão;
- inversão de strings;
- conversão de decimal para binário;
- verificação de palíndromos;
- expressões balanceadas;
- conversão infixa → pós-fixada;
- avaliação de expressão pós-fixada;
- pilha de mínimos.

---

## 3. Comparação de complexidade

### Operações típicas

| Estrutura/implementação | Consultar extremidade | Inserir na extremidade usada | Remover na extremidade usada | Buscar valor |
|---|---:|---:|---:|---:|
| Pilha com vetor | O(1) | O(1) | O(1) | O(n) |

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

- desempilhar uma pilha vazia;
- empilhar em uma pilha cheia;
- consultar o topo vazio;
- confundir “índice do último elemento” com “próxima posição livre”.

---

## 5. Observações e correções dos slides

Os conceitos apresentados nos PDFs estão corretos, mas alguns trechos de código têm pequenos erros de digitação ou dependem de uma convenção que precisa ficar explícita:

1. Se `topo` indica a próxima posição livre, a pilha fica cheia quando `topo == MAX_ELEMENTOS`, e não quando `topo == MAX_ELEMENTOS - 1`. Testar `MAX_ELEMENTOS - 1` desperdiça a última posição.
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

- parênteses, palíndromo, conversão de base e pós-fixa.

### Etapa 4 — desafios de implementação

- pilha de mínimos;
- pilha com nós;
- conversão infixa → pós-fixada.

---

## 8. Checklist antes de considerar um exercício pronto

- [ ] A regra LIFO foi respeitada?
- [ ] A pilha vazia foi testada?
- [ ] A capacidade máxima foi testada, quando existe?
- [ ] A função altera somente o que promete alterar?
- [ ] Uma impressão, cópia ou comparação deixa a pilha original intacta?
- [ ] `topo` e `tamanho` continuam coerentes?
- [ ] Os casos com zero, um e vários elementos funcionam?
- [ ] A complexidade está de acordo com a estrutura escolhida?

---

## Resumo final

```text
PILHA: uma ponta; último entra, primeiro sai; LIFO.

VETOR: índice rápido, capacidade limitada, deslocamentos no meio.
ENCADEADA: tamanho flexível, ponteiros, acesso sequencial.
```

O aprendizado mais importante não é decorar o código. É entender e manter os **invariantes**: na pilha, `topo` precisa representar corretamente a quantidade/próxima posição.

## Vídeos recomendados

> [!tip] Como usar
> Leia primeiro a seção do guia e depois assista ao vídeo correspondente. Se ficar alguma dúvida, volte ao guia. Todos os links foram conferidos em 19/12/2026.

**Em português — canal Programação Descomplicada** (Prof. André Backes, UFU). Aulas curtas, uma ideia por vídeo, com código em C.

| Vídeo | O que ajuda a entender |
|---|---|
| [Pilha Estática (animação)](https://www.youtube.com/watch?v=VteYpKjIW6w) | Animação: pilha com vetor funcionando passo a passo |
| [Pilha Dinâmica (animação)](https://www.youtube.com/watch?v=KFdNU1faErM) | Animação: pilha com nós encadeados |
| [Aula 01 — TAD (Tipo Abstrato de Dado)](https://www.youtube.com/watch?v=bryesHll0vY) | TAD: por que usar só as funções da estrutura |
| [Aula 38 — Pilha: Definição](https://www.youtube.com/watch?v=2RCrd7gOUMM) | Conceito de pilha e LIFO |
| [Aula 39 — Criando e Destruindo uma Pilha Estática](https://www.youtube.com/watch?v=OIQJL-K2SUI) | Criar e destruir pilha com vetor |
| [Aula 40 — Informações da Pilha Estática](https://www.youtube.com/watch?v=X_-paXn4At8) | Tamanho, cheia e vazia |
| [Aula 41 — Inserção e Remoção na Pilha Estática](https://www.youtube.com/watch?v=n7fKiYoCvUo) | Empilhar e desempilhar com vetor |
| [Aula 42 — Criando e Destruindo uma Pilha Dinâmica](https://www.youtube.com/watch?v=9GGJH2sjOac) | Pilha com nós (alocação dinâmica) |
| [Aula 44 — Inserção e Remoção na Pilha Dinâmica](https://www.youtube.com/watch?v=06sqFaB3gU0) | Empilhar e desempilhar com nós |

Playlists: [Estrutura de Dados em C — Curso Completo](https://www.youtube.com/playlist?list=PL8iN9FQ7_jt6H5m4Gm0H89sybzR9yaaka) (pilha nas aulas 38 a 44) e [Animações](https://www.youtube.com/playlist?list=PL8iN9FQ7_jt5ODMi3uD36ZgDf3DPtqXeM)

**Complemento — CS50 em português** (canal oficial do CS50, curso de Introdução à Ciência da Computação de Harvard). Aula longa, ótima para ver o assunto com outra abordagem.

| Vídeo | O que ajuda a entender |
|---|---|
| [Aula 5 — Estruturas de Dados](https://www.youtube.com/watch?v=pttqNxchp9k) | Pilhas, filas e listas encadeadas com exemplos visuais |

> [!note] Diferença em relação à lista
> O código dos vídeos pode usar nomes de campos e uma organização diferentes dos da lista (por exemplo, a estrutura separada em arquivos `.h` e `.c`). Foque na ideia e nas operações, que são as mesmas do guia.

---

## Ver também

- [[nivel-8-filas]] e [[nivel-9-listas]] — as outras estruturas da mesma aula
- [[nivel-6-structs]] — `struct`, ponteiros e passagem por referência
- [[nivel-5-vetores-matrizes]] — base das implementações com arranjo
- [[nivel-4-funcoes]] — funções e parâmetros por ponteiro
- [[referencia-sintaxe-c]] — consulta rápida da linguagem C
