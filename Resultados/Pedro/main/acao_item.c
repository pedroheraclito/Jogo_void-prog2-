#include <stdio.h>
#include <stdlib.h>
#include "acao_item.h"
#include <string.h>
struct Item
{
    char nome[100];
    int preco;
    int bonus;
};

Item *criaItem(char *nome, int preco, int bonus)
{
    Item *i = (Item *)calloc(1, sizeof(Item));

    strcpy(i->nome, nome);
    i->preco = preco;
    i->bonus = bonus;

    return i;
}
Item *leItem()
{
    char nome[100];
    int preco;
    int bonus;
    scanf(" %s %d %d", nome, &preco,&bonus);

    return criaItem(nome, preco, bonus);
}
int executaItem(void *dado, Jogador *j)
{
    Item *it = (Item *)dado;
    if (obtemOuroJogador(j) >= it->preco)
    {
        adicionaForcaJogador(j, it->bonus);
        adicionaOuroJogador(j, -it->preco);
    }
    return 0;
}
void ImprimeItem(void *dado)
{
    Item *it = (Item *)dado;
    printf("ITEM %s (P:%d F:+%d)", it->nome, it->preco, it->bonus);
}
void desalocaItem(void *dado)
{
    Item *it = (Item *)dado;
    free(it);
}