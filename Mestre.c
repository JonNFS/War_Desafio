#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* ===================== STRUCT ===================== */

typedef struct {
    char nome[30];
    char cor[10];
    int tropas;
} Territorio;


/* ===================== FUNÇÕES ===================== */

/* Cadastra territórios dinamicamente */
void cadastrarTerritorios(Territorio* mapa, int tamanho) {
    for (int i = 0; i < tamanho; i++) {
        printf("\n=== Cadastro Territorio %d ===\n", i + 1);

        printf("Nome: ");
        scanf("%29s", mapa[i].nome);

        printf("Cor: ");
        scanf("%9s", mapa[i].cor);

        printf("Tropas: ");
        scanf("%d", &mapa[i].tropas);
    }
}

/* Exibe mapa */
void exibirMapa(Territorio* mapa, int tamanho) {
    printf("\n===== MAPA =====\n");
    for (int i = 0; i < tamanho; i++) {
        printf("[%d] %s | Cor: %s | Tropas: %d\n",
               i, mapa[i].nome, mapa[i].cor, mapa[i].tropas);
    }
}

/* Sorteia missão e copia para destino (passagem por referência) */
void atribuirMissao(char* destino, char* missoes[], int totalMissoes) {
    int indice = rand() % totalMissoes;
    strcpy(destino, missoes[indice]);
}

/* Exibe missão (passagem por valor) */
void exibirMissao(char* missao) {
    printf("\n>>> SUA MISSAO: %s\n\n", missao);
}

/* Função de ataque */
void atacar(Territorio* atacante, Territorio* defensor) {

    if (atacante->tropas <= 1) {
        printf("Ataque invalido! Tropas insuficientes.\n");
        return;
    }

    int dadoAtacante = rand() % 6 + 1;
    int dadoDefensor = rand() % 6 + 1;

    printf("Atacante rolou %d | Defensor rolou %d\n",
           dadoAtacante, dadoDefensor);

    if (dadoAtacante > dadoDefensor) {
        printf("Atacante venceu!\n");

        int tropasTransferidas = atacante->tropas / 2;
        if (tropasTransferidas < 1)
            tropasTransferidas = 1;

        defensor->tropas = tropasTransferidas;
        strcpy(defensor->cor, atacante->cor);
        atacante->tropas -= tropasTransferidas;

    } else {
        printf("Defensor venceu! Atacante perde 1 tropa.\n");
        atacante->tropas -= 1;
    }
}

/* Verifica missão (lógica simplificada) */
int verificarMissao(char* missao, Territorio* mapa, int tamanho) {

    /* Missão 1: Conquistar 3 territórios */
    if (strstr(missao, "3 territorios") != NULL) {
        int contador = 0;
        for (int i = 0; i < tamanho; i++) {
            if (mapa[i].tropas > 0)
                contador++;
        }
        if (contador >= 3)
            return 1;
    }

    /* Missão 2: Eliminar cor Vermelha */
    if (strstr(missao, "Vermelha") != NULL) {
        for (int i = 0; i < tamanho; i++) {
            if (strcmp(mapa[i].cor, "Vermelha") == 0)
                return 0;
        }
        return 1;
    }

    /* Missão 3: Ter 20 tropas no total */
    if (strstr(missao, "20 tropas") != NULL) {
        int total = 0;
        for (int i = 0; i < tamanho; i++) {
            total += mapa[i].tropas;
        }
        if (total >= 20)
            return 1;
    }

    return 0;
}

/* Libera memória */
void liberarMemoria(Territorio* mapa, char* missao1, char* missao2) {
    free(mapa);
    free(missao1);
    free(missao2);
}


/* ===================== MAIN ===================== */

int main() {

    srand(time(NULL));

    int quantidade;
    printf("Quantos territorios? ");
    scanf("%d", &quantidade);

    if (quantidade < 2) {
        printf("Numero invalido.\n");
        return 1;
    }

    /* Alocação dinâmica do mapa */
    Territorio* mapa = (Territorio*) calloc(quantidade, sizeof(Territorio));

    if (mapa == NULL) {
        printf("Erro de memoria.\n");
        return 1;
    }

    cadastrarTerritorios(mapa, quantidade);

    /* Vetor de missões */
    char* missoes[] = {
        "Conquistar 3 territorios",
        "Eliminar todas as tropas da cor Vermelha",
        "Acumular 20 tropas no total",
        "Dominar metade dos territorios",
        "Eliminar a cor Azul"
    };

    int totalMissoes = 5;

    /* Alocação dinâmica das missões dos jogadores */
    char* missaoJogador1 = (char*) malloc(100);
    char* missaoJogador2 = (char*) malloc(100);

    atribuirMissao(missaoJogador1, missoes, totalMissoes);
    atribuirMissao(missaoJogador2, missoes, totalMissoes);

    printf("\n=== JOGADOR 1 ===");
    exibirMissao(missaoJogador1);

    printf("=== JOGADOR 2 ===");
    exibirMissao(missaoJogador2);

    int atacante, defensor;
    int vencedor = 0;

    while (!vencedor) {

        exibirMapa(mapa, quantidade);

        printf("\nIndice atacante: ");
        scanf("%d", &atacante);

        printf("Indice defensor: ");
        scanf("%d", &defensor);

        if (atacante < 0 || atacante >= quantidade ||
            defensor < 0 || defensor >= quantidade) {
            printf("Indices invalidos!\n");
            continue;
        }

        if (strcmp(mapa[atacante].cor, mapa[defensor].cor) == 0) {
            printf("Nao pode atacar mesma cor!\n");
            continue;
        }

        atacar(&mapa[atacante], &mapa[defensor]);

        /* Verificação silenciosa */
        if (verificarMissao(missaoJogador1, mapa, quantidade)) {
            printf("\n*** JOGADOR 1 CUMPRIU A MISSAO E VENCEU! ***\n");
            vencedor = 1;
        }

        if (verificarMissao(missaoJogador2, mapa, quantidade)) {
            printf("\n*** JOGADOR 2 CUMPRIU A MISSAO E VENCEU! ***\n");
            vencedor = 1;
        }
    }

    liberarMemoria(mapa, missaoJogador1, missaoJogador2);

    return 0;
}