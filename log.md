# Log da Wiki

## [2026-12-19] revisão | Vídeos recomendados nas explicações

Acrescentada a seção "Vídeos recomendados" antes de "Ver também" em todas as explicações de `01_explicacao_da_ia/` (níveis 1 a 10). Fonte principal em português: canal Programação Descomplicada (Prof. André Backes, UFU), cursos "Linguagem C" e "Estrutura de Dados em Linguagem C". Complemento: CS50x em português, no canal oficial do CS50 (Harvard). Os 94 vídeos e as 16 playlists foram conferidos (título e canal) em 19/12/2026.

## [2026-12-19] revisão | Pilha é a Lista 7 e fila é a Lista 8

Corrigida a numeração: `lista8_pilha.pdf` → `lista7_pilha.pdf`, `lista7_fila.pdf` → `lista8_fila.pdf`, pastas `02_praticas/lista8_pilha/` → `lista7_pilha/` e `lista7_fila/` → `lista8_fila/`, explicações `nivel-8-pilhas.md` → `nivel-7-pilhas.md` e `nivel-7-filas.md` → `nivel-8-filas.md`. Registrado também o novo nome `lista9_listas.pdf`. Atualizados títulos, links, `index.md` e `AGENTS.md`. Os commits antigos das práticas continuam com os caminhos anteriores.

## [2026-12-19] revisão | Numeração dos níveis igual à das listas

Renumeradas as explicações de `01_explicacao_da_ia/` para começar em 1 e acompanhar as listas: `nivel-1-fundamentos` … `nivel-6-structs`. Separada `nivel-6-pilhas-filas-listas.md` em `nivel-7-filas.md`, `nivel-8-pilhas.md` e `nivel-9-listas.md`; as seções comuns (visão geral, escolha da estrutura e roteiro) foram repetidas em cada uma, e complexidade, erros, correções dos slides, checklist e resumo ficaram só com a parte de cada estrutura. Renomeado `lista5_extra.jpeg` para `lista5_vetor_extra.jpeg`. Atualizados títulos, links internos, `index.md`, `AGENTS.md` e `02_praticas/dúvidas.md`. As entradas anteriores deste log mantêm os nomes antigos.

## [2026-12-15] ingest | aula3_arquivos.pdf + lista10_arquivos.pdf

Renomeados os arquivos novos para o padrão (`lista10_arquivos.pdf`, `aula3_arquivos.pdf`) e numeradas as aulas (`aula1_struct.pdf`, `aula2_pilha_fila_lista.pdf`, `aula2_codigo_empilha.rtf`). Criada `01_explicacao_da_ia/nivel-10-arquivos.md`, voltada à prova de arquivos: molde do programa, modos de abertura, escrita e leitura, os 3 laços de leitura, receitas, método de montagem, armadilhas (incluindo divergências dos slides: modo `"a"`, `char` com `EOF`, `gets`, `exit` sem `stdlib.h`, `conio.h`), plano de treino e gabarito dos 20 exercícios, compilados com `gcc -std=c11 -Wall -Wextra` e testados. Atualizados `index.md` e `AGENTS.md`.

## [2026-10-05] query | Por que o Bubble Sort usa TAMANHO - 1 passadas?

Acrescentada ao exemplo fácil de `01_explicacao_da_ia/nivel-4-vetores-matrizes.md` a justificativa do limite do laço externo: após posicionar os maiores elementos, o menor já ocupa a posição restante. Incluída a contagem de três passadas com os valores 0, 1 e 2 e esclarecida a diferença entre o limite fixo e a parada antecipada.

## [2026-10-05] query | Bubble Sort termina após a primeira passada?

Complementado o exemplo de `01_explicacao_da_ia/nivel-4-vetores-matrizes.md` com a segunda e a terceira passadas do vetor `5 2 8 1`. Esclarecida a diferença entre terminar uma passada e concluir a ordenação, incluindo por que o `1` só é comparado com o `5` e o `2` nas passadas seguintes.

## [2026-10-01] query | Uso de const em parâmetro de vetor

Explicado em `01_explicacao_da_ia/nivel-4-vetores-matrizes.md` que `const int vetor[]` permite a leitura dos elementos, mas impede que a função os altere por esse parâmetro. Registrada também a equivalência com `const int *vetor` em parâmetros e a diferença entre proteger o acesso da função e tornar o vetor original constante.

## [2026-09-27] conteúdo | Pilhas, filas e listas

Analisados `aula_pilha_fila_lista.pdf`, `lista7_fila.pdf` e `lista8_pilha.pdf`. Criada `wiki/conteudo/nivel-6-pilhas-filas-listas.md` com explicações simples e técnicas, diagramas, comparação de complexidade, correções dos exemplos dos slides e códigos progressivos (fácil, intermediário e difícil) com saídas. Índice e navegação do Nível 5 atualizados.

