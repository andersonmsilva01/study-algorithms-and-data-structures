---
titulo: Nível 10 — Arquivos em C
categoria: conceito
tags: [arquivos, file, fopen, fclose, fputc, putc, fgetc, fprintf, fscanf, feof, eof, prova]
fontes: [aula3_arquivos.pdf, lista10_arquivos.pdf]
atualizado: 2026-12-15
---

# Nível 10 — Arquivos em C

Este material junta tudo o que está em `aula3_arquivos.pdf` (slides) e em `lista10_arquivos.pdf` (lista de 20 exercícios). O objetivo dele é um só: **você conseguir escrever, à mão e sem consulta, qualquer programa da lista de arquivos**.

A boa notícia: arquivos em C parecem muita coisa, mas quase todo exercício é **o mesmo molde** com um pedaço diferente no meio. Se você decorar o molde e os 3 jeitos de ler um arquivo, você resolve a lista inteira.

> [!tip] Como estudar este material
> 1. Leia as seções 1 a 8 com calma (é a teoria — curta).
> 2. Decore o **molde** da seção 2 e os **3 laços de leitura** da seção 8. Escreva cada um 5 vezes no papel.
> 3. Leia as **receitas** da seção 10 e o **método** da seção 11.
> 4. Vá para a seção 14 e faça os exercícios **no papel, sem olhar**. Só depois abra o gabarito (seção 15).
> 5. Na véspera, revise só a seção 12 (armadilhas) e o resumo final (seção 16).

---

## 1. O que é um arquivo

### Explicação simples

Até agora, tudo o que seu programa guardava ficava em variáveis. Quando o programa termina, as variáveis **somem**.

Um **arquivo** é um lugar no disco onde o programa pode **guardar dados que continuam lá depois que ele termina**. É como a diferença entre:

- anotar algo num **quadro branco** (variável — apagou quando a aula acabou);
- anotar num **caderno** (arquivo — continua lá amanhã).

Os arquivos da lista são **arquivos texto** (`.txt`): os mesmos que você abre no Bloco de Notas ou no VS Code.

### Explicação técnica

- Em C, um arquivo é tratado como um **fluxo de bytes** (*stream*). Teclado, tela, impressora e arquivos em disco são todos "arquivos" para o C.
- Para usar um arquivo, você usa o tipo **`FILE`**, que está definido em **`stdio.h`**.
- Você nunca mexe no `FILE` diretamente: você guarda um **ponteiro** para ele (`FILE *arq;`) e entrega esse ponteiro para as funções (`fprintf`, `fgetc`, ...).

O ponteiro `arq` é chamado no slide de **nome lógico** do arquivo. O texto `"dados.txt"` é o **nome físico** (o nome de verdade no disco).

```text
  Seu programa                     Disco
 ┌────────────┐   fopen()   ┌──────────────┐
 │ FILE *arq ─┼────────────►│  dados.txt   │
 └────────────┘             └──────────────┘
   nome lógico               nome físico
```

### Arquivo texto × arquivo binário (pode cair como teoria)

| | Arquivo texto | Arquivo binário |
|---|---|---|
| O que guarda | Caracteres organizados em linhas (separadas por `'\n'`) | Bytes que seguem um tipo de dado (`int`, `float`, `struct`...) |
| Número `25` fica como | Os caracteres `'2'` e `'5'` | Os bytes de um `int` |
| Dá para abrir no Bloco de Notas? | Sim | Não (vira "lixo") |
| Acesso | Sequencial (do início ao fim) | Permite acesso aleatório (ir direto à posição N) |
| Na nossa lista | **Todos os exercícios** | Não usado |

### O que `fopen` faz por dentro (pode cair como teoria)

Segundo o slide, `fopen()` faz duas tarefas:

1. **cria e preenche uma estrutura `FILE`** com as informações de que o programa e o sistema operacional precisam para se comunicar;
2. **retorna um ponteiro `FILE *`** que aponta para essa estrutura (ou `NULL`, se não conseguiu abrir).

---

## 2. O MOLDE — todo programa com arquivo tem esta cara

**Esta é a parte mais importante do material. Decore.**

```c
#include <stdio.h>

int main() {
    FILE *arq;                              /* 1. DECLARAR o ponteiro      */

    arq = fopen("nome.txt", "MODO");        /* 2. ABRIR o arquivo          */
    if (arq == NULL) {                      /* 3. VERIFICAR se abriu       */
        printf("Erro ao abrir o arquivo.\n");
        return 1;
    }

    /* 4. USAR: escrever ou ler (é aqui que cada exercício muda) */

    fclose(arq);                            /* 5. FECHAR o arquivo         */
    return 0;
}
```

Os 5 passos, para lembrar na prova: **Declara → Abre → Verifica → Usa → Fecha.**

> [!important] Frase para decorar
> "**Declaro** o `FILE *`, **abro** com `fopen`, **testo** se é `NULL`, **uso**, e **fecho** com `fclose`."

O que muda de um exercício para outro:

1. o **nome** do arquivo;
2. o **modo** (`"r"`, `"w"` ou `"a"`);
3. o **miolo** (passo 4).

---

## 3. `fopen` e os modos de abertura

### Assinatura

```c
FILE *fopen(const char *nome_do_arquivo, const char *modo);
```

```c
arq = fopen("dados.txt", "r");
/*    ▲        ▲          ▲
      │        │          └── modo de abertura (sempre entre aspas duplas)
      │        └───────────── nome físico do arquivo (entre aspas duplas)
      └────────────────────── ponteiro que recebe o resultado     */
```

- **Retorno:** um ponteiro `FILE *` se deu certo; **`NULL`** se deu errado.
- O nome pode vir de uma variável `char nome[100]` (sem aspas): `fopen(nome, "r");` — isso é usado no exercício 8.

### Os modos

| Modo | Significa | Se o arquivo **não existe** | Se o arquivo **já existe** | Use quando o exercício diz... |
|---|---|---|---|---|
| `"r"` | **r**ead — ler | Retorna `NULL` (erro) | Abre e lê do início | "leia", "abra e mostre", "conte", "some" |
| `"w"` | **w**rite — escrever | **Cria** o arquivo | **APAGA tudo** e começa do zero | "crie", "grave", "gere um novo arquivo" |
| `"a"` | **a**ppend — acrescentar | **Cria** o arquivo | Mantém o conteúdo e escreve **no final** | "adicione ao final", "sem apagar os anteriores", "a cada execução" |
| `"r+"` | ler e escrever | `NULL` | Abre, sem apagar | (não aparece na lista) |
| `"w+"` | escrever e ler | Cria | Apaga tudo | (não aparece na lista) |
| `"a+"` | ler e acrescentar | Cria | Escreve no final | (não aparece na lista) |

> [!warning] Diferença entre o slide e o padrão C
> O slide 6 diz que o modo `"a"` retorna `NULL` se o arquivo não existir. **No C padrão isso não acontece:** `"a"` **cria** o arquivo se ele não existir (testei: o programa da agenda cria `agenda.txt` na primeira execução). Se cair essa pergunta de teoria, saiba que o slide diz uma coisa e o compilador faz outra — vale a pena perguntar ao professor qual resposta ele espera.

