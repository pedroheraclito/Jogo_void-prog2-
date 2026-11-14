#include <stdio.h>
#include <stdlib.h>
#include "acao_volta.h"

struct Volta
{
    int n;
};

Volta *criaVolta(int n)
{
    Volta *v = (Volta *)calloc(1, sizeof(Volta));

    v->n = n;

    return v;
}
Volta *leVolta()
{
    int n;
    scanf("%d", &n);

    return criaVolta(n);
}
int executaVolta(void *dado, Jogador *j)
{
    Volta *v = (Volta *)dado;
    int posfinal = obtemPosicaoJogador(j) - v->n;
    if (posfinal < 0)
    {
        posfinal = 0;
    }
    definePosicaoJogador(j, posfinal);
    return 0;
}
void ImprimeVolta(void *dado){
    Volta *v = (Volta *)dado;
    printf("VOLTA %d",v->n);
}
void desalocaVolta(void *dado){
    Volta *v = (Volta *)dado;
    free(v);
}
