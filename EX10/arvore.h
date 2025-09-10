#ifndef ARVORE_H
#define ARVORE_H

typedef struct NoG {
    int valor;
    struct NoG *primeiroFilho;
    struct NoG *proxIrmao;
} NoG;

NoG* criarNo(int valor);
NoG* inserirFilho(NoG *pai, int valor);
NoG* inserirIrmao(NoG *no, int valor);
void exibirProfundidade(const NoG *raiz, int nivel);
void liberarArvore(NoG *raiz);

#endif