### Como escolher o modo (pergunte a si mesmo)

```text
Vou só LER o que já está no arquivo?           → "r"
Vou CRIAR / GRAVAR do zero (pode apagar)?       → "w"
Vou ACRESCENTAR sem apagar o que já existe?     → "a"
Vou gravar E DEPOIS ler o mesmo arquivo?        → abre com "w" (ou "a"), fecha,
                                                  abre de novo com "r", fecha
```

---

## 4. Verificar se o arquivo abriu (`NULL`)

Se `fopen` falhar (arquivo não existe no modo `"r"`, pasta sem permissão, etc.), ele devolve `NULL`. Usar um ponteiro `NULL` em `fprintf`/`fgetc` **derruba o programa**. Por isso, **sempre** teste logo depois de abrir.

As três formas abaixo fazem exatamente a mesma coisa (todas aparecem nos slides):

```c
/* Forma 1 — a mais clara (use esta) */
arq = fopen("dados.txt", "r");
if (arq == NULL) {
    printf("Erro ao abrir o arquivo.\n");
    return 1;
}

/* Forma 2 — "!arq" significa "arq é NULL" */
arq = fopen("dados.txt", "r");
if (!arq) {
    printf("Erro ao abrir o arquivo.\n");
    return 1;
}

/* Forma 3 — abre e testa na mesma linha (repare nos parênteses extras) */
if ((arq = fopen("dados.txt", "r")) == NULL) {
    printf("Erro ao abrir o arquivo.\n");
    return 1;
}
```

### `return 1;` ou `exit(1);`?

- Dentro do `main`, `return 1;` e `exit(1);` têm o mesmo efeito: encerram o programa avisando que houve erro.
- `exit(1);` precisa de **`#include <stdlib.h>`**. O slide 11 usa `exit` sem incluir `stdlib.h` — isso dá aviso/erro de compilação.
- Neste material uso `return 1;` porque não precisa de biblioteca extra. Se preferir seguir o slide, use `exit(1);` **e** inclua `stdlib.h`.

---

## 5. `fclose` — fechar o arquivo

```c
fclose(arq);
```

- Fecha o arquivo e **garante que tudo foi gravado no disco**.
- Se o programa terminar sem `fclose`, pode haver **perda de dados** ou arquivo corrompido (slide 8).
- Existe um limite de arquivos abertos ao mesmo tempo — por isso fecha-se um antes de abrir outro quando possível.
- **Regra prática:** para cada `fopen` que deu certo, um `fclose`.

> [!warning] Não feche um arquivo que não abriu
> Se `fopen` devolveu `NULL`, **não** chame `fclose(arq)`. É por isso que o `return 1;` fica dentro do `if`: o programa sai antes de chegar no `fclose`.

---

## 6. Escrever no arquivo

### 6.1 `fputc` / `putc` — grava **um caractere**

```c
fputc(caractere, arq);
putc(caractere, arq);     /* faz a mesma coisa */
```

- Ordem dos argumentos: **primeiro o caractere, depois o arquivo**.
- Retorna o caractere gravado, ou `EOF` se deu erro.

```c
fputc('A', arq);      /* grava a letra A                 */
fputc('\n', arq);     /* grava uma quebra de linha       */
```

Gravando uma string **caractere a caractere** (slide 11):

```c
char frase[100] = "Oi, tudo bem?";
int i;
for (i = 0; frase[i] != '\0'; i++) {
    fputc(frase[i], arq);
}
```

### 6.2 `fprintf` — grava **texto formatado** (o mais usado)

```c
fprintf(arq, "formato", variáveis);
```

**Truque:** `fprintf` é **igualzinho ao `printf`**, só que com `arq` na frente. Em vez de aparecer na tela, o texto vai para o arquivo.

```c
printf(      "Nome: %s Idade: %d\n", nome, idade);   /* vai para a TELA    */
fprintf(arq, "Nome: %s Idade: %d\n", nome, idade);   /* vai para o ARQUIVO */
```

- Retorna a quantidade de caracteres gravados (o slide fala em "bytes"). Se der erro, retorna um valor negativo (o slide diz 0).
- **Não esqueça o `\n`** se quiser um dado por linha.

Exemplo do slide 14 — números de 1 a 10, um por linha:

```c
for (i = 1; i <= 10; i++) {
    fprintf(arq, "%d\n", i);
}
```

---

## 7. Ler do arquivo

### 7.1 `fgetc` — lê **um caractere**

```c
int c;
c = fgetc(arq);
```

- Devolve o **próximo caractere** do arquivo.
- Quando o arquivo acaba, devolve **`EOF`** (*End Of File* = fim do arquivo).
- Cada chamada "anda" uma posição no arquivo, como um cursor.

> [!danger] A variável que recebe `fgetc` deve ser `int`, não `char`
> `EOF` é um valor especial (normalmente `-1`) que **não cabe** com segurança num `char`. Se você usar `char c`, o teste `c != EOF` pode nunca dar falso (laço infinito) ou parar antes da hora. O slide 17 usa `char ch` — funciona em alguns computadores por sorte. **Use sempre `int c;`**.

### 7.2 `fscanf` — lê **dados formatados**

```c
fscanf(arq, "formato", &variáveis);
```

**Truque:** `fscanf` é **igualzinho ao `scanf`**, só que com `arq` na frente.

```c
scanf(      "%d", &n);    /* lê do TECLADO  */
fscanf(arq, "%d", &n);    /* lê do ARQUIVO  */
```

- Mesmas regras do `scanf`: `&` em `int`/`float`/`char`; **sem `&`** em vetor de `char` (string).
- `%s` lê **uma palavra** (para no espaço ou na quebra de linha).
- **Retorno** (muito importante para o laço):
  - a **quantidade de variáveis que conseguiu ler**;
  - `EOF` se chegou ao fim do arquivo antes de ler qualquer coisa.

```text
fscanf(arq, "%s %f %f %f", nome, &n1, &n2, &n3)

linha "Ana 7 8 9"   →  retorna 4  (leu as 4 coisas)
fim do arquivo      →  retorna EOF
```

### 7.3 `EOF` e `feof`

- **`EOF`** é uma **constante** (um valor) que `fgetc`/`fscanf` devolvem quando não há mais nada para ler.
- **`feof(arq)`** é uma **função** que pergunta: "a última leitura bateu no fim do arquivo?". Devolve diferente de zero (verdadeiro) se sim.

Atenção: `feof` só fica verdadeiro **depois** de uma leitura que falhou. Por isso o slide 12 faz uma leitura **antes** do laço (veja o padrão C na próxima seção).

---

## 8. OS 3 LAÇOS DE LEITURA — o coração da prova

Quase todo exercício de leitura usa um destes três. **Decore os três.**

### Padrão A — caractere por caractere (`fgetc` + `EOF`)

