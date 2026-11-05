/*0
Extra 02. Encontrar o maior elemento e sua posição
Tipo: Vetor | Exercício extra

Enunciado:
Leia um vetor Q de 20 posições, aceitando somente números positivos. Em seguida, escreva o valor do maior elemento de Q e a respectiva posição que ele ocupa no
vetor.
*/

#include <stdio.h>
#define tam 20

int main(){

    int q[tam] = {123,123, 2,213123,123,213,1,1,11,1,12,3,3,4,234,7,2,90,22,9000000};

    int maior = q[0];
    int ind = 0;

    for(int i = 0 ; i < tam; i++){
        if (q[i] > maior){
            maior = q[i];
            ind = q[i];
        }

    }

    printf("maior: %d, índice: q[%d]\n", maior, ind);



    return 0;
}
