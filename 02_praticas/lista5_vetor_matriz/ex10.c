/*
10. Contar as ocorrências de um número no vetor
Tipo: Vetor

Enunciado:
Leia um vetor com 10 números inteiros e informe quantas vezes um número
específico aparece no vetor.
*/

#include <stdio.h>
#define tam 10

int main(){

    int v[tam];
    int rep;
    int count = 0;

    printf("--preeencha o vetor--\n");
        for(int i = 0; i < tam; i++){
            scanf("%d", &v[i]);
        }
    printf("\n--digite um numero: --\n");
    scanf("%d", &rep);

    printf("\n--verificação de repetição--\n");
        for(int i = 0; i < tam; i++){
           
            if(i == rep){
            count+= 1;
            }
    }
    printf("\no %d repete %d vezes\n", rep, count);




    return 0;
}