Use quando o exercício fala em **caracteres, linhas, copiar, maiúsculas, mostrar o conteúdo**.

```c
int c;
while ((c = fgetc(arq)) != EOF) {
    /* faça algo com c */
}
```

Lendo a linha do `while` de dentro para fora:

```text
while ( (c = fgetc(arq))  != EOF )
         └──────┬──────┘     └─┬─┘
     1º lê um caractere    2º compara o que leu com EOF
        e guarda em c         se NÃO for o fim, entra no laço
```

> [!warning] Os parênteses em volta de `c = fgetc(arq)` são obrigatórios
> Sem eles, o C faz primeiro a comparação `fgetc(arq) != EOF` (que dá 0 ou 1) e guarda **esse 0/1** em `c`. O programa compila, mas fica errado.

### Padrão B — dado por dado (`fscanf` == quantidade)

Use quando o arquivo tem **números ou palavras** (somar, contar números, calcular média).

```c
/* um número por vez */
int n;
while (fscanf(arq, "%d", &n) == 1) {
    /* faça algo com n */
}

/* uma linha com vários campos: nome nota1 nota2 nota3 */
char nome[50];
float n1, n2, n3;
while (fscanf(arq, "%s %f %f %f", nome, &n1, &n2, &n3) == 4) {
    /* faça algo com nome, n1, n2, n3 */
}
```

**Regra:** compare com o **número de `%`** que você colocou no formato. 1 `%` → `== 1`; 4 `%` → `== 4`.

> [!note] E o `!= EOF` do slide 18?
> O slide 18 usa `while (fscanf(...) != EOF)`. Funciona se o arquivo estiver perfeito. Mas se alguma linha tiver um erro (ex.: uma letra no lugar da nota), `fscanf` devolve 0 (não `EOF`), não avança, e o laço **trava para sempre**. Com `== 4` o laço simplesmente para. Os dois são aceitos; `== N` é mais seguro.

### Padrão C — com `feof` (o jeito do slide 12)

```c
int c;
c = fgetc(arq);              /* 1. lê o primeiro ANTES do laço */
while (!feof(arq)) {         /* 2. enquanto NÃO chegou ao fim  */
    putchar(c);              /* 3. usa o caractere             */
    c = fgetc(arq);          /* 4. lê o próximo no FINAL do laço */
}
```

Esse jeito funciona, mas tem uma pegadinha: se você **esquecer a leitura antes do laço** e ler só no começo, o último caractere (ou número) é processado **duas vezes**. Por isso, prefira o Padrão A. Saiba reconhecer o Padrão C, porque ele está no slide.

### Qual padrão usar?

| O exercício fala em... | Padrão |
|---|---|
| caractere, letra, linha, copiar, maiúscula, mostrar o arquivo | **A** (`fgetc`) |
| número, soma, média, nome e nota, palavra, produto e quantidade | **B** (`fscanf`) |

---

## 9. Ler do teclado para gravar no arquivo

Muitos exercícios pedem: "peça X ao usuário e grave no arquivo". Você já conhece o `scanf`; aqui vão os cuidados.

### Um número ou uma palavra: `scanf`

```c
int idade;
char nome[50];
scanf("%d", &idade);   /* com &  */
scanf("%s", nome);     /* sem &  — lê só UMA palavra (para no espaço) */
```

### Uma frase inteira (com espaços), caractere a caractere: `getchar` + `fputc`

É exatamente a ideia do slide 10 (que usa `getche()` do `conio.h`, que só existe no Windows). A versão que funciona em qualquer computador:

```c
int c;
printf("Digite uma frase: ");
while ((c = getchar()) != '\n') {   /* lê do teclado até o ENTER */
    fputc(c, arq);                  /* grava cada caractere      */
}
fputc('\n', arq);                   /* fecha a linha no arquivo  */
```

Repare que é **o mesmo formato do Padrão A**, só que lendo do teclado (`getchar`) e parando no `'\n'` em vez de `EOF`.

> [!danger] Não use `gets`
> O slide 11 usa `gets(string)`. Essa função é perigosa (não sabe o tamanho do vetor) e foi **removida da linguagem no C11** — compiladores atuais reclamam ou recusam. Use o laço com `getchar` acima ou `fgets(frase, 100, stdin)`.

### Pegadinha: `scanf("%d")` seguido de leitura de frase

Depois de `scanf("%d", &opcao);` o **ENTER** que você digitou fica "sobrando" no teclado. Se logo depois vier o laço do `getchar`, ele lê esse ENTER e termina na hora, sem gravar nada. Solução: um `getchar();` sozinho logo após o `scanf` para "jogar fora" o ENTER (usado no exercício 20).

---

## 10. Receitas — os tipos de exercício que existem

Cada receita é só o **miolo** (passo 4 do molde). O resto é sempre o mesmo.

### R1 — Gravar algo fixo ou gerado por laço (`"w"` + `fprintf`)

```c
for (i = 1; i <= 100; i++) {
    fprintf(arq, "%d\n", i);
}
```

### R2 — Mostrar o arquivo na tela (`"r"` + Padrão A)

```c
while ((c = fgetc(arq)) != EOF) {
    putchar(c);            /* putchar(c) é o mesmo que printf("%c", c) */
}
```

### R3 — Contar caracteres (`"r"` + Padrão A + contador)

```c
int total = 0;
while ((c = fgetc(arq)) != EOF) {
    total++;
}
```

### R4 — Contar linhas (`"r"` + Padrão A + `if`)

```c
int linhas = 0;
while ((c = fgetc(arq)) != EOF) {
    if (c == '\n') {
        linhas++;
    }
}
```

Ideia: cada linha termina com um `'\n'`; contar linhas = contar `'\n'`.

### R5 — Somar / contar números (`"r"` + Padrão B)

```c
int n, soma = 0, qtd = 0;
while (fscanf(arq, "%d", &n) == 1) {
    soma = soma + n;
    qtd++;
}
```

### R6 — Copiar um arquivo para outro (dois arquivos: `"r"` e `"w"`)

```c
FILE *origem, *destino;
/* ... abre os dois e testa os dois ... */
while ((c = fgetc(origem)) != EOF) {
    fputc(c, destino);
}
fclose(origem);
fclose(destino);
```

Com **dois arquivos**, cada um tem seu ponteiro, seu `fopen`, seu teste de `NULL` e seu `fclose`.

### R7 — Copiar transformando (maiúsculas) — R6 + `toupper`

```c
#include <ctype.h>
...
while ((c = fgetc(origem)) != EOF) {
    fputc(toupper(c), destino);     /* toupper('a') devolve 'A' */
}
```

### R8 — Copiar numerando as linhas — R6 + "estou no começo da linha?"

```c
int linha = 1, inicio = 1;
while ((c = fgetc(origem)) != EOF) {
    if (inicio == 1) {                       /* começo de linha: escreve o número */
        fprintf(destino, "%d: ", linha);
        linha++;
        inicio = 0;
    }
    fputc(c, destino);
    if (c == '\n') {                         /* acabou a linha: a próxima é nova */
        inicio = 1;
    }
}
```

