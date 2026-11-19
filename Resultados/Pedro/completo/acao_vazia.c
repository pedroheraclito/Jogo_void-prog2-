#include <stdio.h>
#include <stdlib.h>
#include "acao_vazia.h"

struct Vazia
{
};

Vazia *criaVazia()
{
    Vazia *v = (Vazia *)calloc(1, sizeof(Vazia));

    return v;
}
Vazia *leVazia()
{
    return criaVazia();
}
int executaVazia(void *dado, Jogador *j)
{
    return 0;
}
void ImprimeVazia(void *dado)
{
    printf("VAZIA");
}
void desalocaVazia(void *dado)
{
    Vazia *v = (Vazia *)dado;

    free(v);
}