/*
08. Substituir os números negativos por zero
Tipo: Vetor

Enunciado:
Leia um vetor com 15 elementos e substitua todos os números negativos por zero.
*/

#include <stdio.h>
#define tam 15

int main(){

    int v[tam];

printf("\n--preencha o vetor--\n");
    for(int i = 0; i < tam; i++){
    printf("v[%d]: ", i);
    scanf("%d", &v[i]);

    if(v[i] < 0){
    v[i] = 0;
}
}

printf("\n--negativos substituidos--\n");
    for(int i = 0; i < tam; i++){
    printf("v[%d]: %d\n", i, v[i]);
    }

    return 0;
}
