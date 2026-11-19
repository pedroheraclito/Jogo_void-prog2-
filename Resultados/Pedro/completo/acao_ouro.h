#ifndef _ACAO_OURO_H_
#define _ACAO_OURO_H_
#include "jogador.h"
typedef struct Ouro Ouro;

Ouro *criaOuro(int qtd);
Ouro *leOuro();
int executaOuro(void *dado,Jogador *j);
void ImprimeOuro(void *dado);
void desalocaOuro(void *dado);


#endif