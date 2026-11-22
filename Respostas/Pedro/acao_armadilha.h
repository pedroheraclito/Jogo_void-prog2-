#ifndef _ACAO_Armadilha_H_
#define _ACAO_Armadilha_H_
#include "jogador.h"
typedef struct Armadilha Armadilha;

Armadilha *criaArmadilha(int dano);
Armadilha *leArmadilha();
int executaArmadilha(void *dado,Jogador *j);
void ImprimeArmadilha(void *dado);
void desalocaArmadilha(void *dado);


#endif