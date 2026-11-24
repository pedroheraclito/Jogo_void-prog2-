#include <stdio.h>
#include <stdlib.h>
#include "mapa.h"
#include "jogador.h"
#include "jogo.h"
#include "dado.h"
#include "acao_avanca.h"
#include "acao_item.h"
#include "acao_monstro.h"
#include "acao_volta.h"
#include "acao_ouro.h"
#include "acao_vazia.h"
#include "lemapa.h"
#include <string.h>

void Looprincipal(Jogo *g);
int main()
{
    Mapa *m = criaMapa();
    Lecelulasmapa(m);
    Jogo *g = CriaJogo(m);
    Looprincipal(g);
    desalocaJogo(g);
    desalocaMapa(m);
    return 0;
}

void Looprincipal(Jogo *g)
{
    int n;
    char tipo[50];
    while (1)
    {
        scanf(" %s\n", tipo);
        if (strcmp("J", tipo) == 0)
        {
            leJogadorJogo(g);
        }

        else if (strcmp("ROLAGEM", tipo) == 0)
        {
            scanf("%d", &n);
            RolagemJogo(g, n);
        }

        else if (strcmp("F", tipo) == 0)
        {
            break;
        }
        else if (strcmp("E", tipo) == 0)
        {
            scanf(" %s\n", tipo);
            if (strcmp("ESTADO", tipo) == 0)
            {
                imprimeEstadoJogo(g);
            }
            else if (strcmp("RELATORIO", tipo) == 0)
            {
                imprimeRelatorioJogo(g);
            }
            else if (strcmp("RANKING", tipo) == 0)
            {
                imprimeRankingJogo(g);
            }
        }
    }
}