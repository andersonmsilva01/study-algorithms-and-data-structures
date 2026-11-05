/*
04. Encontrar o maior e o menor valor de um vetor
Tipo: Vetor

Enunciado:
Leia 12 números inteiros e informe o maior e o menor valor do vetor.
*/

#include <stdio.h>
#define tam 12

int main(){

    int v[tam];
    int max = v[0], min = v[0];

    printf("\n--leitura values--\n");
        for(int i = 0; i < tam; i++){
            printf("v[%d]: ", i);
            scanf("%d", &v[i]);
        }

    printf("\n--maior e menor--\n");
        for(int i = 0; i < tam; i++){
            if(max < v[i]){
                max = v[i];
            }
             if(min > v[i]){
                min = v[i];
            }
        }

    printf("maior: %d\n"
        "menor: %d\n", max, min);

    return 0;
}


/*
CORREÇÃO: PARCIALMENTE CORRETO.

14-15: > **Undefined Behavior:** v é um vetor local sem inicialização.
Ao executar int max = v[0], min = v[0] antes da leitura, você usa um valor
indeterminado, causando comportamento indefinido. O programa pode até
compilar, mas não há garantia de resultado correto. Declare max e min e
atribua v[0] a ambos somente depois de preencher o vetor.

17-21: O laço lê corretamente os 12 elementos, respeitando os índices de
0 a 11. Não há acesso fora dos limites nesse percurso.

24-31: As comparações e as atribuições para atualizar o maior e o menor
estão corretas depois que max e min forem inicializados com um valor lido.
Com ambos iniciados por v[0], a busca pode começar pelo índice 1, pois o
primeiro elemento já foi considerado. Começar por 0 também funcionaria.
Não use zero como valor inicial arbitrário: isso falharia, por exemplo,
para o maior em um vetor só de negativos ou o menor em um só de positivos.

33-34: A impressão usa os valores e os formatos corretos para dois inteiros.

Geral: O problema é a leitura antes da inicialização, e não um erro de
sintaxe. Não foi identificado acesso fora dos limites na tentativa.

Geral: Revisão por leitura do fonte e comparação com o enunciado, sem
compilar nem executar os binários existentes. As versões abaixo pressupõem
leituras válidas e valores dentro dos limites dos tipos usados. As variáveis
declaradas no for exigem C99 ou posterior; essa forma não é válida em C89.
Referências: lista5_vetor_matriz.pdf (Parte 1) e a explicação de nível 4.

Geral: Código correto e completo:

#include <stdio.h>
#define tam 12

int main(void) {
    int v[tam];
    int max, min;

    printf("\n--preencha o vetor--\n");
    for (int i = 0; i < tam; i++) {
        printf("v[%d]: ", i);
        scanf("%d", &v[i]);
    }

    max = v[0];
    min = v[0];
    for (int i = 1; i < tam; i++) {
        if (v[i] > max) {
            max = v[i];
        }
        if (v[i] < min) {
            min = v[i];
        }
    }

    printf("\n--maior e menor--\n");
    printf("maior: %d\nmenor: %d\n", max, min);

    return 0;
}
*/
