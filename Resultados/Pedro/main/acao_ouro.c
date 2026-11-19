#include <stdio.h>
#include <stdlib.h>
#include "acao_ouro.h"

struct Ouro
{
    int qtd;
};

Ouro *criaOuro(int qtd)
{
    Ouro *o = (Ouro *)calloc(1, sizeof(Ouro));

    o->qtd = qtd;

    return o;
}
Ouro *leOuro()
{
    int qtd;
    scanf("%d", &qtd);

    return criaOuro(qtd);
}
int executaOuro(void *dado, Jogador *j)
{
    Ouro *ouro = (Ouro *)dado;
    adicionaOuroJogador(j, ouro->qtd);
    return 0;
}
void ImprimeOuro(void *dado)
{
    Ouro *ouro = (Ouro *)dado;
    printf("OURO %d", ouro->qtd);
}
void desalocaOuro(void *dado)
{
    Ouro *ouro = (Ouro *)dado;
    free(ouro);
}