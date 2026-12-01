#include <stdio.h>
#include <stdlib.h>
#include "partida.h"

/* Parte do estado que nao tem ponteiros: pode ser gravada de uma vez com fwrite.
   O corpo da cobra (vetor alocado dinamicamente) vai logo depois, separado. */
typedef struct {
    int linhas;
    int colunas;
    int tamanho;
    Direcao direcao;
    Comida comida;
    Comida especial;
    int tempo_especial;
    int pontos;
    int intervalo_base;
} CabecalhoPartida;

static int posicao_valida(Posicao p, int linhas, int colunas) {
    return p.x >= 1 && p.x <= colunas - 2 && p.y >= 1 && p.y <= linhas - 2;
}

/* Confere se os valores lidos fazem sentido antes de alocar memoria com eles. */
static int cabecalho_valido(const CabecalhoPartida *c) {
    if (c->linhas < 5 || c->linhas > 100 || c->colunas < 5 || c->colunas > 200) return 0;
    if (c->tamanho < 1 || c->tamanho > (c->linhas - 2) * (c->colunas - 2)) return 0;
    if ((unsigned)c->direcao > DIREITA) return 0;
    if ((unsigned)c->comida.tipo > COMIDA_VENENO) return 0;
    if ((unsigned)c->especial.tipo > COMIDA_VENENO) return 0;
    if (c->tempo_especial < 0 || c->tempo_especial > 1000) return 0;
    if (c->pontos < 0 || c->intervalo_base < 50 || c->intervalo_base > 1000) return 0;
    if (!posicao_valida(c->comida.pos, c->linhas, c->colunas)) return 0;
    if (c->tempo_especial > 0 && !posicao_valida(c->especial.pos, c->linhas, c->colunas)) return 0;
    return 1;
}

int salvar_partida(const char *arquivo, const Jogo *j) {
    FILE *f = fopen(arquivo, "wb");
    if (f == NULL) {
        fprintf(stderr, "Erro: nao foi possivel criar o arquivo '%s'.\n", arquivo);
        return 0;
    }

    CabecalhoPartida cab;
    cab.linhas = j->tabuleiro.linhas;
    cab.colunas = j->tabuleiro.colunas;
    cab.tamanho = j->cobra.tamanho;
    cab.direcao = j->cobra.direcao;
    cab.comida = j->comida;
    cab.especial = j->especial;
    cab.tempo_especial = j->tempo_especial;
    cab.pontos = j->pontos;
    cab.intervalo_base = j->intervalo_base;

    int ok = fwrite(&cab, sizeof(cab), 1, f) == 1 &&
             fwrite(j->cobra.corpo, sizeof(Posicao), j->cobra.tamanho, f) == (size_t)j->cobra.tamanho;
    if (fclose(f) != 0) ok = 0;
    if (!ok) fprintf(stderr, "Erro: falha ao gravar a partida.\n");
    return ok;
}

int carregar_partida(const char *arquivo, Jogo *j) {
    FILE *f = fopen(arquivo, "rb");
    if (f == NULL) {
        printf("Nenhuma partida salva foi encontrada.\n");
        return 0;
    }

    CabecalhoPartida cab;
    if (fread(&cab, sizeof(cab), 1, f) != 1 || !cabecalho_valido(&cab)) {
        fprintf(stderr, "Erro: arquivo de partida invalido ou corrompido.\n");
        fclose(f);
        return 0;
    }

    Posicao *corpo = malloc(cab.tamanho * sizeof(Posicao));
    if (corpo == NULL) {
        fprintf(stderr, "Erro: falha ao alocar memoria para a cobra.\n");
        fclose(f);
        return 0;
    }
    if (fread(corpo, sizeof(Posicao), cab.tamanho, f) != (size_t)cab.tamanho) {
        fprintf(stderr, "Erro: arquivo de partida incompleto.\n");
        free(corpo);
        fclose(f);
        return 0;
    }
    fclose(f);

    for (int i = 0; i < cab.tamanho; i++) {
        if (!posicao_valida(corpo[i], cab.linhas, cab.colunas)) {
            fprintf(stderr, "Erro: arquivo de partida corrompido.\n");
            free(corpo);
            return 0;
        }
    }

    if (!criar_tabuleiro(&j->tabuleiro, cab.linhas, cab.colunas)) {
        free(corpo);
        return 0;
    }

    j->cobra.corpo = corpo;               /* o vetor lido passa a ser da cobra */
    j->cobra.tamanho = cab.tamanho;
    j->cobra.capacidade = cab.tamanho;
    j->cobra.direcao = cab.direcao;
    j->comida = cab.comida;
    j->especial = cab.especial;
    j->tempo_especial = cab.tempo_especial;
    j->pontos = cab.pontos;
    j->intervalo_base = cab.intervalo_base;
    j->ativo = 1;
    atualizar_nivel(j);                   /* recalcula nivel e velocidade */
    return 1;
}
