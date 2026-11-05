/*
01. Ler e exibir um vetor
Tipo: Vetor

Enunciado:
Faça um programa que leia 10 números inteiros e armazene-os em um vetor. Em seguida, exiba todos os valores digitados.
*/

#include <stdio.h>
#define tam 10

int main(){

    int v[tam];

        printf("\npreencha o vetor\n");
        for(int i = 0; i < tam; i++){
            printf("v[%d]: ", i);
            scanf("%d", &v[i]);    
        }

        printf("\nvalores do vetor\n");
        for(int i = 0; i < tam; i++){
            printf("v[%d]: %d\n", i, v[i]);
        }


    return 0;
}


/*
CORREÇÃO: PARCIALMENTE CORRETO.

9-14: Você incluiu a biblioteca de entrada e saída e declarou corretamente um
vetor de 10 inteiros usando a constante tam.

16-20: A ideia de preencher o vetor com um laço está correta. Na leitura,
scanf("%d", &v[i]) usa corretamente o endereço do elemento que receberá o valor.

17: A condição i < v está incorreta: v representa o endereço do primeiro
elemento nessa expressão, não a quantidade de posições. Comparar um inteiro
com um ponteiro usando < viola as regras da linguagem e exige diagnóstico do
compilador, que pode rejeitar o programa ou emitir um aviso e aceitá-lo como
extensão. Use i < tam para percorrer somente os índices de 0 a 9.

17-19: > **Undefined Behavior:** Se o compilador aceitar a comparação inválida
e o laço alcançar i igual a 10, a leitura tentará gravar em v[10], fora dos
limites do vetor. Esse acesso causa comportamento indefinido e pode corromper
a memória. Corrigir o limite do laço evita esse acesso.

22: O segundo laço repete a comparação inválida entre inteiro e ponteiro.
Também deve usar i < tam para exibir exatamente os 10 elementos.

23-25: > **Undefined Behavior:** Cada %d do printf espera um valor int, mas
&i e &v[i] são endereços do tipo int *. Passar esses ponteiros para %d causa
comportamento indefinido. Para mostrar o índice e o valor, use i e v[i], sem &.
O & é necessário no scanf para indicar onde gravar, mas não nessa impressão.
Se o laço ultrapassar o índice 9, também haverá acesso fora dos limites ao
ler v[i] depois de corrigir os argumentos do printf.

23-25: O título "valores do vetor" está dentro do laço e será repetido para
cada elemento. Coloque-o antes do segundo laço para exibi-lo uma única vez.

Geral: A estrutura de separar leitura e exibição está adequada ao enunciado.
A versão abaixo considera a entrada dos 10 inteiros válidos solicitados e
usa apenas recursos estudados até a lista de vetores. As declarações de i no
for exigem C99 ou posterior; não são válidas em C89. Revisão por leitura do
código, sem executar o compilador.

Geral: Código correto e completo:

#include <stdio.h>
#define tam 10

int main(void) {
    int v[tam];

    printf("\npreencha o vetor\n");
    for (int i = 0; i < tam; i++) {
        printf("v[%d]: ", i);
        scanf("%d", &v[i]);
    }

    printf("\nvalores do vetor\n");
    for (int i = 0; i < tam; i++) {
        printf("v[%d]: %d\n", i, v[i]);
    }

    return 0;
}
*/


/*
CORREÇÃO: CORRETO.

Geral: Esta revisão avalia a tentativa atual das linhas 9-29. O comentário
anterior foi preservado como histórico e se refere à tentativa anterior;
os problemas que ele apontava já foram corrigidos no código atual.

10-19: O vetor possui 10 elementos e o laço lê exatamente os índices de 0 a 9.
O scanf recebe corretamente o endereço de cada elemento.

22-25: O título aparece uma única vez, e o segundo laço mostra os índices e
os valores com argumentos int correspondentes aos dois especificadores %d.

Geral: A tentativa atual atende ao enunciado. Não foram identificados erros
de compilação, acessos fora dos limites ou comportamento indefinido na
lógica revisada, considerando a entrada dos inteiros solicitados.

Geral: Revisão por leitura do fonte e comparação com o enunciado, sem
compilar nem executar os binários existentes. As versões abaixo pressupõem
leituras válidas e valores dentro dos limites dos tipos usados. As variáveis
declaradas no for exigem C99 ou posterior; essa forma não é válida em C89.
Referências: lista5_vetor_matriz.pdf (Parte 1) e a explicação de nível 4.

Geral: Código correto e completo:

#include <stdio.h>
#define tam 10

int main(void) {
    int v[tam];

    printf("\npreencha o vetor\n");
    for (int i = 0; i < tam; i++) {
        printf("v[%d]: ", i);
        scanf("%d", &v[i]);
    }

    printf("\nvalores do vetor\n");
    for (int i = 0; i < tam; i++) {
        printf("v[%d]: %d\n", i, v[i]);
    }

    return 0;
}
*/
