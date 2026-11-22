#include <stdio.h>
#include <stdlib.h>
#include "acao_teleporte.h"

struct Teleporte
{
    int casa;
};
Teleporte *criaTeleporte(int casa)
{
    Teleporte *t = (Teleporte *)calloc(1, sizeof(Teleporte));
    t->casa = casa;
    return t;
}
Teleporte *leTeleporte()
{
    int casa;
    scanf("%d", &casa);
    return criaTeleporte(casa);
}
int executaTeleporte(void *dado, Jogador *j)
{
    Teleporte *t = (Teleporte *)dado;

    return t->casa - obtemPosicaoJogador(j);
}
void ImprimeTeleporte(void *dado)
{
    Teleporte *t = (Teleporte *)dado;
    printf("TELEPORTE %d", t->casa);
}
void desalocaTeleporte(void *dado)
{
    Teleporte *t = (Teleporte *)dado;
    free(t);
}