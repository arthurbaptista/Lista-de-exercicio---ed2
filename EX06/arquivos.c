#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "arquivos.h"

static NoFS* novoNo(const char nome[], TipoNo tipo) {
    NoFS *n = (NoFS*) malloc(sizeof(NoFS));
    if (!n) return NULL;
    strncpy(n->nome, nome, sizeof(n->nome)-1);
    n->nome[sizeof(n->nome)-1] = '\0';
    n->tipo = tipo;
    n->primeiroFilho = NULL;
    n->proximoIrmao = NULL;
    return n;
}

NoFS* criarPasta(NoFS *pai, const char nome[]) {
    NoFS *n = novoNo(nome, TIPO_PASTA);
    if (!pai) return n; // raiz
    // inserir como primeiro filho
    n->proximoIrmao = pai->primeiroFilho;
    pai->primeiroFilho = n;
    return n;
}

NoFS* criarArquivo(NoFS *pai, const char nome[]) {
    NoFS *n = novoNo(nome, TIPO_ARQUIVO);
    if (!pai) return n; // raiz arquivo (incomum, mas permitido)
    n->proximoIrmao = pai->primeiroFilho;
    pai->primeiroFilho = n;
    return n;
}

void listarConteudo(const NoFS *pasta) {
    if (!pasta) return;
    const NoFS *filho = pasta->primeiroFilho;
    while (filho) {
        printf("%s%s\n", filho->nome, filho->tipo==TIPO_PASTA?"/":"");
        filho = filho->proximoIrmao;
    }
}

NoFS* buscarElemento(NoFS *raiz, const char nome[]) {
    if (!raiz) return NULL;
    if (strcmp(raiz->nome, nome) == 0) return raiz;
    for (NoFS *f = raiz->primeiroFilho; f; f = f->proximoIrmao) {
        NoFS *encontrado = buscarElemento(f, nome);
        if (encontrado) return encontrado;
    }
    return NULL;
}

void liberarFS(NoFS *raiz) {
    if (!raiz) return;
    NoFS *f = raiz->primeiroFilho;
    while (f) {
        NoFS *prox = f->proximoIrmao;
        liberarFS(f);
        f = prox;
    }
    free(raiz);
}
