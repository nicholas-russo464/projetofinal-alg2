#ifndef RANKING_H
#define RANKING_H

#define MAX_NOME 30
#define MAX_RANKING 10
#define ARQUIVO_RANKING "ranking.dat"

typedef struct {
    char nome[MAX_NOME];
    int pontos;
} Jogador;

/* Retorna vetor alocado dinamicamente (quem chama faz free) ou NULL. */
Jogador *carregar_ranking(const char *arquivo, int *quantidade);
int      salvar_ranking(const char *arquivo, const Jogador *lista, int quantidade);
Jogador *inserir_no_ranking(Jogador *lista, int *quantidade, Jogador novo);
void     exibir_ranking(const Jogador *lista, int quantidade);

#endif
