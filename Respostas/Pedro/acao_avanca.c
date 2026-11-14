#include <stdio.h>
#include <stdlib.h>
#include "acao_avanca.h"

struct Avanca{
    int n;
};

Avanca *criaAvanca(int n){
    Avanca *a=(Avanca*)calloc(1,sizeof(Avanca));

    a->n=n;

    return a;
}
Avanca *leAvanca(){
    int n;
    scanf("%d",&n);


    return criaAvanca(n);
}
int executaAvanca(void *dado,Jogador *j){
    Avanca *a=(Avanca*)dado;
    int posfinal=obtemPosicaoJogador(j)+a->n;
    definePosicaoJogador(j,posfinal);
    return 0;
}
void ImprimeAvanca(void *dado){
    Avanca *a=(Avanca*)dado;
    printf("AVANCA %d",a->n);
}
void desalocaAvanca(void *dado){
    Avanca *a=(Avanca*)dado;
    free(a);
}