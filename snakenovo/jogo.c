#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include "jogo.h"
#include "terminal.h"

#define PONTOS_POR_COMIDA 10
#define INTERVALO_MS 150

int iniciar_jogo(Jogo *j, int linhas, int colunas) {
    if (!criar_tabuleiro(&j->tabuleiro, linhas, colunas)) return 0;

    Posicao centro = { colunas / 2, linhas / 2 };
    if (!criar_cobra(&j->cobra, centro)) {
        liberar_tabuleiro(&j->tabuleiro);
        return 0;
    }
    j->pontos = 0;
    j->ativo = 1;
    gerar_comida(j);
    return 1;
}

void liberar_jogo(Jogo *j) {
    liberar_cobra(&j->cobra);
    liberar_tabuleiro(&j->tabuleiro);
}

void gerar_comida(Jogo *j) {
    int livres = (j->tabuleiro.linhas - 2) * (j->tabuleiro.colunas - 2);
    if (j->cobra.tamanho >= livres) {      /* tabuleiro cheio: jogador venceu */
        j->ativo = 0;
        return;
    }
    Posicao p;
    do {
        p.x = 1 + rand() % (j->tabuleiro.colunas - 2);
        p.y = 1 + rand() % (j->tabuleiro.linhas - 2);
    } while (cobra_ocupa(&j->cobra, p));
    j->comida = p;
}

void renderizar_jogo(Jogo *j) {
    limpar_tabuleiro(&j->tabuleiro);
    for (int i = 0; i < j->cobra.tamanho; i++) {
        Posicao p = j->cobra.corpo[i];
        j->tabuleiro.celulas[p.y][p.x] = (i == 0) ? 'O' : 'o';
    }
    j->tabuleiro.celulas[j->comida.y][j->comida.x] = '*';

    terminal_limpar();
    printf("Pontos: %-6d  (W A S D para mover, Q para sair)\n", j->pontos);
    desenhar_tabuleiro(&j->tabuleiro);
}

/* Troca a direcao, ignorando a inversao de 180 graus. */
static void mudar_direcao(Cobra *c, char tecla) {
    switch (tolower((unsigned char)tecla)) {
        case 'w': if (c->direcao != BAIXO)    c->direcao = CIMA;     break;
        case 's': if (c->direcao != CIMA)     c->direcao = BAIXO;    break;
        case 'a': if (c->direcao != DIREITA)  c->direcao = ESQUERDA; break;
        case 'd': if (c->direcao != ESQUERDA) c->direcao = DIREITA;  break;
    }
}

void atualizar_jogo(Jogo *j, char tecla) {
    if (tolower((unsigned char)tecla) == 'q') {
        j->ativo = 0;
        return;
    }
    mudar_direcao(&j->cobra, tecla);

    Posicao prox = proxima_cabeca(&j->cobra);

    int bateu_parede = prox.x <= 0 || prox.x >= j->tabuleiro.colunas - 1 ||
                       prox.y <= 0 || prox.y >= j->tabuleiro.linhas - 1;
    if (bateu_parede || cobra_ocupa(&j->cobra, prox)) {
        j->ativo = 0;
        return;
    }

    int comeu = (prox.x == j->comida.x && prox.y == j->comida.y);
    if (!mover_cobra(&j->cobra, comeu)) {   /* falha de memoria */
        j->ativo = 0;
        return;
    }
    if (comeu) {
        j->pontos += PONTOS_POR_COMIDA;
        gerar_comida(j);
    }
}

void executar_partida(Jogo *j) {
    terminal_iniciar();
    while (j->ativo) {
        char tecla = 0, lida;
        while ((lida = terminal_ler_tecla()) != 0) tecla = lida;  /* ultima tecla */

        atualizar_jogo(j, tecla);
        if (j->ativo) renderizar_jogo(j);
        terminal_esperar(INTERVALO_MS);
    }
    terminal_restaurar();
    printf("\n\nFim de jogo! Pontuacao final: %d\n", j->pontos);
}
