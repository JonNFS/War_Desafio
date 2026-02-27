#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/*
    Struct Territorio
    Representa um território do jogo contendo:
    - nome: nome do território
    - cor: cor do exército que controla
    - tropas: quantidade de tropas presentes
*/
typedef struct {
    char nome[30];
    char cor[10];
    int tropas;
} Territorio;


/* ========================= FUNÇÕES ========================= */

/* Função para cadastrar territórios dinamicamente */
void cadastrarTerritorios(Territorio* mapa, int quantidade) {
    for (int i = 0; i < quantidade; i++) {
        printf("\n=== Cadastro do Territorio %d ===\n", i + 1);

        printf("Nome: ");
        scanf("%29s", mapa[i].nome);

        printf("Cor do exercito: ");
        scanf("%9s", mapa[i].cor);

        printf("Quantidade de tropas: ");
        scanf("%d", &mapa[i].tropas);
    }
}


/* Função para exibir territórios */
void exibirTerritorios(Territorio* mapa, int quantidade) {
    printf("\n===== MAPA ATUAL =====\n");
    for (int i = 0; i < quantidade; i++) {
        printf("[%d] %s | Cor: %s | Tropas: %d\n",
               i, mapa[i].nome, mapa[i].cor, mapa[i].tropas);
    }
}


/*
    Função de ataque
    Recebe ponteiros para atacante e defensor
    Simula dado (1 a 6) para cada lado
*/
void atacar(Territorio* atacante, Territorio* defensor) {

    if (atacante->tropas <= 1) {
        printf("\nAtaque invalido! O atacante precisa ter mais de 1 tropa.\n");
        return;
    }

    int dadoAtacante = rand() % 6 + 1;
    int dadoDefensor = rand() % 6 + 1;

    printf("\n=== BATALHA ===\n");
    printf("Atacante (%s) rolou: %d\n", atacante->nome, dadoAtacante);
    printf("Defensor (%s) rolou: %d\n", defensor->nome, dadoDefensor);

    if (dadoAtacante > dadoDefensor) {
        printf("O atacante venceu!\n");

        int tropasTransferidas = atacante->tropas / 2;

        if (tropasTransferidas < 1)
            tropasTransferidas = 1;

        defensor->tropas = tropasTransferidas;
        strcpy(defensor->cor, atacante->cor);

        atacante->tropas -= tropasTransferidas;

    } else {
        printf("O defensor resistiu! O atacante perdeu 1 tropa.\n");
        atacante->tropas -= 1;
    }
}


/* Função para liberar memória */
void liberarMemoria(Territorio* mapa) {
    free(mapa);
}


/* ========================= FUNÇÃO PRINCIPAL ========================= */

int main() {

    srand(time(NULL)); // inicializa aleatoriedade

    int quantidade;

    printf("Quantos territorios deseja cadastrar? ");
    scanf("%d", &quantidade);

    if (quantidade <= 1) {
        printf("Quantidade invalida.\n");
        return 1;
    }

    // Alocação dinâmica com calloc
    Territorio* mapa = (Territorio*) calloc(quantidade, sizeof(Territorio));

    if (mapa == NULL) {
        printf("Erro ao alocar memoria.\n");
        return 1;
    }

    cadastrarTerritorios(mapa, quantidade);

    int atacanteIndex, defensorIndex;
    char continuar;

    do {
        exibirTerritorios(mapa, quantidade);

        printf("\nEscolha o indice do territorio atacante: ");
        scanf("%d", &atacanteIndex);

        printf("Escolha o indice do territorio defensor: ");
        scanf("%d", &defensorIndex);

        if (atacanteIndex < 0 || atacanteIndex >= quantidade ||
            defensorIndex < 0 || defensorIndex >= quantidade) {

            printf("Indices invalidos!\n");
            continue;
        }

        if (strcmp(mapa[atacanteIndex].cor, mapa[defensorIndex].cor) == 0) {
            printf("Nao e permitido atacar territorio da mesma cor!\n");
            continue;
        }

        atacar(&mapa[atacanteIndex], &mapa[defensorIndex]);

        exibirTerritorios(mapa, quantidade);

        printf("\nDeseja realizar outro ataque? (s/n): ");
        scanf(" %c", &continuar);

    } while (continuar == 's' || continuar == 'S');

    liberarMemoria(mapa);

    printf("\nMemoria liberada. Encerrando programa.\n");

    return 0;
}