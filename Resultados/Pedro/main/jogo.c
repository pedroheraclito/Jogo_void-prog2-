#include <stdio.h>
#include <stdlib.h>
#include "mapa.h"
#include "jogador.h"
#include "jogo.h"
#include "dado.h"
struct Jogo
{
    Mapa *mapa;
    Jogador **jogadores;
    int qtdjogadores;
    int vezdajogada;
    Jogador *vencedor;
};
Jogo *CriaJogo(Mapa *m)
{
    Jogo *j = (Jogo *)calloc(1, sizeof(Jogo));
    j->mapa = m;
    j->qtdjogadores = 0;
    j->jogadores = (Jogador **)calloc(1, sizeof(Jogador *));
    j->vezdajogada = 0;
    j->vencedor = NULL;

    return j;
}
void atuanacasa(Jogo *g, Jogador *j, int destino,int executaAcao)
{
    if (destino >= obtemPosicaoFimMapa(g->mapa) && g->vencedor==NULL)
    {
        g->vencedor = g->jogadores[g->vezdajogada];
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
            retiraJogadorMapa(g->mapa, j); //PARA QUE ELE NAO CONFLITE COM ELE MESMo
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

    int destino = obtemPosicaoJogador(g->jogadores[g->vezdajogada]) + RolaDado();
    atuanacasa(g, j, destino,1);
    incrementaJogadasJogador(j);

    // 3. destino chegou ao Fim?  -> limita, move, registra vencedor, return
    // 4. a casa de destino tem ocupante?  -> disputa (quem perde recua)
    // 5. move o jogador, executa a ação, trata o valor que ela devolveu
}
void leJogadorJogo(Jogo *g)
{
    g->jogadores = realloc(g->jogadores, (g->qtdjogadores + 1) * sizeof(Jogador *));
    Jogador *j = leJogador();
    int cont = 0;
    for (int i = 0; i < g->qtdjogadores; i++)
    {
        if (comparaNomeJogador(obtemNomeJogador(g->jogadores[i]), obtemNomeJogador(j)))
        {
            cont = 1;
            break;
        }
    }
    if (cont == 0)
    {
        g->jogadores[g->qtdjogadores] = j;
        g->qtdjogadores++;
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
        jogada(g, g->jogadores[g->vezdajogada]);
        if (g->vezdajogada == g->qtdjogadores - 1)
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
    printf("- Jogadores: %d\n", g->qtdjogadores);
    int totaljogadas = 0, totaldispustas = 0, totalmonstros = 0;
    for (int i = 0; i < g->qtdjogadores; i++)
    {
        totaljogadas += obtemJogadasJogador(g->jogadores[i]);
        totaldispustas += obtemDisputasVencidasJogador(g->jogadores[i]);
        totalmonstros += obtemMonstrosDerrotadosJogador(g->jogadores[i]);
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
    for (int i = 0; i < g->qtdjogadores; i++)
    {
        printRelatorioJogador(g->jogadores[i]);
    }
    printf("===============================\n");
}
void imprimeRankingJogo(Jogo *g) // RANKING
{
    printf("=========== RANKING ===========\n");
    Jogador **jogadorcpy = (Jogador **)calloc(g->qtdjogadores, sizeof(Jogador *));
    for (int i = 0; i < g->qtdjogadores; i++)
    {
        jogadorcpy[i] = g->jogadores[i];
    }
    qsort(jogadorcpy, g->qtdjogadores, sizeof(Jogador *), comparaOrdJogador);
    for (int i = 0; i < g->qtdjogadores; i++)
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
    for (int i = 0; i < g->qtdjogadores; i++)
    {
        if (cont  && obtemPosicaoJogador(g->jogadores[i]) == 0 )
        {
            printf(", %s", obtemNomeJogador(g->jogadores[i]));
        }
        if (obtemPosicaoJogador(g->jogadores[i]) == 0 && cont == 0)
        {
            printf(" <- %s", obtemNomeJogador(g->jogadores[i]));
            cont = 1;
        }
    }
    printf("\n");
    imprimeCelulasMapa(g->mapa);
    printf("[FIM]");
    for (int i = 0; i < g->qtdjogadores; i++)
    {
        if (obtemPosicaoJogador(g->jogadores[i]) == obtemPosicaoFimMapa(g->mapa) && cont2 == 0)
        {
            printf(" <- %s", obtemNomeJogador(g->jogadores[i]));
            cont2 = 1;
        }
    }
    printf("\n");
    printf("-------------------------------\n");
    for (int i = 0; i < g->qtdjogadores; i++)
    {
        printEstadoJogador(g->jogadores[i]);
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

    for (int i = 0; i < g->qtdjogadores; i++)
    {
        desalocaJogador(g->jogadores[i]);
    }
    free(g->jogadores);
    free(g);
}