### R9 — Ler registros e filtrar (`fscanf` com vários campos + `if`)

```c
while (fscanf(entrada, "%s %f %f %f", nome, &n1, &n2, &n3) == 4) {
    media = (n1 + n2 + n3) / 3;
    if (media >= 6.0) {
        fprintf(saida, "%s %.2f\n", nome, media);
    }
}
```

### R10 — Acrescentar sem apagar (`"a"`)

```c
arq = fopen("agenda.txt", "a");   /* a única diferença é o modo */
fprintf(arq, "%s %s\n", nome, telefone);
```

### R11 — Gravar e depois ler o mesmo arquivo (abre, fecha, abre de novo)

```c
arq = fopen("pares.txt", "w");
/* ... grava ... */
fclose(arq);                      /* FECHA */

arq = fopen("pares.txt", "r");    /* REABRE em modo leitura */
/* ... lê ... */
fclose(arq);
```

Pode reaproveitar a mesma variável `arq`.

### R12 — Procurar uma palavra (`fscanf("%s")` + `strcmp`)

```c
#include <string.h>
...
while (fscanf(arq, "%s", palavra) == 1) {
    if (strcmp(palavra, procurada) == 0) {   /* strcmp == 0 → são iguais */
        cont++;
    }
}
```

Lembre: **não dá para comparar strings com `==`**. Use `strcmp`.

### R13 — Menu que repete (`do-while` + abrir/fechar dentro de cada opção)

```c
do {
    printf("1 - Adicionar\n2 - Ler\n3 - Sair\nOpcao: ");
    scanf("%d", &opcao);
    getchar();                       /* joga fora o ENTER */
    if (opcao == 1) {
        /* abre com "a", grava, fecha */
    } else if (opcao == 2) {
        /* abre com "r", mostra (R2), fecha */
    }
} while (opcao != 3);
```

---

## 11. Método para montar QUALQUER questão de arquivo

Na prova, antes de escrever código, responda estas 6 perguntas no rascunho:

1. **Quantos arquivos?** (um para cada `FILE *`)
2. **Qual o modo de cada um?** (`"r"`, `"w"` ou `"a"` — veja a seção 3)
3. **Preciso pedir algo ao usuário?** (`scanf` / `getchar` antes ou durante)
4. **Leio por caractere ou por dado?** (Padrão A ou B — seção 8)
5. **O que faço com cada coisa lida?** (contar, somar, gravar no outro arquivo, `if`...)
6. **O que mostro no final?** (`printf` do resultado depois do laço)

Depois, escreva **primeiro o molde** (includes, `main`, `FILE *`, `fopen`, `if NULL`, `fclose`, `return 0`) e **só então** preencha o miolo. Assim você nunca esquece o `fclose` nem o teste de `NULL`.

### Exemplo aplicado — exercício 15 (aprovados)

> "A partir do arquivo do exercício anterior, grave em `aprovados.txt` apenas os alunos com média maior ou igual a 6,0."

1. Quantos arquivos? **Dois**: `alunos.txt` e `aprovados.txt` → `FILE *entrada, *saida;`
2. Modos? `alunos.txt` só leio → `"r"`. `aprovados.txt` vou criar → `"w"`.
3. Usuário? **Não**.
4. Caractere ou dado? Linhas com `nome nota1 nota2 nota3` → **Padrão B** com `== 4`.
5. O que fazer? Calcular a média; **se** `>= 6.0`, `fprintf` em `saida`.
6. Mostrar? Uma mensagem de "pronto".

Com isso, o código praticamente se escreve sozinho (veja o gabarito do exercício 15).

---

## 12. Armadilhas comuns (revise na véspera)

| Erro | O que acontece | Como evitar |
|---|---|---|
| Esquecer `FILE *` com asterisco (`FILE arq;`) | Erro de compilação | É sempre `FILE *arq;` |
| Modo com aspas simples: `fopen("a.txt", 'r')` | Erro de compilação | Modo é string: `"r"` |
| Usar `"w"` quando era para acrescentar | Apaga o arquivo inteiro a cada execução | "sem apagar" / "adicionar" → `"a"` |
| Não testar `NULL` | Programa quebra se o arquivo não existir | `if (arq == NULL) { ... return 1; }` |
| Esquecer `fclose` | Dados podem não ser gravados | Escreva o `fclose` junto com o `fopen` |
| `char c` para receber `fgetc` | Laço infinito ou parada errada | `int c;` |
| Faltar parênteses: `while (c = fgetc(arq) != EOF)` | `c` vira 0 ou 1 | `while ((c = fgetc(arq)) != EOF)` |
| Inverter argumentos: `fputc(arq, c)` | Erro de compilação / aviso | **caractere primeiro**: `fputc(c, arq)` |
| `fprintf("%d", arq, n)` | Erro | **arquivo primeiro**: `fprintf(arq, "%d", n)` |
| Esquecer o `&` no `fscanf` com `int`/`float` | Programa quebra | `fscanf(arq, "%d", &n)` |
| Colocar `&` em string: `fscanf(arq, "%s", &nome)` | Aviso (funciona por acaso) | String vai **sem** `&` |
| Comparar strings com `==` | Sempre falso | `strcmp(a, b) == 0` |
| Ler e escrever o mesmo arquivo sem fechar e reabrir | Leitura não encontra nada | `fclose` e `fopen` de novo com `"r"` |
| `while (!feof(arq))` lendo dentro do laço, no início | Último item processado 2 vezes | Use Padrão A/B, ou leia antes do laço (Padrão C) |
| `gets(...)` | Removida no C11 | Laço com `getchar` ou `fgets` |
| `scanf("%d")` e depois ler frase | A frase sai vazia | `getchar();` logo depois do `scanf` |
| Esquecer `#include <ctype.h>` (toupper) ou `<string.h>` (strcmp) | Aviso / erro | Confira os includes no final |
| Contar linhas de arquivo cuja última linha não tem `'\n'` | Conta uma linha a menos | Na lista, todos os arquivos gravados com `fprintf("...\n")` terminam em `'\n'`, então não há problema |

---

## 13. Mapa dos 20 exercícios da lista

