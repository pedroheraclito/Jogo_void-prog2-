#include <stdio.h>
#include <stdlib.h>
#include "acao_armadilha.h"

struct Armadilha
{
    int dano;
};

Armadilha *criaArmadilha(int dano)
{
    Armadilha *a = (Armadilha *)calloc(1, sizeof(Armadilha));
    a->dano = dano;

    return a;
}
Armadilha *leArmadilha()
{
    int dano;
    scanf("%d", &dano);
    return criaArmadilha(dano);
}
int executaArmadilha(void *dado, Jogador *j)
{
    Armadilha *a = (Armadilha *)dado;
    int ouro = obtemOuroJogador(j);
    if (a->dano > ouro)
    {
        adicionaOuroJogador(j, -ouro);
    }
    else
    {
        adicionaOuroJogador(j, -a->dano);
    }
    return 0;
}
void ImprimeArmadilha(void *dado){
    Armadilha *a = (Armadilha *)dado;
     printf("ARMADILHA %d", a->dano);
}
void desalocaArmadilha(void *dado){
    Armadilha *a = (Armadilha *)dado;
    free(a);
}