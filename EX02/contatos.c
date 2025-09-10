#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contatos.h"

void inserirContato(Contato **lista, const char nome[], const char telefone[], const char email[]) {
    Contato *novo = (Contato*) malloc(sizeof(Contato));
    if (!novo) return;
    strncpy(novo->nome, nome, sizeof(novo->nome)-1); novo->nome[sizeof(novo->nome)-1] = '\0';
    strncpy(novo->telefone, telefone, sizeof(novo->telefone)-1); novo->telefone[sizeof(novo->telefone)-1] = '\0';
    strncpy(novo->email, email, sizeof(novo->email)-1); novo->email[sizeof(novo->email)-1] = '\0';
    novo->prox = *lista;
    *lista = novo;
}

Contato* buscarContato(Contato *lista, const char nome[]) {
    for (Contato *c = lista; c; c = c->prox) {
        if (strcmp(c->nome, nome) == 0) return c;
    }
    return NULL;
}

void removerContato(Contato **lista, const char nome[]) {
    Contato *atual = *lista, *ant = NULL;
    while (atual && strcmp(atual->nome, nome) != 0) {
        ant = atual; atual = atual->prox;
    }
    if (atual) {
        if (ant) ant->prox = atual->prox;
        else *lista = atual->prox;
        free(atual);
    }
}

void exibirContatos(const Contato *lista) {
    for (const Contato *c = lista; c; c = c->prox) {
        printf("Nome: %s | Tel: %s | Email: %s\n", c->nome, c->telefone, c->email);
    }
}

void limparContatos(Contato **lista) {
    Contato *c = *lista;
    while (c) {
        Contato *tmp = c->prox;
        free(c);
        c = tmp;
    }
    *lista = NULL;
}
