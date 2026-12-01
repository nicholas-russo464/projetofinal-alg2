#include <stdio.h>
#include <stdlib.h>
#include "cobra.h"

#define CAPACIDADE_INICIAL 8

int criar_cobra(Cobra *c, Posicao inicio) {
    c->corpo = malloc(CAPACIDADE_INICIAL * sizeof(Posicao));
    if (c->corpo == NULL) {
        fprintf(stderr, "Erro: falha ao alocar memoria para a cobra.\n");
        return 0;
    }
    c->capacidade = CAPACIDADE_INICIAL;
    c->tamanho = 1;
    c->corpo[0] = inicio;
    c->direcao = DIREITA;
    return 1;
}

void liberar_cobra(Cobra *c) {
    free(c->corpo);
    c->corpo = NULL;
    c->tamanho = c->capacidade = 0;
}

Posicao proxima_cabeca(const Cobra *c) {
    Posicao p = c->corpo[0];
    switch (c->direcao) {
        case CIMA:     p.y--; break;
        case BAIXO:    p.y++; break;
        case ESQUERDA: p.x--; break;
        case DIREITA:  p.x++; break;
    }
    return p;
}

int mover_cobra(Cobra *c, int crescer) {
    Posicao nova = proxima_cabeca(c);

    if (crescer) {
        if (c->tamanho == c->capacidade) {
            Posicao *tmp = realloc(c->corpo, c->capacidade * 2 * sizeof(Posicao));
            if (tmp == NULL) {
                fprintf(stderr, "Erro: falha ao aumentar a cobra.\n");
                return 0;
            }
            c->corpo = tmp;
            c->capacidade *= 2;
        }
        c->tamanho++;
    }
    for (int i = c->tamanho - 1; i > 0; i--) c->corpo[i] = c->corpo[i - 1];
    c->corpo[0] = nova;
    return 1;
}

int cobra_ocupa(const Cobra *c, Posicao p) {
    for (int i = 0; i < c->tamanho; i++)
        if (c->corpo[i].x == p.x && c->corpo[i].y == p.y) return 1;
    return 0;
}

void encurtar_cobra(Cobra *c, int quantidade) {
    if (c->tamanho - quantidade < 1) c->tamanho = 1;
    else c->tamanho -= quantidade;
}
