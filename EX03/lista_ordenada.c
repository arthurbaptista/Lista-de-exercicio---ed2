#include <stdio.h>
#include <stdlib.h>
#include "lista_ordenada.h"

void inserirOrdenado(NoInt **lista, int valor) {
    NoInt *novo = (NoInt*) malloc(sizeof(NoInt));
    if (!novo) return;
    novo->valor = valor;
    novo->prox = NULL;

    NoInt *atual = *lista, *ant = NULL;
    while (atual && atual->valor < valor) {
        ant = atual; atual = atual->prox;
    }
    if (!ant) { // inserir no início
        novo->prox = *lista;
        *lista = novo;
    } else {
        novo->prox = ant->prox;
        ant->prox = novo;
    }
}

void removerElemento(NoInt **lista, int valor) {
    NoInt *atual = *lista, *ant = NULL;
    while (atual && atual->valor != valor) {
        ant = atual; atual = atual->prox;
    }
    if (atual) {
        if (ant) ant->prox = atual->prox;
        else *lista = atual->prox;
        free(atual);
    }
}

void exibirLista(const NoInt *lista) {
    for (const NoInt *n = lista; n; n = n->prox) {
        printf("%d ", n->valor);
    }
    printf("\n");
}

void limparListaInt(NoInt **lista) {
    NoInt *n = *lista;
    while (n) {
        NoInt *tmp = n->prox;
        free(n);
        n = tmp;
    }
    *lista = NULL;
}
