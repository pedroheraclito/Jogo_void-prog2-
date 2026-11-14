#ifndef _ACAO_Vazia_H_
#define _ACAO_Vazia_H_
#include "jogador.h"
typedef struct Vazia Vazia;

Vazia *criaVazia();
Vazia *leVazia();
int executaVazia(void *dado,Jogador *j);
void ImprimeVazia(void *dado);
void desalocaVazia(void *dado);


#endif