/*
02. Gravar frase caractere a caractere
Tipo: Arquivos | Nível 1 - Básico, exercício 02

Enunciado:
Peça uma frase ao usuário e grave-a, caractere a caractere, em frase.txt usando
fputc (ou putc).
*/

#include <stdio.h>

int main(){

    FILE *arq;

    arq = fopen("frase.txt", "w");{
        if(!arq){
            printf("erro\n");
            return 1;
        }
    }

    char frase[100];
    printf("digite uma frase: ");
    scanf("%s", &frase);
    
    for(int i = 0; frase[i]!= '\0;'; i++){
        fputc(frase[i], arq);
    }



    return 0;
}