| Ex. | Arquivo(s) e modo | Leitura/escrita | Receita |
|---|---|---|---|
| 1 | `ola.txt` `"w"` | `fprintf` | R1 |
| 2 | `frase.txt` `"w"` | `getchar` + `fputc` | Seção 9 |
| 3 | `frase.txt` `"r"` | Padrão A + `putchar` | R2 |
| 4 | `numeros.txt` `"w"` | `for` + `fprintf` | R1 |
| 5 | `perfil.txt` `"w"` | `scanf` + `fprintf` | R1 |
| 6 | `inexistente.txt` `"r"` | só o teste de `NULL` | Seção 4 |
| 7 | `numeros.txt` `"r"` | Padrão B (`%d`) | R5 |
| 8 | nome digitado `"r"` | Padrão A + conta `'\n'` | R4 |
| 9 | nome digitado `"r"` | Padrão A + conta tudo | R3 |
| 10 | `notas.txt` `"w"` | `scanf` + `fprintf` | R1 (slide 19) |
| 11 | `origem.txt` `"r"` → `copia.txt` `"w"` | Padrão A + `fputc` | R6 |
| 12 | `agenda.txt` `"a"` | `scanf` + `fprintf` | R10 |
| 13 | `pares.txt` `"w"` e depois `"r"` | `fprintf`, depois Padrão B | R11 + R5 |
| 14 | `alunos.txt` `"r"` | Padrão B (`== 4`) | R9 sem filtro (slide 18) |
| 15 | `alunos.txt` `"r"` → `aprovados.txt` `"w"` | Padrão B + `if` | R9 |
| 16 | `origem.txt` `"r"` → `numerado.txt` `"w"` | Padrão A + controle de início | R8 |
| 17 | `origem.txt` `"r"` → `maiusculo.txt` `"w"` | Padrão A + `toupper` | R7 |
| 18 | `origem.txt` `"r"` | Padrão B (`%s`) + `strcmp` | R12 |
| 19 | `estoque.txt` `"a"` e depois `"r"` | `fprintf`, depois Padrão B (`== 2`) | R10 + R11 + R5 |
| 20 | `diario.txt` `"a"` ou `"r"` | menu + `getchar`/`fputc` + Padrão A | R13 |

Nos exercícios 11, 16, 17 e 18, o enunciado não dá o nome do arquivo de entrada; no gabarito usei `origem.txt`. Também daria para pedir o nome ao usuário, como no exercício 8.

---

## 14. Treino para fazer à mão, sem consulta

### Etapa 1 — Decorar as peças (30 min)

Escreva no papel, **de memória**, até sair sem erro 3 vezes seguidas:

1. o **molde** da seção 2;
2. o **Padrão A** (`while ((c = fgetc(arq)) != EOF)`);
3. o **Padrão B** com `%d` e com `%s %f %f %f`;
4. a tabela `"r"` / `"w"` / `"a"`.

### Etapa 2 — Perguntas rápidas (responda e depois abra)

> [!question]- Qual biblioteca define `FILE`, `fopen`, `fprintf` e `EOF`?
> `stdio.h`.

> [!question]- O que `fopen` devolve quando não consegue abrir o arquivo?
> `NULL`.

> [!question]- Qual modo apaga o conteúdo do arquivo se ele já existir?
> `"w"`.

> [!question]- Qual modo usar para adicionar dados sem apagar os anteriores?
> `"a"`.

> [!question]- Qual a ordem dos argumentos de `fputc`?
> Primeiro o caractere, depois o arquivo: `fputc(c, arq);`.

> [!question]- Qual a ordem dos argumentos de `fprintf` e `fscanf`?
> Primeiro o arquivo, depois o formato, depois as variáveis: `fprintf(arq, "%d\n", n);`.

> [!question]- Por que a variável que recebe `fgetc` deve ser `int`?
> Porque `fgetc` pode devolver `EOF`, que não cabe com segurança num `char`.

> [!question]- O que `fscanf(arq, "%s %d", nome, &q)` devolve quando lê a linha com sucesso? E no fim do arquivo?
> Devolve `2` (duas variáveis lidas). No fim do arquivo devolve `EOF`.

> [!question]- Como contar as linhas de um arquivo?
> Lendo caractere por caractere com `fgetc` e somando 1 a cada `'\n'`.

> [!question]- Qual a diferença entre arquivo texto e binário?
> Texto guarda caracteres em linhas (legível no Bloco de Notas). Binário guarda os bytes dos dados (`int`, `struct`...) e permite acesso aleatório.

> [!question]- O que acontece se o programa terminar sem `fclose`?
> Pode haver perda de dados ou o arquivo pode ficar corrompido.

> [!question]- Quais são as duas tarefas de `fopen` segundo o slide?
> (1) Criar e preencher a estrutura `FILE`; (2) retornar um ponteiro para essa estrutura.

### Etapa 3 — Resolver a lista no papel

Ordem sugerida (do mais fácil ao mais difícil, agrupando o que se parece):

1. **Escrita:** 1 → 4 → 5 → 10 → 2
2. **Abertura e erro:** 6
3. **Leitura por caractere:** 3 → 9 → 8
4. **Leitura por dado:** 7 → 13 → 14
5. **Dois arquivos:** 11 → 17 → 15 → 16
6. **Acrescentar:** 12 → 19
7. **Desafios:** 18 → 20

Para cada exercício:

1. responda as 6 perguntas da seção 11 no rascunho;
2. escreva o código completo **sem olhar nada**;
3. só então abra o gabarito e marque com caneta de outra cor o que errou;
4. se errou, refaça o exercício inteiro no dia seguinte.

### Etapa 4 — Testar no computador (opcional, mas ajuda muito)

Digite sua versão em `02_praticas/lista10_arquivos/exN.c`, compile e veja o `.txt` que ele cria. Para os exercícios que **leem** um arquivo, crie antes o arquivo de entrada na mesma pasta onde o programa roda. Exemplos usados nos testes do gabarito:

`alunos.txt` (exercícios 14 e 15):

```text
Ana 7 8 9
Bruno 5 4 6
Carla 6 6 6
```

`origem.txt` (exercícios 11, 16, 17 e 18):

```text
a casa e bonita
minha casa
casa, casa
```

---

## 15. Gabarito completo dos 20 exercícios

Todos os códigos abaixo foram compilados com `gcc -std=c11 -Wall -Wextra` sem nenhum aviso e testados. **Clique para abrir só depois de tentar.**

> [!example]- Exercício 1 — Criar ola.txt com fprintf
> ```c
> #include <stdio.h>
>
> int main() {
>     FILE *arq;
>
>     arq = fopen("ola.txt", "w");
>     if (arq == NULL) {
>         printf("Erro ao abrir o arquivo.\n");
>         return 1;
>     }
>
>     fprintf(arq, "Ola, mundo!\n");
>
>     fclose(arq);
>     printf("Arquivo ola.txt criado.\n");
>     return 0;
> }
> ```

> [!example]- Exercício 2 — Gravar frase caractere a caractere
> ```c
> #include <stdio.h>
>
> int main() {
>     FILE *arq;
>     int c;
>
>     arq = fopen("frase.txt", "w");
>     if (arq == NULL) {
>         printf("Erro ao abrir o arquivo.\n");
>         return 1;
>     }
>
>     printf("Digite uma frase: ");
>     while ((c = getchar()) != '\n') {   /* le do teclado ate o ENTER */
>         fputc(c, arq);                  /* grava 1 caractere no arquivo */
>     }
>     fputc('\n', arq);                   /* termina a linha no arquivo */
>
>     fclose(arq);
>     printf("Frase gravada em frase.txt\n");
>     return 0;
> }
> ```

