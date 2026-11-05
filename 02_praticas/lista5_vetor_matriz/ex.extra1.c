/*
Extra 01. Encontrar o menor e o maior elemento de um vetor
Tipo: Vetor | Exercício extra

Enunciado:
Elabore um programa que encontre o menor e o maior elemento de um vetor com 20
elementos.
*/

#include <stdio.h>

int main(){

int v[20] = {1, 5,123,123,645,452,323,23534,534,423,4234,23,43,5345,34,53,4234,234,24,36};

int maior = v[0];
int menor = v[0];

for(int i = 0; i < 20; i++){
    if(v[i] > maior){
        maior = v[i];
    }

    if(v[i] < menor){
        menor = v[i];
    }
}

printf("maior: %d, menor: %d\n", maior, menor);

    return 0;
}
