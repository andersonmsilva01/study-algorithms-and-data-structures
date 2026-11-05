/*
05. Contar os valores positivos de um vetor
Tipo: Vetor

Enunciado:
Faça um programa que leia 10 números inteiros e conte quantos valores são
positivos.
*/

#include <stdio.h>
#define tam 10

int main(){

    int v[tam];
    int pos = 0;

    printf("\npreencha o vetor\n");
    for(int i = 0; i < tam; i++){
        scanf("%d", &v[i]);
    
        if(v[i] > 0){
            pos++;
        }
    }

    printf("\n %d positivos\n", pos);
    



    return 0;
}


/*
CORREÇÃO: CORRETO.

15-20: O vetor possui 10 posições, o contador começa em zero e o laço lê
exatamente os 10 inteiros solicitados.

22-24: O teste v[i] > 0 conta somente positivos, excluindo corretamente
zero e negativos. Incrementar pos dentro desse if está correto.

27: A quantidade de positivos é exibida corretamente e a versão atual
já termina a saída com uma quebra de linha.

Geral: Os resultados enviados conferem: o primeiro conjunto tem 3 positivos;
o conjunto só de negativos tem 0; um negativo seguido de nove números 1
tem 9; o último conjunto, com negativos, zero, 1, 2 e 3, tem 3 positivos.
O comando 1 digitado após o prompt do zsh foi interpretado pelo terminal
como um comando; essa mensagem não indica erro no programa C.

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
#define tam 10

int main(void) {
    int v[tam];
    int pos = 0;

    printf("\npreencha o vetor\n");
    for (int i = 0; i < tam; i++) {
        scanf("%d", &v[i]);
        if (v[i] > 0) {
            pos++;
        }
    }

    printf("\n%d positivos\n", pos);

    return 0;
}
*/
