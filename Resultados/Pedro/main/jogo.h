#ifndef _JOGO_H
#define _JOGO_H
#include "mapa.h"
typedef struct Jogo Jogo;
Jogo *CriaJogo(Mapa *m);
void leJogadorJogo(Jogo *g);
void RolagemJogo(Jogo *g,int n);
void imprimeRelatorioJogo(Jogo *g);
void imprimeRankingJogo(Jogo *g);
void imprimeEstadoJogo(Jogo *g);
void desalocaJogo(Jogo *g);
void jogada(Jogo *g, Jogador *j);
void atuanacasa(Jogo *g,Jogador *j,int destino,int executaAcao);
#endif