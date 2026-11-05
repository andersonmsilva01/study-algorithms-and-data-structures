/*
02. Exibir os números pares de um vetor
Tipo: Vetor

Enunciado:
Leia 8 números inteiros e mostre apenas os números pares armazenados no vetor.
*/

#include <stdio.h>
#define tam 8

int main(){

    int v[8];

    printf("\n---preencha o vetor---\n");
    for(int i = 0; i < tam; i++){
        printf("v[%d]: ", i);
        scanf("%d", &v[i]);
    }

    printf("\n---valores pares do vetor---\n");
    for(int i = 0; i < tam; i++){
        if(v[i] % 2 == 0){
            printf("v[%d]: %d\n", i, v[i]);
        }
    }


    return 0;
}


/*
CORREÇÃO: CORRETO.

14-20: O vetor tem 8 posições e a leitura percorre os índices de 0 a 7,
armazenando cada inteiro na posição correta.

23-26: O teste v[i] % 2 == 0 identifica corretamente os números pares,
incluindo zero e pares negativos. Somente esses elementos são exibidos.
Se não houver pares, mostrar apenas o título não viola o enunciado.

10-14: Usar int v[tam] em vez de int v[8] é uma melhoria de manutenção:
assim, a declaração e os limites dos laços usam a mesma constante.
A declaração atual está correta, pois tam também vale 8.

Geral: A tentativa atende ao enunciado. Não foram identificados erros de
compilação, acessos fora dos limites ou comportamento indefinido na lógica
revisada, considerando a entrada dos inteiros solicitados.

Geral: Revisão por leitura do fonte e comparação com o enunciado, sem
compilar nem executar os binários existentes. As versões abaixo pressupõem
leituras válidas e valores dentro dos limites dos tipos usados. As variáveis
declaradas no for exigem C99 ou posterior; essa forma não é válida em C89.
Referências: lista5_vetor_matriz.pdf (Parte 1) e a explicação de nível 4.

Geral: Código correto e completo:

#include <stdio.h>
#define tam 8

int main(void) {
    int v[tam];

    printf("\n---preencha o vetor---\n");
    for (int i = 0; i < tam; i++) {
        printf("v[%d]: ", i);
        scanf("%d", &v[i]);
    }

    printf("\n---valores pares do vetor---\n");
    for (int i = 0; i < tam; i++) {
        if (v[i] % 2 == 0) {
            printf("v[%d]: %d\n", i, v[i]);
        }
    }

    return 0;
}
*/
