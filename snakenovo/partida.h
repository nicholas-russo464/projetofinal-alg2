#ifndef PARTIDA_H
#define PARTIDA_H

#include "jogo.h"

#define ARQUIVO_PARTIDA "partida.dat"

/* Grava o estado do jogo em arquivo binario. Retorna 1 em sucesso, 0 em falha. */
int salvar_partida(const char *arquivo, const Jogo *j);

/* Le o arquivo e monta o jogo (aloca tabuleiro e corpo da cobra).
   Retorna 1 em sucesso, 0 em falha. Em sucesso, quem chama deve usar liberar_jogo(). */
int carregar_partida(const char *arquivo, Jogo *j);

#endif
