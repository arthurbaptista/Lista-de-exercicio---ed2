#include <stdio.h>
#include "arvore.h"

int main(void) {
    NoG *raiz = criarNo(1);
    NoG *a = inserirFilho(raiz, 2);
    inserirIrmao(a, 3);
    inserirFilho(a, 4);
    NoG *b = inserirFilho(raiz, 5);
    inserirFilho(b, 6);

    printf("Exibicao em profundidade:\n");
    exibirProfundidade(raiz, 0);

    liberarArvore(raiz);
    return 0;
}
