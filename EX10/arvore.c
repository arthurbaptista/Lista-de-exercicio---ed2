#include <stdio.h>
#include <stdlib.h>
#include "arvore.h"

NoG* criarNo(int valor) {
    NoG *n = (NoG*) malloc(sizeof(NoG));
    if (!n) return NULL;
    n->valor = valor;
    n->primeiroFilho = NULL;
    n->proxIrmao = NULL;
    return n;
}

NoG* inserirFilho(NoG *pai, int valor) {
    if (!pai) return NULL;
    NoG *n = criarNo(valor);
    if (!n) return NULL;
    n->proxIrmao = pai->primeiroFilho;
    pai->primeiroFilho = n;
    return n;
}

NoG* inserirIrmao(NoG *no, int valor) {
    if (!no) return NULL;
    NoG *n = criarNo(valor);
    if (!n) return NULL;
    n->proxIrmao = no->proxIrmao;
    no->proxIrmao = n;
    return n;
}

void exibirProfundidade(const NoG *raiz, int nivel) {
    if (!raiz) return;
    for (int i=0;i<nivel;i++) printf("  ");
    printf("%d\n", raiz->valor);
    for (const NoG *f = raiz->primeiroFilho; f; f = f->proxIrmao) {
        exibirProfundidade(f, nivel+1);
    }
}

void liberarArvore(NoG *raiz) {
    if (!raiz) return;
    NoG *f = raiz->primeiroFilho;
    while (f) {
        NoG *prox = f->proxIrmao;
        liberarArvore(f);
        f = prox;
    }
    free(raiz);
}
