#ifndef JOGO_H
#define JOGO_H

#include "tabuleiro.h"
#include "cobra.h"

typedef enum { COMIDA_NORMAL, COMIDA_BONUS, COMIDA_VENENO } TipoComida;

typedef struct {
    Posicao pos;
    TipoComida tipo;
} Comida;

/* Estruturas aninhadas: Jogo contém Tabuleiro, Cobra e Comida (que contém Posicao). */
typedef struct {
    Tabuleiro tabuleiro;
    Cobra cobra;
    Comida comida;          /* comida normal: sempre presente              */
    Comida especial;        /* bonus ou veneno: aparece e some com o tempo */
    int tempo_especial;     /* passos restantes; 0 = nao ha comida especial */
    int pontos;
    int nivel;
    int intervalo_base;     /* velocidade inicial escolhida (ms por passo)  */
    int intervalo_ms;       /* velocidade atual, diminui a cada nivel       */
    int ativo;
} Jogo;

int  iniciar_jogo(Jogo *j, int linhas, int colunas, int intervalo_base);
void liberar_jogo(Jogo *j);
void gerar_comida(Jogo *j);
void gerar_especial(Jogo *j);
void atualizar_nivel(Jogo *j);
void renderizar_jogo(Jogo *j);
void atualizar_jogo(Jogo *j, char tecla);   /* um passo do jogo */
int  executar_partida(Jogo *j);   /* laco principal: 1 = partida terminou, 0 = foi salva */

#endif
