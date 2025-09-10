#include <stdio.h>
#include <string.h>

#define MAX_ITENS 100

char lista[MAX_ITENS][50];
int total_itens = 0;

void adicionar_item() {
    if (total_itens >= MAX_ITENS) {
        printf("Lista cheia!\n");
        return;
    }
    printf("Digite o item: ");
    scanf(" %[^\n]", lista[total_itens]);
    total_itens++;
}

void mostrar_lista() {
    printf("Itens:\n");
    for (int i = 0; i < total_itens; i++) {
        printf("%s\n", lista[i]);
    }
}

void limpar_lista() {
    total_itens = 0;
    printf("Lista limpa!\n");
}

int main() {
    int opcao;
    do {
        printf("\n1 - Adicionar item\n2 - Mostrar lista\n3 - Limpar lista\n0 - Sair\nEscolha: ");
        scanf("%d", &opcao);
        switch (opcao) {
            case 1: adicionar_item(); break;
            case 2: mostrar_lista(); break;
            case 3: limpar_lista(); break;
            case 0: printf("Saindo...\n"); break;
            default: printf("Opção inválida!\n");
        }
    } while (opcao != 0);
    return 0;
}