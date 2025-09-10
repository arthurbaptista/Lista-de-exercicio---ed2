#ifndef CONTATOS_H
#define CONTATOS_H

typedef struct Contato {
    char nome[60];
    char telefone[25];
    char email[80];
    struct Contato *prox;
} Contato;

void inserirContato(Contato **lista, const char nome[], const char telefone[], const char email[]);
Contato* buscarContato(Contato *lista, const char nome[]);
void removerContato(Contato **lista, const char nome[]);
void exibirContatos(const Contato *lista);
void limparContatos(Contato **lista);

#endif
