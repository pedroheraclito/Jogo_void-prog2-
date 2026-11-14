#ifndef _ACAO_OURO_H_
#define _ACAO_OURO_H_

typedef struct Ouro Ouro;

Ouro *criaOuro(int qtd);
Ouro *leOuro();
void ImprimeOuro(void *dado);
void desalocaOuro(void *dado);


#endif