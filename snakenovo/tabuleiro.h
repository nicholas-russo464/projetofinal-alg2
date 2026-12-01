#ifndef TABULEIRO_H
#define TABULEIRO_H

/* Tabuleiro: matriz dinâmica de caracteres (linhas x colunas). */
typedef struct {
    int linhas;
    int colunas;
    char **celulas;
} Tabuleiro;

/* Retorna 1 em sucesso, 0 em falha (já exibe mensagem de erro). */
int  criar_tabuleiro(Tabuleiro *t, int linhas, int colunas);
void liberar_tabuleiro(Tabuleiro *t);
void limpar_tabuleiro(Tabuleiro *t);          /* bordas + interior vazio */
void desenhar_tabuleiro(const Tabuleiro *t);

#endif
