#ifndef _ACAO_Teleporte_H_
#define _ACAO_Teleporte_H_
#include "jogador.h"
typedef struct Teleporte Teleporte;

Teleporte *criaTeleporte(int casa);
Teleporte *leTeleporte();
int executaTeleporte(void *dado,Jogador *j);
void ImprimeTeleporte(void *dado);
void desalocaTeleporte(void *dado);


#endif