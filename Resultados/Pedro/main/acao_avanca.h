

#ifndef _ACAO_Avanca_H_
#define _ACAO_Avanca_H_
#include "jogador.h"
typedef struct Avanca Avanca;

Avanca *criaAvanca(int n);
Avanca *leAvanca();
int executaAvanca(void *dado,Jogador *j);
void ImprimeAvanca(void *dado);
void desalocaAvanca(void *dado);


#endif