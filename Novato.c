#include <stdio.h>
#include <string.h>

/*
    Definição da struct Territorio
    Agrupa informações relacionadas a um território:
    - nome: nome do território (até 29 caracteres + '\0')
    - cor: cor do exército (até 9 caracteres + '\0')
    - tropas: quantidade de tropas no território
*/
struct Territorio {
    char nome[30];
    char cor[10];
    int tropas;
};

int main() {

    // Vetor para armazenar 5 territórios
    struct Territorio territorios[5];

    printf("=== SISTEMA DE CADASTRO DE TERRITORIOS ===\n\n");

    // Laço para cadastro dos territórios
    for (int i = 0; i < 5; i++) {

        printf("Cadastro do territorio %d\n", i + 1);

        // Entrada do nome do território
        printf("Digite o nome do territorio: ");
        scanf("%29s", territorios[i].nome);

        // Entrada da cor do exército
        printf("Digite a cor do exercito: ");
        scanf("%9s", territorios[i].cor);

        // Entrada da quantidade de tropas
        printf("Digite a quantidade de tropas: ");
        scanf("%d", &territorios[i].tropas);

        printf("\n");
    }

    // Exibição dos dados cadastrados
    printf("\n=== TERRITORIOS CADASTRADOS ===\n\n");

    for (int i = 0; i < 5; i++) {
        printf("Territorio %d\n", i + 1);
        printf("Nome: %s\n", territorios[i].nome);
        printf("Cor do exercito: %s\n", territorios[i].cor);
        printf("Quantidade de tropas: %d\n", territorios[i].tropas);
        printf("-----------------------------\n");
    }

    return 0;
}