> [!example]- Exercício 3 — Mostrar frase.txt com fgetc
> ```c
> #include <stdio.h>
>
> int main() {
>     FILE *arq;
>     int c;
>
>     arq = fopen("frase.txt", "r");
>     if (arq == NULL) {
>         printf("Erro ao abrir o arquivo.\n");
>         return 1;
>     }
>
>     while ((c = fgetc(arq)) != EOF) {
>         putchar(c);
>     }
>
>     fclose(arq);
>     return 0;
> }
> ```

> [!example]- Exercício 4 — Números de 1 a 100
> ```c
> #include <stdio.h>
>
> int main() {
>     FILE *arq;
>     int i;
>
>     arq = fopen("numeros.txt", "w");
>     if (arq == NULL) {
>         printf("Erro ao abrir o arquivo.\n");
>         return 1;
>     }
>
>     for (i = 1; i <= 100; i++) {
>         fprintf(arq, "%d\n", i);
>     }
>
>     fclose(arq);
>     printf("Numeros gravados em numeros.txt\n");
>     return 0;
> }
> ```

> [!example]- Exercício 5 — Nome e idade em perfil.txt
> ```c
> #include <stdio.h>
>
> int main() {
>     FILE *arq;
>     char nome[50];
>     int idade;
>
>     printf("Nome: ");
>     scanf("%s", nome);          /* nome SEM & (vetor de char) */
>     printf("Idade: ");
>     scanf("%d", &idade);        /* int COM & */
>
>     arq = fopen("perfil.txt", "w");
>     if (arq == NULL) {
>         printf("Erro ao abrir o arquivo.\n");
>         return 1;
>     }
>
>     fprintf(arq, "Nome: %s\n", nome);
>     fprintf(arq, "Idade: %d\n", idade);
>
>     fclose(arq);
>     printf("Dados gravados em perfil.txt\n");
>     return 0;
> }
> ```

> [!example]- Exercício 6 — Abrir arquivo inexistente
> ```c
> #include <stdio.h>
>
> int main() {
>     FILE *arq;
>
>     arq = fopen("inexistente.txt", "r");
>     if (arq == NULL) {
>         printf("Erro: o arquivo inexistente.txt nao existe.\n");
>         return 1;
>     }
>
>     printf("O arquivo foi aberto.\n");
>     fclose(arq);
>     return 0;
> }
> ```

> [!example]- Exercício 7 — Somar os números de numeros.txt
> ```c
> #include <stdio.h>
>
> int main() {
>     FILE *arq;
>     int n, soma = 0;
>
>     arq = fopen("numeros.txt", "r");
>     if (arq == NULL) {
>         printf("Erro ao abrir o arquivo.\n");
>         return 1;
>     }
>
>     while (fscanf(arq, "%d", &n) == 1) {
>         soma = soma + n;
>     }
>
>     fclose(arq);
>     printf("Soma = %d\n", soma);
>     return 0;
> }
> ```

> [!example]- Exercício 8 — Contar linhas
> ```c
> #include <stdio.h>
>
> int main() {
>     FILE *arq;
>     char nome[100];
>     int c, linhas = 0;
>
>     printf("Nome do arquivo: ");
>     scanf("%s", nome);
>
>     arq = fopen(nome, "r");          /* nome do arquivo vem da variavel */
>     if (arq == NULL) {
>         printf("Erro ao abrir o arquivo.\n");
>         return 1;
>     }
>
>     while ((c = fgetc(arq)) != EOF) {
>         if (c == '\n') {
>             linhas++;
>         }
>     }
>
>     fclose(arq);
>     printf("O arquivo tem %d linhas.\n", linhas);
>     return 0;
> }
> ```
>
> Se a última linha do arquivo não terminar com `'\n'`, ela não é contada. Para arquivos gravados com `fprintf("...\n")` isso não acontece.

> [!example]- Exercício 9 — Contar caracteres
> ```c
> #include <stdio.h>
>
> int main() {
>     FILE *arq;
>     char nome[100];
>     int c, total = 0;
>
>     printf("Nome do arquivo: ");
>     scanf("%s", nome);
>
>     arq = fopen(nome, "r");
>     if (arq == NULL) {
>         printf("Erro ao abrir o arquivo.\n");
>         return 1;
>     }
>
>     while ((c = fgetc(arq)) != EOF) {
>         total++;                     /* cada fgetc que deu certo = 1 caractere */
>     }
>
>     fclose(arq);
>     printf("O arquivo tem %d caracteres.\n", total);
>     return 0;
> }
> ```

> [!example]- Exercício 10 — Três notas e a média
> ```c
> #include <stdio.h>
>
> int main() {
>     FILE *arq;
>     float mat, fis, qui, media;
>
>     printf("Nota de Matematica: ");
>     scanf("%f", &mat);
>     printf("Nota de Fisica: ");
>     scanf("%f", &fis);
>     printf("Nota de Quimica: ");
>     scanf("%f", &qui);
>
>     media = (mat + fis + qui) / 3;
>
>     arq = fopen("notas.txt", "w");
>     if (arq == NULL) {
>         printf("Erro ao abrir o arquivo.\n");
>         return 1;
>     }
>
>     fprintf(arq, "Matematica: %.2f\n", mat);
>     fprintf(arq, "Fisica: %.2f\n", fis);
>     fprintf(arq, "Quimica: %.2f\n", qui);
>     fprintf(arq, "Media: %.2f\n", media);
>
>     fclose(arq);
>     printf("Notas gravadas em notas.txt\n");
>     return 0;
> }
> ```

> [!example]- Exercício 11 — Copiar origem.txt para copia.txt
> ```c
> #include <stdio.h>
>
> int main() {
>     FILE *origem, *copia;
>     int c;
>
>     origem = fopen("origem.txt", "r");
>     if (origem == NULL) {
>         printf("Erro ao abrir origem.txt\n");
>         return 1;
>     }
>
>     copia = fopen("copia.txt", "w");
>     if (copia == NULL) {
>         printf("Erro ao criar copia.txt\n");
>         fclose(origem);
>         return 1;
>     }
>
>     while ((c = fgetc(origem)) != EOF) {
>         fputc(c, copia);
>     }
>
>     fclose(origem);
>     fclose(copia);
>     printf("Copia concluida.\n");
>     return 0;
> }
> ```

> [!example]- Exercício 12 — Agenda (acrescentar)
> ```c
> #include <stdio.h>
>
> int main() {
>     FILE *arq;
>     char nome[50], telefone[20];
>
>     printf("Nome: ");
>     scanf("%s", nome);
>     printf("Telefone: ");
>     scanf("%s", telefone);
>
>     arq = fopen("agenda.txt", "a");      /* "a" = adiciona no final, nao apaga */
>     if (arq == NULL) {
>         printf("Erro ao abrir o arquivo.\n");
>         return 1;
>     }
>
>     fprintf(arq, "%s %s\n", nome, telefone);
>
>     fclose(arq);
>     printf("Contato adicionado.\n");
>     return 0;
> }
> ```

