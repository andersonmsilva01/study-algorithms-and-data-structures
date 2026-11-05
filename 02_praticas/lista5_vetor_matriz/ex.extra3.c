/*
Extra 03. Encontrar o maior valor de um vetor
Tipo: Vetor | Exercício extra

Enunciado:
Elabore um algoritmo que leia um vetor A de 30 números inteiros e imprima o
maior valor.
*/

#include <stdio.h>
#define tam 30

int main(){


    int A[tam];
    int maior = 0;


    for(int i = 0 ; i < tam; i++){
        printf("q[%d]: `", i);
        scanf("%d", &A[i]);


        if (A[i] > maior){
            maior = A[i];
        }

    }

    printf("maior: %d\n", maior);


    return 0;
}
