#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include "terminal.h"

#ifdef _WIN32
#include <conio.h>
#include <windows.h>

void terminal_iniciar(void) {
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursor;
    GetConsoleCursorInfo(h, &cursor);
    cursor.bVisible = FALSE;                 /* esconde o cursor */
    SetConsoleCursorInfo(h, &cursor);
    system("cls");
}

void terminal_restaurar(void) {
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursor;
    GetConsoleCursorInfo(h, &cursor);
    cursor.bVisible = TRUE;
    SetConsoleCursorInfo(h, &cursor);
}

char terminal_ler_tecla(void) { return _kbhit() ? (char)_getch() : 0; }
void terminal_esperar(int ms) { Sleep(ms); }

/* Volta o cursor para o canto superior esquerdo (evita piscar como o "cls") */
void terminal_limpar(void) {
    COORD origem = { 0, 0 };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), origem);
}

#else
#include <time.h>
#include <unistd.h>
#include <termios.h>

static struct termios config_original;

void terminal_iniciar(void) {
    struct termios nova;
    tcgetattr(STDIN_FILENO, &config_original);
    nova = config_original;
    nova.c_lflag &= ~(ICANON | ECHO);
    nova.c_cc[VMIN] = 0;    /* read() nao bloqueia */
    nova.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSANOW, &nova);
    printf("\033[2J\033[?25l");              /* limpa tudo e esconde cursor */
}

void terminal_restaurar(void) {
    tcsetattr(STDIN_FILENO, TCSANOW, &config_original);
    printf("\033[?25h");
}

char terminal_ler_tecla(void) {
    char c = 0;
    return (read(STDIN_FILENO, &c, 1) == 1) ? c : 0;
}

void terminal_esperar(int ms) {
    struct timespec ts = { ms / 1000, (ms % 1000) * 1000000L };
    nanosleep(&ts, NULL);
}

void terminal_limpar(void) { printf("\033[H"); }
#endif
