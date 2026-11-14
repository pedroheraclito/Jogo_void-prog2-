#ifndef _ACAO_Volta_H_
#define _ACAO_Volta_H_
#include "jogador.h"
typedef struct Volta Volta;

Volta *criaVolta(int n);
Volta *leVolta();
int executaVolta(void *dado,Jogador *j);
void ImprimeVolta(void *dado);
void desalocaVolta(void *dado);


#endif