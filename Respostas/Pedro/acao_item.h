#ifndef _ACAO_Item_H_
#define _ACAO_Item_H_
#include "jogador.h"
typedef struct Item Item;

Item *criaItem(char *nome,int preco, int bonus);
Item *leItem();
int executaItem(void *dado,Jogador *j);
void ImprimeItem(void *dado);
void desalocaItem(void *dado);


#endif