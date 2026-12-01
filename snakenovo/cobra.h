#ifndef COBRA_H
#define COBRA_H

typedef struct {
    int x;   /* coluna */
    int y;   /* linha  */
} Posicao;

typedef enum { CIMA, BAIXO, ESQUERDA, DIREITA } Direcao;

/* Cobra: corpo[0] é a cabeça. O vetor cresce com realloc. */
typedef struct {
    Posicao *corpo;
    int tamanho;
    int capacidade;
    Direcao direcao;
} Cobra;

int     criar_cobra(Cobra *c, Posicao inicio);
void    liberar_cobra(Cobra *c);
Posicao proxima_cabeca(const Cobra *c);
int     mover_cobra(Cobra *c, int crescer);   /* 1 ok, 0 falha de memoria */
int     cobra_ocupa(const Cobra *c, Posicao p);
void    encurtar_cobra(Cobra *c, int quantidade);   /* nunca fica com menos de 1 */

#endif
