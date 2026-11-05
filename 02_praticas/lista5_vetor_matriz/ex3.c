/*
03. Calcular a média dos valores de um vetor
Tipo: Vetor

Enunciado:
Crie um programa que leia 15 números reais e calcule a média dos valores
armazenados.
*/

#include <stdio.h>
# define tam 15

int main(){

    float v[tam];
    float soma = 0; float media;

    printf("\n---digite 15 numeros reais---\n");
        for(int i = 0; i < tam; i++){
            printf("v[%d]: ", i);
            scanf("%f", &v[i]);
        }

    printf("\n---média dos valores do vetor---\n");
        for(int i = 0; i < tam; i++){
        media = (soma += i)/tam;           
        }
    printf("v[%d]: %2.f\n", tam,media); 
    
    return 0;
}


/*
CORREÇÃO: PARCIALMENTE CORRETO.

15-22: O vetor de float, a soma inicializada com zero e o scanf com %f estão
adequados à leitura dos 15 números reais.

25-27: soma += i soma os índices de 0 a 14, e não os valores armazenados.
Esses índices sempre somam 105; por isso, o cálculo final resulta em 7,
independentemente dos números digitados. Some v[i] em cada repetição e,
depois que o laço terminar, calcule media = soma / tam uma única vez.
Como soma é float, a divisão já preserva a parte decimal.

28: %2.f é um formato válido, mas significa largura mínima 2 e precisão
zero, arredondando a exibição para nenhuma casa decimal. Para mostrar duas
casas decimais, use %.2f. Isso é um problema de formatação, não um erro de
compilação.

28: O texto v[15] pode ser usado como rótulo do tamanho, mas a média não é
um elemento do vetor. Prefira escrever "Media". O printf atual apenas
imprime tam: não acessa v[15], portanto não há acesso fora dos limites aqui.

Geral: Nos 15 valores enviados anteriormente, a soma é 33,397 e a média é
aproximadamente 2,2264667, exibida como 2.23 com duas casas decimais.
Não foram identificados erros de compilação ou acessos fora dos limites
na tentativa. O erro principal é lógico, na escolha do valor acumulado.

Geral: Revisão por leitura do fonte e comparação com o enunciado, sem
compilar nem executar os binários existentes. As versões abaixo pressupõem
leituras válidas e valores dentro dos limites dos tipos usados. As variáveis
declaradas no for exigem C99 ou posterior; essa forma não é válida em C89.
Referências: lista5_vetor_matriz.pdf (Parte 1) e a explicação de nível 4.

Geral: Código correto e completo:

#include <stdio.h>
#define tam 15

int main(void) {
    float v[tam];
    float soma = 0;
    float media;

    printf("\n---digite 15 numeros reais---\n");
    for (int i = 0; i < tam; i++) {
        printf("v[%d]: ", i);
        scanf("%f", &v[i]);
    }

    for (int i = 0; i < tam; i++) {
        soma += v[i];
    }
    media = soma / tam;

    printf("\n---media dos valores do vetor---\n");
    printf("Media: %.2f\n", media);

    return 0;
}
*/
