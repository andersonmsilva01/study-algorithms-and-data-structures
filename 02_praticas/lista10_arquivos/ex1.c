/*
01. Criar ola.txt
Tipo: Arquivos | Nível 1 - Básico, exercício 01

Enunciado:
Crie um arquivo ola.txt e grave nele a frase Ola, mundo! usando fprintf.
*/

#include <stdio.h>

int main(){

    FILE *arq;

    arq = fopen("ola.txt", "w");
    if(arq == NULL){
        printf("erro!\n");
        
        return 1;
    }
    
    fprintf(arq, "ola mundo!\n");

    fclose(arq);

    return 0;
}
