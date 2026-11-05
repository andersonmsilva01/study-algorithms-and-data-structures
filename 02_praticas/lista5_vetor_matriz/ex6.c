/*
06. Exibir um vetor na ordem inversa
Tipo: Vetor

Enunciado:
Leia um vetor com 20 posições e mostre os elementos na ordem inversa.
*/

#include <stdio.h>
#define tam 20

int main(){

    int v[tam];

    printf("--preencha o vetor--\n");
        for(int i = 0; i < tam; i++){
            scanf("%d", &v[i]);
        }
    
    printf("\n--invertendo o vetor--\n");
        for(int i = 19; i <= 0; i--){
            printf("v[%d]: %d \n", i, v[i]);
        }


    return 0;
}


/*
CORREÇÃO: PARCIALMENTE CORRETO.

14-19: O vetor tem 20 posições e o primeiro laço lê corretamente todos os
valores nos índices de 0 a 19.

22: O índice começa em 19, mas a condição i <= 0 já é falsa na primeira
verificação. Por isso, o corpo do laço nunca executa e nenhum valor aparece
após o título, exatamente como na saída enviada. Use i >= 0 para percorrer
19, 18, ..., 0, decrementando i em cada repetição. Usar tam - 1 no início
mantém o laço coerente com o tamanho declarado.

23: A impressão do índice e do valor está correta. Depois de ajustar a
condição, ela mostrará os 20 elementos na ordem inversa. O enunciado pede
somente exibir nessa ordem; não é necessário trocar elementos no vetor.

Geral: Para os valores enviados, a saída começa por v[19]: 21 e termina
por v[0]: 1. Não foram identificados erros de compilação, acessos fora dos
limites ou comportamento indefinido na lógica da tentativa com entradas
válidas; o erro é a condição que impede a execução do segundo laço.

Geral: Revisão por leitura do fonte e comparação com o enunciado, sem
compilar nem executar os binários existentes. As versões abaixo pressupõem
leituras válidas e valores dentro dos limites dos tipos usados. As variáveis
declaradas no for exigem C99 ou posterior; essa forma não é válida em C89.
Referências: lista5_vetor_matriz.pdf (Parte 1) e a explicação de nível 4.

Geral: Código correto e completo:

#include <stdio.h>
#define tam 20

int main(void) {
    int v[tam];

    printf("--preencha o vetor--\n");
    for (int i = 0; i < tam; i++) {
        scanf("%d", &v[i]);
    }

    printf("\n--vetor na ordem inversa--\n");
    for (int i = tam - 1; i >= 0; i--) {
        printf("v[%d]: %d\n", i, v[i]);
    }

    return 0;
}
*/