## [2026-07-01] query | Lista de exercícios para prova de recuperação

Criada `wiki/analises/simulado-recuperacao.md`: lista de prática cumulativa (Níveis 0–5) para a prova de recuperação (100 pts), organizada por tema em ordem crescente + simulado cronometrado de 6 questões + checklist de armadilhas.

## [2026-06-28] ingest | aula_struct.pdf + lista6_struct.pdf + lista5_extra.jpeg + web_sintaxe_c.pdf

Ingeridas as 4 fontes novas adicionadas a `raw/`:
- `ifmg/aula_struct.pdf` (36 slides) + `ifmg/lista6_struct.pdf` (Lista 6) → criada `wiki/conteudo/nivel-5-structs.md` (didática completa: 3 formas de declarar, acesso por campo, vetor de registros, struct aninhada, structs e funções com `->`, exemplos e exercícios resolvidos da Lista 6).
- `doc_auxiliares/web_sintaxe_c.pdf` (Apêndice D — Manual de Sintaxe ANSI C) → criada `wiki/conteudo/referencia-sintaxe-c.md` (cheat-sheet de toda a sintaxe + seção de erratas: `int` 16-bit, `\h`, `#erro`, vírgula decimal, etc.).
- `ifmg/lista5_extra.jpeg` (3 exercícios extras de vetores) → adicionado ex. resolvido (maior + posição em Q de 20 positivos) a `nivel-4-vetores-matrizes.md`.
- Atualizados: `index.md` (nova seção "Material da Disciplina (IFMG) e Auxiliar" + tabela de conteúdo), `analises/roteiro-estudo-listas-ifmg.md` (Lista 6 / Nível 5 + checklist), frontmatter de `nivel-4`.

## [2026-05-27] conteudo | Material didático por nível (5 arquivos)

Criada pasta `wiki/conteudo/` com explicações simples + técnicas + código de exemplo para cada nível do roteiro:
- `nivel-0-fundamentos.md` — programa C básico, tipos, printf/scanf, operadores
- `nivel-1-condicionais.md` — if/else, switch, lógicos, ternário
- `nivel-2-repeticao.md` — for/while/do-while, break/continue, padrões clássicos (acumulador, contador, max/min, dígitos, fatorial, Fibonacci, primo, palíndromo)
- `nivel-3-funcoes.md` — funções, valor vs referência, ponteiros, recursão, swap, MDC
- `nivel-4-vetores-matrizes.md` — arrays, strings, matrizes 2D, Bubble Sort, diagonais, transposta, multiplicação, vetores em funções

Cada arquivo segue o padrão: Explicação simples (analogia) → Explicação técnica → Sintaxe/Tabela → Código → Exercícios resolvidos das listas IFMG → Armadilhas. Index atualizado.

## [2026-05-27] análise | Roteiro de estudo — Listas IFMG (5 listas)

Lidas e analisadas as 5 listas de exercícios do IFMG: algoritmos básicos (11 ex.), condicionais (15 ex.), repetição (20 ex.), funções (25 ex.), vetores e matrizes (30 ex.). Criada a página `wiki/analises/roteiro-estudo-listas-ifmg.md` com todos os tópicos necessários organizados em 4 níveis de dependência: fundamentos → condicionais → repetição → funções → vetores/matrizes. Inclui código de referência, tabela de armadilhas comuns e checklist de estudo por lista.

## [2026-05-26] ingest | ISO:IEC9899:2011.pdf (padrão C11 oficial, 701 páginas)

Lido e indexado o padrão oficial C11 (draft N1570). Resumo completo adicionado ao index.md: estrutura por cláusula (1–7.31), todos os headers com descrição, Anexos A–L. Destacadas as novidades do C11 vs C99: atomics, threads, Unicode (uchar.h), _Alignas/_Alignof, _Generic, _Noreturn, _Static_assert, anonymous structs/unions.

## [2026-05-26] ingest | doc_c_oficial (35 arquivos do cppreference.com)

Lidas e indexadas todas as 35 fontes da pasta `raw/doc_c_oficial/`. Cobertura: núcleo da linguagem (declarações, expressões, statements, funções, preprocessador, inicialização), tipos, I/O, strings, memória dinâmica, matemática, concorrência, algoritmos e especificações técnicas. Index atualizado com resumo de cada fonte.

## [2026-05-26] init | Wiki de Linguagem C criada

Estrutura inicial criada: diretórios `raw/`, `wiki/`, arquivos `index.md`, `log.md`, `CLAUDE.md`.