> [!example]- Exercício 13 — Pares: gravar e depois contar
> ```c
> #include <stdio.h>
>
> int main() {
>     FILE *arq;
>     int i, n, qtd = 0;
>
>     /* Parte 1: gravar */
>     arq = fopen("pares.txt", "w");
>     if (arq == NULL) {
>         printf("Erro ao abrir o arquivo.\n");
>         return 1;
>     }
>     for (i = 0; i <= 50; i = i + 2) {
>         fprintf(arq, "%d\n", i);
>     }
>     fclose(arq);                          /* fecha antes de reabrir */
>
>     /* Parte 2: ler e contar */
>     arq = fopen("pares.txt", "r");
>     if (arq == NULL) {
>         printf("Erro ao abrir o arquivo.\n");
>         return 1;
>     }
>     while (fscanf(arq, "%d", &n) == 1) {
>         qtd++;
>     }
>     fclose(arq);
>
>     printf("O arquivo tem %d numeros.\n", qtd);
>     return 0;
> }
> ```

> [!example]- Exercício 14 — Média de cada aluno
> ```c
> #include <stdio.h>
>
> int main() {
>     FILE *arq;
>     char nome[50];
>     float n1, n2, n3, media;
>
>     arq = fopen("alunos.txt", "r");
>     if (arq == NULL) {
>         printf("Erro ao abrir o arquivo.\n");
>         return 1;
>     }
>
>     while (fscanf(arq, "%s %f %f %f", nome, &n1, &n2, &n3) == 4) {
>         media = (n1 + n2 + n3) / 3;
>         printf("%s: media %.2f\n", nome, media);
>     }
>
>     fclose(arq);
>     return 0;
> }
> ```

> [!example]- Exercício 15 — Aprovados
> ```c
> #include <stdio.h>
>
> int main() {
>     FILE *entrada, *saida;
>     char nome[50];
>     float n1, n2, n3, media;
>
>     entrada = fopen("alunos.txt", "r");
>     if (entrada == NULL) {
>         printf("Erro ao abrir alunos.txt\n");
>         return 1;
>     }
>
>     saida = fopen("aprovados.txt", "w");
>     if (saida == NULL) {
>         printf("Erro ao criar aprovados.txt\n");
>         fclose(entrada);
>         return 1;
>     }
>
>     while (fscanf(entrada, "%s %f %f %f", nome, &n1, &n2, &n3) == 4) {
>         media = (n1 + n2 + n3) / 3;
>         if (media >= 6.0) {
>             fprintf(saida, "%s %.2f\n", nome, media);
>         }
>     }
>
>     fclose(entrada);
>     fclose(saida);
>     printf("Aprovados gravados em aprovados.txt\n");
>     return 0;
> }
> ```

> [!example]- Exercício 16 — Numerar as linhas
> ```c
> #include <stdio.h>
>
> int main() {
>     FILE *entrada, *saida;
>     int c;
>     int linha = 1;
>     int inicio = 1;      /* 1 = estou no comeco de uma linha */
>
>     entrada = fopen("origem.txt", "r");
>     if (entrada == NULL) {
>         printf("Erro ao abrir origem.txt\n");
>         return 1;
>     }
>
>     saida = fopen("numerado.txt", "w");
>     if (saida == NULL) {
>         printf("Erro ao criar numerado.txt\n");
>         fclose(entrada);
>         return 1;
>     }
>
>     while ((c = fgetc(entrada)) != EOF) {
>         if (inicio == 1) {
>             fprintf(saida, "%d: ", linha);
>             linha++;
>             inicio = 0;
>         }
>         fputc(c, saida);
>         if (c == '\n') {
>             inicio = 1;              /* o proximo caractere comeca linha nova */
>         }
>     }
>
>     fclose(entrada);
>     fclose(saida);
>     printf("Arquivo numerado.txt criado.\n");
>     return 0;
> }
> ```

> [!example]- Exercício 17 — Copiar em maiúsculas
> ```c
> #include <stdio.h>
> #include <ctype.h>
>
> int main() {
>     FILE *entrada, *saida;
>     int c;
>
>     entrada = fopen("origem.txt", "r");
>     if (entrada == NULL) {
>         printf("Erro ao abrir origem.txt\n");
>         return 1;
>     }
>
>     saida = fopen("maiusculo.txt", "w");
>     if (saida == NULL) {
>         printf("Erro ao criar maiusculo.txt\n");
>         fclose(entrada);
>         return 1;
>     }
>
>     while ((c = fgetc(entrada)) != EOF) {
>         fputc(toupper(c), saida);
>     }
>
>     fclose(entrada);
>     fclose(saida);
>     printf("Arquivo maiusculo.txt criado.\n");
>     return 0;
> }
> ```

> [!example]- Exercício 18 — Contar uma palavra
> ```c
> #include <stdio.h>
> #include <string.h>
>
> int main() {
>     FILE *arq;
>     char procurada[50], palavra[50];
>     int cont = 0;
>
>     printf("Palavra a procurar: ");
>     scanf("%s", procurada);
>
>     arq = fopen("origem.txt", "r");
>     if (arq == NULL) {
>         printf("Erro ao abrir o arquivo.\n");
>         return 1;
>     }
>
>     while (fscanf(arq, "%s", palavra) == 1) {     /* le palavra por palavra */
>         if (strcmp(palavra, procurada) == 0) {
>             cont++;
>         }
>     }
>
>     fclose(arq);
>     printf("A palavra \"%s\" aparece %d vez(es).\n", procurada, cont);
>     return 0;
> }
> ```
>
> `fscanf("%s")` separa as palavras só por espaço e quebra de linha. Por isso `casa,` (com vírgula) **não** conta como `casa`. No teste com `origem.txt`, `casa` aparece 4 vezes no texto, mas o programa conta 3.

> [!example]- Exercício 19 — Controle de estoque
> ```c
> #include <stdio.h>
>
> int main() {
>     FILE *arq;
>     char produto[50];
>     int qtd, total = 0;
>
>     printf("Produto: ");
>     scanf("%s", produto);
>     printf("Quantidade: ");
>     scanf("%d", &qtd);
>
>     /* Parte 1: adicionar no final */
>     arq = fopen("estoque.txt", "a");
>     if (arq == NULL) {
>         printf("Erro ao abrir o arquivo.\n");
>         return 1;
>     }
>     fprintf(arq, "%s %d\n", produto, qtd);
>     fclose(arq);
>
>     /* Parte 2: ler tudo e somar */
>     arq = fopen("estoque.txt", "r");
>     if (arq == NULL) {
>         printf("Erro ao abrir o arquivo.\n");
>         return 1;
>     }
>     while (fscanf(arq, "%s %d", produto, &qtd) == 2) {
>         total = total + qtd;
>     }
>     fclose(arq);
>
>     printf("Total de itens em estoque: %d\n", total);
>     return 0;
> }
> ```

