#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "jogo.h"
#include "ranking.h"
#include "partida.h"

#define LINHAS 15
#define COLUNAS 30

/* Intervalo entre passos (ms): menor = mais rapido */
#define INTERVALO_FACIL   200
#define INTERVALO_MEDIO   150
#define INTERVALO_DIFICIL 100

/* Le uma linha e converte para inteiro: -1 se invalida, 0 se acabou a entrada. */
static int ler_opcao(void) {
    char linha[16];
    int valor;
    if (fgets(linha, sizeof(linha), stdin) == NULL) return 0;
    if (sscanf(linha, "%d", &valor) != 1) return -1;
    return valor;
}

static int escolher_intervalo(void) {
    printf("\nDificuldade:\n1 - Facil\n2 - Medio\n3 - Dificil\nEscolha: ");
    switch (ler_opcao()) {
        case 1:  return INTERVALO_FACIL;
        case 3:  return INTERVALO_DIFICIL;
        default: return INTERVALO_MEDIO;   /* 2 ou entrada invalida */
    }
}

static void ler_nome(char *destino, int tamanho) {
    printf("Digite seu nome: ");
    if (fgets(destino, tamanho, stdin) == NULL) destino[0] = '\0';
    destino[strcspn(destino, "\n")] = '\0';
    if (destino[0] == '\0') strcpy(destino, "Anonimo");
}

static void registrar_pontuacao(Jogador **ranking, int *qtd, int pontos) {
    Jogador novo;
    novo.pontos = pontos;
    ler_nome(novo.nome, MAX_NOME);
    *ranking = inserir_no_ranking(*ranking, qtd, novo);
    salvar_ranking(ARQUIVO_RANKING, *ranking, *qtd);
}

static void novo_jogo(Jogador **ranking, int *qtd) {
    Jogo jogo;
    if (!iniciar_jogo(&jogo, LINHAS, COLUNAS, escolher_intervalo())) return;

    if (executar_partida(&jogo) && jogo.pontos > 0)
        registrar_pontuacao(ranking, qtd, jogo.pontos);
    liberar_jogo(&jogo);
}

static void continuar_jogo(Jogador **ranking, int *qtd) {
    Jogo jogo;
    if (!carregar_partida(ARQUIVO_PARTIDA, &jogo)) return;

    printf("Partida carregada (pontos: %d, nivel %d). Pressione Enter para continuar...",
           jogo.pontos, jogo.nivel);
    ler_opcao();

    if (executar_partida(&jogo)) {          /* terminou: o salvamento deixa de valer */
        remove(ARQUIVO_PARTIDA);
        if (jogo.pontos > 0) registrar_pontuacao(ranking, qtd, jogo.pontos);
    }
    liberar_jogo(&jogo);
}

int main(void) {
    int opcao;
    int qtd = 0;
    Jogador *ranking = carregar_ranking(ARQUIVO_RANKING, &qtd);

    srand((unsigned)time(NULL));

    do {
        printf("\n=== SNAKE ===\n1 - Novo jogo\n2 - Continuar jogo\n3 - Ranking\n0 - Sair\nEscolha: ");
        opcao = ler_opcao();

        switch (opcao) {
            case 1: novo_jogo(&ranking, &qtd); break;
            case 2: continuar_jogo(&ranking, &qtd); break;
            case 3: exibir_ranking(ranking, qtd); break;
            case 0: printf("Ate mais!\n"); break;
            default: printf("Opcao invalida.\n");
        }
    } while (opcao != 0);

    free(ranking);
    return 0;
}
