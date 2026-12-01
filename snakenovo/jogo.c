#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include "jogo.h"
#include "terminal.h"
#include "partida.h"

#define PONTOS_NORMAL        10
#define PONTOS_BONUS         30
#define PENALIDADE_VENENO    10
#define ENCURTAR_VENENO      2
#define DURACAO_ESPECIAL     40   /* passos que a comida especial fica no mapa */
#define CHANCE_ESPECIAL      30   /* % de aparecer ao comer a comida normal    */
#define PONTOS_POR_NIVEL     50
#define REDUCAO_POR_NIVEL_MS 10
#define INTERVALO_MINIMO_MS  50

static int mesma_posicao(Posicao a, Posicao b) {
    return a.x == b.x && a.y == b.y;
}

/* Quantas celulas internas do tabuleiro nao estao ocupadas pela cobra. */
static int celulas_livres(const Jogo *j) {
    return (j->tabuleiro.linhas - 2) * (j->tabuleiro.colunas - 2) - j->cobra.tamanho;
}

/* Sorteia uma celula interna que nao tenha cobra nem outra comida. */
static Posicao sortear_posicao_livre(const Jogo *j) {
    Posicao p;
    do {
        p.x = 1 + rand() % (j->tabuleiro.colunas - 2);
        p.y = 1 + rand() % (j->tabuleiro.linhas - 2);
    } while (cobra_ocupa(&j->cobra, p) ||
             mesma_posicao(p, j->comida.pos) ||
             (j->tempo_especial > 0 && mesma_posicao(p, j->especial.pos)));
    return p;
}

int iniciar_jogo(Jogo *j, int linhas, int colunas, int intervalo_base) {
    if (!criar_tabuleiro(&j->tabuleiro, linhas, colunas)) return 0;

    Posicao centro = { colunas / 2, linhas / 2 };
    if (!criar_cobra(&j->cobra, centro)) {
        liberar_tabuleiro(&j->tabuleiro);
        return 0;
    }
    j->pontos = 0;
    j->ativo = 1;
    j->nivel = 1;
    j->intervalo_base = intervalo_base;
    j->intervalo_ms = intervalo_base;
    j->tempo_especial = 0;
    j->especial.pos.x = j->especial.pos.y = 0;
    j->especial.tipo = COMIDA_BONUS;
    j->comida.pos.x = j->comida.pos.y = 0;   /* borda: nunca e sorteada */
    j->comida.tipo = COMIDA_NORMAL;
    gerar_comida(j);
    return 1;
}

void liberar_jogo(Jogo *j) {
    liberar_cobra(&j->cobra);
    liberar_tabuleiro(&j->tabuleiro);
}

void gerar_comida(Jogo *j) {
    int livres = celulas_livres(j);
    if (livres < 1) {                 /* tabuleiro cheio: jogador venceu */
        j->ativo = 0;
        return;
    }
    if (livres < 2) j->tempo_especial = 0;   /* sem espaco para as duas comidas */
    j->comida.pos = sortear_posicao_livre(j);
    j->comida.tipo = COMIDA_NORMAL;
}

void gerar_especial(Jogo *j) {
    if (j->tempo_especial > 0 || celulas_livres(j) < 2) return;
    j->especial.pos = sortear_posicao_livre(j);
    j->especial.tipo = (rand() % 2) ? COMIDA_BONUS : COMIDA_VENENO;
    j->tempo_especial = DURACAO_ESPECIAL;
}

/* A cada PONTOS_POR_NIVEL pontos sobe um nivel e o jogo fica mais rapido. */
void atualizar_nivel(Jogo *j) {
    j->nivel = 1 + j->pontos / PONTOS_POR_NIVEL;
    int ms = j->intervalo_base - (j->nivel - 1) * REDUCAO_POR_NIVEL_MS;
    j->intervalo_ms = (ms < INTERVALO_MINIMO_MS) ? INTERVALO_MINIMO_MS : ms;
}

void renderizar_jogo(Jogo *j) {
    limpar_tabuleiro(&j->tabuleiro);
    for (int i = 0; i < j->cobra.tamanho; i++) {
        Posicao p = j->cobra.corpo[i];
        j->tabuleiro.celulas[p.y][p.x] = (i == 0) ? 'O' : 'o';
    }
    j->tabuleiro.celulas[j->comida.pos.y][j->comida.pos.x] = '*';
    if (j->tempo_especial > 0) {
        char simbolo = (j->especial.tipo == COMIDA_BONUS) ? '$' : '%';
        j->tabuleiro.celulas[j->especial.pos.y][j->especial.pos.x] = simbolo;
    }

    terminal_limpar();
    printf("Pontos: %-5d Nivel: %-2d  (W A S D mover, P salvar, Q sair)      \n", j->pontos, j->nivel);
    printf("*: +%d   $: +%d   %%: veneno (-%d pts, encurta)      \n",
           PONTOS_NORMAL, PONTOS_BONUS, PENALIDADE_VENENO);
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

    int comeu_normal = mesma_posicao(prox, j->comida.pos);
    int comeu_especial = j->tempo_especial > 0 && mesma_posicao(prox, j->especial.pos);
    int bonus = comeu_especial && j->especial.tipo == COMIDA_BONUS;
    int veneno = comeu_especial && j->especial.tipo == COMIDA_VENENO;

    if (veneno) encurtar_cobra(&j->cobra, ENCURTAR_VENENO);

    if (!mover_cobra(&j->cobra, comeu_normal || bonus)) {   /* falha de memoria */
        j->ativo = 0;
        return;
    }

    if (comeu_normal) j->pontos += PONTOS_NORMAL;
    if (bonus)        j->pontos += PONTOS_BONUS;
    if (veneno) {
        j->pontos -= PENALIDADE_VENENO;
        if (j->pontos < 0) j->pontos = 0;
    }

    /* a comida especial some ao ser comida ou quando o tempo acaba */
    if (comeu_especial) j->tempo_especial = 0;
    else if (j->tempo_especial > 0) j->tempo_especial--;

    if (comeu_normal) {
        gerar_comida(j);
        if (j->ativo && (rand() % 100) < CHANCE_ESPECIAL) gerar_especial(j);
    }
    atualizar_nivel(j);
}

int executar_partida(Jogo *j) {
    int salvou = 0;

    terminal_iniciar();
    while (j->ativo) {
        char tecla = 0, lida;
        while ((lida = terminal_ler_tecla()) != 0) tecla = lida;  /* ultima tecla */

        if (tolower((unsigned char)tecla) == 'p' && salvar_partida(ARQUIVO_PARTIDA, j)) {
            salvou = 1;
            break;
        }

        atualizar_jogo(j, tecla);
        if (j->ativo) renderizar_jogo(j);
        terminal_esperar(j->intervalo_ms);
    }
    terminal_restaurar();

    if (salvou)
        printf("\n\nPartida salva! Escolha 'Continuar jogo' no menu para retomar.\n");
    else
        printf("\n\nFim de jogo! Pontuacao final: %d (nivel %d)\n", j->pontos, j->nivel);
    return !salvou;
}
