#include <stdio.h>
#include <stdlib.h>
#include "tabuleiro.h"

int criar_tabuleiro(Tabuleiro *t, int linhas, int colunas) {
    t->linhas = linhas;
    t->colunas = colunas;
    t->celulas = malloc(linhas * sizeof(char *));
    if (t->celulas == NULL) {
        fprintf(stderr, "Erro: falha ao alocar memoria para o tabuleiro.\n");
        return 0;
    }
    for (int i = 0; i < linhas; i++) {
        t->celulas[i] = malloc(colunas * sizeof(char));
        if (t->celulas[i] == NULL) {
            fprintf(stderr, "Erro: falha ao alocar memoria para o tabuleiro.\n");
            for (int k = 0; k < i; k++) free(t->celulas[k]);
            free(t->celulas);
            t->celulas = NULL;
            return 0;
        }
    }
    limpar_tabuleiro(t);
    return 1;
}

void liberar_tabuleiro(Tabuleiro *t) {
    if (t->celulas == NULL) return;
    for (int i = 0; i < t->linhas; i++) free(t->celulas[i]);
    free(t->celulas);
    t->celulas = NULL;
}

void limpar_tabuleiro(Tabuleiro *t) {
    for (int i = 0; i < t->linhas; i++) {
        for (int j = 0; j < t->colunas; j++) {
            int borda = (i == 0 || j == 0 || i == t->linhas - 1 || j == t->colunas - 1);
            t->celulas[i][j] = borda ? '#' : ' ';
        }
    }
}

void desenhar_tabuleiro(const Tabuleiro *t) {
    for (int i = 0; i < t->linhas; i++) {
        for (int j = 0; j < t->colunas; j++) putchar(t->celulas[i][j]);
        putchar('\n');
    }
}
