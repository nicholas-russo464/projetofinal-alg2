#include <stdio.h>
#include <stdlib.h>
#include "ranking.h"

Jogador *carregar_ranking(const char *arquivo, int *quantidade) {
    *quantidade = 0;

    FILE *f = fopen(arquivo, "rb");
    if (f == NULL) return NULL;   /* primeira execucao: arquivo ainda nao existe */

    int n;
    if (fread(&n, sizeof(int), 1, f) != 1 || n <= 0 || n > MAX_RANKING) {
        fprintf(stderr, "Aviso: arquivo de ranking vazio ou corrompido.\n");
        fclose(f);
        return NULL;
    }

    Jogador *lista = malloc(n * sizeof(Jogador));
    if (lista == NULL) {
        fprintf(stderr, "Erro: falha ao alocar memoria para o ranking.\n");
        fclose(f);
        return NULL;
    }
    if (fread(lista, sizeof(Jogador), n, f) != (size_t)n) {
        fprintf(stderr, "Aviso: arquivo de ranking incompleto.\n");
        free(lista);
        fclose(f);
        return NULL;
    }
    fclose(f);
    *quantidade = n;
    return lista;
}

int salvar_ranking(const char *arquivo, const Jogador *lista, int quantidade) {
    FILE *f = fopen(arquivo, "wb");
    if (f == NULL) {
        fprintf(stderr, "Erro: nao foi possivel criar o arquivo '%s'.\n", arquivo);
        return 0;
    }
    int ok = fwrite(&quantidade, sizeof(int), 1, f) == 1 &&
             (quantidade == 0 ||
              fwrite(lista, sizeof(Jogador), quantidade, f) == (size_t)quantidade);
    if (!ok) fprintf(stderr, "Erro: falha ao gravar o ranking.\n");
    fclose(f);
    return ok;
}

Jogador *inserir_no_ranking(Jogador *lista, int *quantidade, Jogador novo) {
    Jogador *tmp = realloc(lista, (*quantidade + 1) * sizeof(Jogador));
    if (tmp == NULL) {
        fprintf(stderr, "Erro: falha ao alocar memoria para o ranking.\n");
        return lista;             /* mantem a lista antiga intacta */
    }
    lista = tmp;

    int i = *quantidade;          /* abre espaco mantendo ordem decrescente */
    while (i > 0 && lista[i - 1].pontos < novo.pontos) {
        lista[i] = lista[i - 1];
        i--;
    }
    lista[i] = novo;
    (*quantidade)++;

    if (*quantidade > MAX_RANKING) *quantidade = MAX_RANKING;   /* so o top 10 */
    return lista;
}

void exibir_ranking(const Jogador *lista, int quantidade) {
    if (quantidade == 0) {
        printf("Ranking vazio: nenhuma partida registrada ainda.\n");
        return;
    }
    printf("=== RANKING (TOP %d) ===\n", MAX_RANKING);
    for (int i = 0; i < quantidade; i++)
        printf("%2d. %-*s %d\n", i + 1, MAX_NOME, lista[i].nome, lista[i].pontos);
}
