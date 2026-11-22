#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "mapa.h"
#include "acao_avanca.h"
#include "acao_item.h"
#include "acao_monstro.h"
#include "acao_volta.h"
#include "acao_ouro.h"
#include "acao_vazia.h"
#include "acao_armadilha.h"
#include "acao_teleporte.h"

void Lecelulasmapa(Mapa *m)
{
    char com[50];

    scanf(" %*[^\n]");
    while (1)
    {
        scanf(" %s", com);
        if (strcmp("VAZIA", com) == 0)
        {
            insereCelulaMapa(m, leVazia(), executaVazia, ImprimeVazia, desalocaVazia);
        }
        else if (strcmp("AVANCA", com) == 0)
        {
            insereCelulaMapa(m, leAvanca(), executaAvanca, ImprimeAvanca, desalocaAvanca);
        }
        else if (strcmp("ITEM", com) == 0)
        {
            insereCelulaMapa(m, leItem(), executaItem, ImprimeItem, desalocaItem);
        }
        else if (strcmp("VOLTA", com) == 0)
        {
            insereCelulaMapa(m, leVolta(), executaVolta, ImprimeVolta, desalocaVolta);
        }
        else if (strcmp("MONSTRO", com) == 0)
        {
            insereCelulaMapa(m, leMonstro(), executaMonstro, imprimeMonstro, desalocaMonstro);
        }
        else if (strcmp("OURO", com) == 0)
        {
            insereCelulaMapa(m, leOuro(), executaOuro, ImprimeOuro, desalocaOuro);
        }
        else if (strcmp("ARMADILHA", com) == 0)
        {
            insereCelulaMapa(m, leArmadilha(), executaArmadilha, ImprimeArmadilha, desalocaArmadilha);
        }
        else if (strcmp("TELEPORTE", com) == 0)
        {
            insereCelulaMapa(m, leTeleporte(), executaTeleporte, ImprimeTeleporte, desalocaTeleporte);
        }

        else if (strcmp("FIM", com) == 0)
        {

            scanf(" %*[^\n]");
            break;
        }
    }
}