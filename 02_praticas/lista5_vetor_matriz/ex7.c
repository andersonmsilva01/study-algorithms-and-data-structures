/*
07. Somar os elementos de um vetor
Tipo: Vetor

Enunciado:
Faça um programa que leia 10 números inteiros e calcule a soma de todos os
elementos do vetor.
*/

#include <stdio.h>
#define tam 10

int main(){

    int v[tam];
    int soma = 0;

    printf("\n--preencha o vetor--\n");
    for(int i = 0; i < tam; i++){
        printf("v[%d]: ", i);
        scanf("%d", &v[i]);
    
    soma += v[i];
    }

    printf("\nsoma do vetor: %d\n", soma);

    return 0;
}


/*
CORREÇÃO: CORRETO.

15-23: O acumulador soma começa em zero. O laço lê 10 inteiros e soma cada
v[i] depois da leitura, respeitando os índices de 0 a 9. A acumulação pode
ficar dentro do laço de leitura; não é obrigatório criar outro laço.

26: O arquivo atual já imprime a soma com %d e termina com uma quebra de
linha. Dez valores iguais a 1 devem produzir "soma do vetor: 10".

Geral: As execuções interrompidas com Ctrl+C terminaram antes da conclusão
da leitura. Já a execução que recebeu os dez valores 1 não mostra a soma
no trecho enviado, embora a versão atual do fonte a imprima. Uma possível
causa é um executável de uma versão anterior. Conferir o fonte não comprova
que o binário existente foi gerado a partir dele.

23: > **Undefined Behavior:** Como soma é int, uma soma que ultrapasse o
intervalo representável por int causa estouro de inteiro com sinal e
comportamento indefinido. Para este exercício, considere valores cuja soma
acumulada caiba em int; os dez números 1 estão dentro desse intervalo.

Geral: A tentativa atende ao enunciado para os valores usuais do exercício.
Não foram identificados erros de compilação ou acessos fora dos limites na
lógica revisada. Nenhuma alteração lógica é necessária para o teste enviado.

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
    int soma = 0;

    printf("\n--preencha o vetor--\n");
    for (int i = 0; i < tam; i++) {
        printf("v[%d]: ", i);
        scanf("%d", &v[i]);
        soma += v[i];
    }

    printf("\nsoma do vetor: %d\n", soma);

    return 0;
}
*/
