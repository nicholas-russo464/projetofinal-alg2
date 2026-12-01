#ifndef JOGO_H
#define JOGO_H

#include "tabuleiro.h"
#include "cobra.h"

/* Estruturas aninhadas: Jogo contém Tabuleiro, Cobra e Posicao. */
typedef struct {
    Tabuleiro tabuleiro;
    Cobra cobra;
    Posicao comida;
    int pontos;
    int ativo;
} Jogo;

int  iniciar_jogo(Jogo *j, int linhas, int colunas);
void liberar_jogo(Jogo *j);
void gerar_comida(Jogo *j);
void renderizar_jogo(Jogo *j);
void atualizar_jogo(Jogo *j, char tecla);   /* TODO: um passo do jogo */
void executar_partida(Jogo *j);             /* TODO: laco principal   */

#endif
