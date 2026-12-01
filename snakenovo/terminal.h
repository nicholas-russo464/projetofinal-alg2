#ifndef TERMINAL_H
#define TERMINAL_H

/* Isola o codigo dependente de sistema (Windows x Linux/macOS). */
void terminal_iniciar(void);       /* modo sem Enter / sem eco */
void terminal_restaurar(void);
char terminal_ler_tecla(void);     /* retorna 0 se nenhuma tecla foi pressionada */
void terminal_esperar(int ms);
void terminal_limpar(void);

#endif