> [!example]- Exercício 20 — Menu do diário
> ```c
> #include <stdio.h>
>
> int main() {
>     FILE *arq;
>     int opcao, c;
>
>     do {
>         printf("\n1 - Adicionar anotacao\n");
>         printf("2 - Ler diario\n");
>         printf("3 - Sair\n");
>         printf("Opcao: ");
>         scanf("%d", &opcao);
>         getchar();                    /* joga fora o ENTER que sobrou do scanf */
>
>         if (opcao == 1) {
>             arq = fopen("diario.txt", "a");
>             if (arq == NULL) {
>                 printf("Erro ao abrir o arquivo.\n");
>             } else {
>                 printf("Digite a anotacao: ");
>                 while ((c = getchar()) != '\n') {
>                     fputc(c, arq);
>                 }
>                 fputc('\n', arq);
>                 fclose(arq);
>                 printf("Anotacao salva.\n");
>             }
>         } else if (opcao == 2) {
>             arq = fopen("diario.txt", "r");
>             if (arq == NULL) {
>                 printf("O diario ainda esta vazio.\n");
>             } else {
>                 printf("\n--- DIARIO ---\n");
>                 while ((c = fgetc(arq)) != EOF) {
>                     putchar(c);
>                 }
>                 fclose(arq);
>             }
>         } else if (opcao != 3) {
>             printf("Opcao invalida.\n");
>         }
>     } while (opcao != 3);
>
>     printf("Ate mais!\n");
>     return 0;
> }
> ```
>
> A opção 2 trata o caso de o diário ainda não existir (`fopen` com `"r"` devolve `NULL`) sem encerrar o programa: só avisa e volta ao menu.

---

## 16. Resumo de uma página (para a véspera)

```c
#include <stdio.h>      /* FILE, fopen, fclose, fprintf, fscanf, fgetc, fputc, EOF */
#include <ctype.h>      /* toupper (só se precisar)  */
#include <string.h>     /* strcmp  (só se precisar)  */

FILE *arq;                                   /* declarar             */
arq = fopen("x.txt", "r");                   /* "r" ler | "w" criar/apagar | "a" acrescentar */
if (arq == NULL) { printf("Erro\n"); return 1; }

fprintf(arq, "%d\n", n);                     /* escrever formatado   */
fputc(c, arq);                               /* escrever 1 caractere */

while ((c = fgetc(arq)) != EOF) { ... }      /* ler caractere: int c */
while (fscanf(arq, "%d", &n) == 1) { ... }   /* ler dado: == nº de % */

fclose(arq);                                 /* fechar               */
```

- `fprintf` = `printf` com `arq` na frente; `fscanf` = `scanf` com `arq` na frente.
- `fputc(c, arq)`: caractere **primeiro**.
- Linha = `'\n'`. Fim do arquivo = `EOF`.
- Gravar e depois ler: `fclose` e `fopen` de novo com `"r"`.
- Dois arquivos = dois `FILE *`, dois `fopen`, dois testes de `NULL`, dois `fclose`.

---

## Vídeos recomendados

> [!tip] Como usar
> Leia primeiro a seção do guia e depois assista ao vídeo correspondente. Se ficar alguma dúvida, volte ao guia. Todos os links foram conferidos em 19/12/2026.

**Em português — canal Programação Descomplicada** (Prof. André Backes, UFU). Aulas curtas, uma ideia por vídeo, com código em C.

| Vídeo | O que ajuda a entender |
|---|---|
| [Aula 66 — Arquivos: Introdução](https://www.youtube.com/watch?v=LNu-0bzxpos) | O que é um arquivo (seção 1) |
| [Aula 67 — Arquivos: Arquivos texto e binário](https://www.youtube.com/watch?v=ueg-IE8cZH4) | Texto × binário (seção 1) |
| [Aula 68 — Arquivos: Abrir e Fechar](https://www.youtube.com/watch?v=uYymG_oUPeY) | `fopen`, modos, `NULL` e `fclose` (seções 2 a 5) |
| [Aula 69 — Arquivos: fputc()](https://www.youtube.com/watch?v=X6BcBhRCR8M) | Gravar caractere com `fputc` (seção 6.1) |
| [Aula 70 — Arquivos: fgetc()](https://www.youtube.com/watch?v=FwW2T3jGvdg) | Ler caractere com `fgetc` (seção 7.1) |
| [Aula 71 — Arquivos: Trabalhando com Arquivos](https://www.youtube.com/watch?v=WdZv1gCpDjg) | Juntando tudo num programa |
| [Aula 72 — Arquivos: a constante EOF](https://www.youtube.com/watch?v=xN61MLUgkSg) | A constante `EOF` (seções 7.3 e 8) |
| [Aula 77 — Arquivos: fprintf()](https://www.youtube.com/watch?v=4WlsKHHVda0) | Gravar formatado com `fprintf` (seção 6.2) |
| [Aula 78 — Arquivos: fscanf()](https://www.youtube.com/watch?v=jnotzdaKjOI) | Ler formatado com `fscanf` (seção 7.2) |
| [Aula 90 — Mau uso da função FEOF()](https://www.youtube.com/watch?v=2pNlbC_VN94) | Por que `while (!feof(arq))` dá problema (Padrão C, seção 8) |
| [Aula 89 — Exercício: Lendo uma Lista de Compras de um arquivo](https://www.youtube.com/watch?v=K0mWGnqpyuo) | Exercício completo: ler uma lista de compras de um arquivo |
| [Aula 81 — Limpar o Buffer do Teclado](https://www.youtube.com/watch?v=ixk5RIqABjI) | O ENTER que sobra depois do `scanf` (seção 9, exercício 20) |

Playlist do assunto: [Linguagem C — Arquivos](https://www.youtube.com/playlist?list=PL8iN9FQ7_jt4TfE02fK7gCkYOzL4htaE2). Os vídeos de `fwrite`, `fread`, `fseek` e `rewind` dessa playlist são de arquivo binário e não caem na lista 10.

**Complemento — CS50 em português** (canal oficial do CS50, curso de Introdução à Ciência da Computação de Harvard). Aula longa, ótima para ver o assunto com outra abordagem.

| Vídeo | O que ajuda a entender |
|---|---|
| [Aula 4 — Memória](https://www.youtube.com/watch?v=DweS4KseeDE) | No final da aula: `fopen`, `fprintf` e leitura de arquivos |

---

## Ver também

- [[01_explicacao_da_ia/nivel-1-fundamentos|Nível 1 — Fundamentos]] (`printf`, `scanf`, formatos `%d`, `%f`, `%s`)
- [[01_explicacao_da_ia/nivel-3-repeticao|Nível 3 — Repetição]] (`while`, `do-while`, `for`)
- [[01_explicacao_da_ia/nivel-5-vetores-matrizes|Nível 5 — Vetores e matrizes]] (strings como vetor de `char`, `'\0'`)
- `03_material_extra/doc_c_oficial/File input_output.md` (referência oficial das funções de arquivo)
- Fontes: `00_material_aula_ifmg/aulas/aula3_arquivos.pdf` e `00_material_aula_ifmg/atividades/lista10_arquivos.pdf`
