#include <stdio.h>
#include <stdlib.h>
#include "mapa.h"
#include "jogador.h"
#include "jogo.h"
#include "dado.h"
#include "vector.h"
struct Jogo
{
    Mapa *mapa;
    Vector *jogadores;
    int vezdajogada;
    Jogador *vencedor;
};
Jogo *CriaJogo(Mapa *m)
{
    Jogo *j = (Jogo *)calloc(1, sizeof(Jogo));
    j->mapa = m;
    j->jogadores = VectorConstruct();
    j->vezdajogada = 0;
    j->vencedor = NULL;

    return j;
}
void atuanacasa(Jogo *g, Jogador *j, int destino, int executaAcao)
{
    if (destino >= obtemPosicaoFimMapa(g->mapa) && g->vencedor == NULL) // Verfica se ja existe vencedor e se o destino esta no fim
    {
        g->vencedor = j;
        moveJogadorMapa(g->mapa, j, obtemPosicaoFimMapa(g->mapa));
        return;
    }
    if (destino < 0)
    {
        destino = 0;
    }
    Jogador *ocupante = obtemOcupanteMapa(g->mapa, destino);
    if (ocupante != NULL)
    {

        if (venceDisputaJogador(j, ocupante))
        {
            moveJogadorMapa(g->mapa, j, destino);
            recuaJogadorMapa(g->mapa, ocupante, destino);
            incrementaDisputasVencidasJogador(j);
        }
        else
        {
            retiraJogadorMapa(g->mapa, j); // PARA QUE ELE NAO CONFLITE COM ELE MESMo
            recuaJogadorMapa(g->mapa, j, destino);
            incrementaDisputasVencidasJogador(ocupante);
            return;
        }
    }
    else
    {
        moveJogadorMapa(g->mapa, j, destino);
    }
    if (executaAcao)
    {
        int r = executaAcaoCelula(obtemCelulaMapa(g->mapa, destino), j);
        if (r == RECUO_CELULA)
        {
            recuaJogadorMapa(g->mapa, j, destino);
        }
        else if (r != 0)
        {
            atuanacasa(g, j, destino + r, 0);
        }
    }
}
void jogada(Jogo *g, Jogador *j)
{
    if (g->vencedor != NULL)
    {
        return;
    }

    int destino = obtemPosicaoJogador(j) + RolaDado();
    atuanacasa(g, j, destino, 1);
    incrementaJogadasJogador(j);
}
void leJogadorJogo(Jogo *g)
{
    Jogador *j = leJogador();
    int cont = 0;
    for (int i = 0; i < VectorSize(g->jogadores); i++)
    {
        if (comparaNomeJogador(VectorGet(g->jogadores, i), obtemNomeJogador(j)))
        {
            cont = 1;
            break;
        }
    }
    if (cont == 0)
    {
        VectorPushBack(g->jogadores, j);
    }
    else
    {
        desalocaJogador(j);
    }
}
void RolagemJogo(Jogo *g, int n)
{

    for (int i = 0; i < n && g->vencedor == NULL; i++)
    {
        jogada(g, VectorGet(g->jogadores, g->vezdajogada));
        if (g->vezdajogada == VectorSize(g->jogadores) - 1)
        {
            g->vezdajogada = 0;
        }
        else
        {
            g->vezdajogada++;
        }
    }
}
void imprimeRelatorioJogo(Jogo *g) // RELATORIO
{
    printf("========= RELATORIO ===========\n");
    printf("- Celulas do mapa: %d\n", obtemQtdCelulasMapa(g->mapa));
    printf("- Jogadores: %d\n", VectorSize(g->jogadores));
    int totaljogadas = 0, totaldispustas = 0, totalmonstros = 0;
    for (int i = 0; i < VectorSize(g->jogadores); i++)
    {
        totaljogadas += obtemJogadasJogador(VectorGet(g->jogadores, i));
        totaldispustas += obtemDisputasVencidasJogador(VectorGet(g->jogadores, i));
        totalmonstros += obtemMonstrosDerrotadosJogador(VectorGet(g->jogadores, i));
    }

    printf("- Jogadas totais: %d\n", totaljogadas);
    printf("- Disputas: %d\n", totaldispustas);
    printf("- Monstros derrotados: %d\n", totalmonstros);
    if (g->vencedor != NULL)
    {
        printf("- Situacao: VENCEDOR %s\n", obtemNomeJogador(g->vencedor));
    }
    else
    {
        printf("- Situacao: EM ANDAMENTO\n");
    }
    printf("-------------------------------\n");
    for (int i = 0; i < VectorSize(g->jogadores); i++)
    {
        printRelatorioJogador(VectorGet(g->jogadores, i));
    }
    printf("===============================\n");
}
void imprimeRankingJogo(Jogo *g) // RANKING
{
    printf("=========== RANKING ===========\n");
    Jogador **jogadorcpy = (Jogador **)calloc(VectorSize(g->jogadores), sizeof(Jogador *));
    for (int i = 0; i < VectorSize(g->jogadores); i++)
    {
        jogadorcpy[i] = VectorGet(g->jogadores, i);
    }
    qsort(jogadorcpy, VectorSize(g->jogadores), sizeof(Jogador *), comparaOrdJogador);
    for (int i = 0; i < VectorSize(g->jogadores); i++)
    {
        printRankingJogador(jogadorcpy[i], i + 1);
    }
    printf("===============================\n");
    free(jogadorcpy);
}

void imprimeEstadoJogo(Jogo *g) // ESTADO
{
    printf("=========== ESTADO ============\n");
    printf("[INICIO]");
    int cont = 0, cont2 = 0;
    for (int i = 0; i < VectorSize(g->jogadores); i++)
    {
        if (cont && obtemPosicaoJogador(VectorGet(g->jogadores, i)) == 0)
        {
            printf(", %s", obtemNomeJogador(VectorGet(g->jogadores, i)));
        }
        if (obtemPosicaoJogador(VectorGet(g->jogadores, i)) == 0 && cont == 0)
        {
            printf(" <- %s", obtemNomeJogador(VectorGet(g->jogadores, i)));
            cont = 1;
        }
    }
    printf("\n");
    imprimeCelulasMapa(g->mapa);
    printf("[FIM]");
    for (int i = 0; i < VectorSize(g->jogadores); i++)
    {
        if (obtemPosicaoJogador(VectorGet(g->jogadores, i)) == obtemPosicaoFimMapa(g->mapa) && cont2 == 0)
        {
            printf(" <- %s", obtemNomeJogador(VectorGet(g->jogadores, i)));
            cont2 = 1;
        }
    }
    printf("\n");
    printf("-------------------------------\n");
    for (int i = 0; i < VectorSize(g->jogadores); i++)
    {
        printEstadoJogador(VectorGet(g->jogadores, i));
    }
    if (g->vencedor != NULL)
    {
        printf("- Situacao: VENCEDOR %s\n", obtemNomeJogador(g->vencedor));
    }
    else
    {
        printf("- Situacao: EM ANDAMENTO\n");
    }
    printf("===============================\n");
}
void desalocaJogo(Jogo *g)
{
    VectorDestroy(g->jogadores, desalocaJogador);
    free(g);
}