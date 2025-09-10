#ifndef LISTA_ORDENADA_H
#define LISTA_ORDENADA_H

typedef struct NoInt {
    int valor;
    struct NoInt *prox;
} NoInt;

void inserirOrdenado(NoInt **lista, int valor);
void removerElemento(NoInt **lista, int valor);
void exibirLista(const NoInt *lista);
void limparListaInt(NoInt **lista);

#endif
