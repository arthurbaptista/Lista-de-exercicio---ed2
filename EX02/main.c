#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contatos.h"

int main() {
    Contato *lista = NULL;
    int opcao;
    char nome[50], telefone[20], email[50];
    Contato *encontrado;

    do {
        printf("\n=== GERENCIADOR DE CONTATOS ===\n");
        printf("1 - Inserir contato\n");
        printf("2 - Buscar contato\n");
        printf("3 - Remover contato\n");
        printf("4 - Exibir todos os contatos\n");
        printf("0 - Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);
        getchar(); 

        switch (opcao) {
            case 1:
                printf("Nome: ");
                fgets(nome, sizeof(nome), stdin);
                nome[strcspn(nome, "\n")] = 0;

                printf("Telefone: ");
                fgets(telefone, sizeof(telefone), stdin);
                telefone[strcspn(telefone, "\n")] = 0;

                printf("Email: ");
                fgets(email, sizeof(email), stdin);
                email[strcspn(email, "\n")] = 0;

                inserirContato(&lista, nome, telefone, email);
                printf("Contato inserido!\n");
                break;

            case 2:
                printf("Digite o nome para buscar: ");
                fgets(nome, sizeof(nome), stdin);
                nome[strcspn(nome, "\n")] = 0;

                encontrado = buscarContato(lista, nome);
                if (encontrado) {
                    printf("Contato encontrado:\n");
                    printf("Nome: %s | Telefone: %s | Email: %s\n",
                           encontrado->nome, encontrado->telefone, encontrado->email);
                } else {
                    printf("Contato nao encontrado.\n");
                }
                break;

            case 3:
                printf("Digite o nome para remover: ");
                fgets(nome, sizeof(nome), stdin);
                nome[strcspn(nome, "\n")] = 0;

                removerContato(&lista, nome);
                printf("Contato removido (se existia).\n");
                break;

            case 4:
                printf("\nLista de contatos:\n");
                exibirContatos(lista);
                break;

            case 0:
                printf("Saindo...\n");
                break;

            default:
                printf("Opcao invalida!\n");
        }
    } while (opcao != 0);

    return 0;
}
