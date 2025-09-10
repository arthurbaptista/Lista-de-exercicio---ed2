#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITENS 100

typedef struct {
    char nome[50];
    float preco;
} Item;

Item lista[MAX_ITENS];
int total_itens = 0;

void adicionar_item() {
    if (total_itens >= MAX_ITENS) {
        printf("Lista cheia!\n");
        return;
    }
    printf("Nome do item: ");
    scanf(" %[^\n]", lista[total_itens].nome);
    printf("Preço do item: ");
    scanf("%f", &lista[total_itens].preco);
    total_itens++;
}

void remover_item() {
    char nome[50];
    printf("Digite o nome do item para remover: ");
    scanf(" %[^\n]", nome);
    for (int i = 0; i < total_itens; i++) {
        if (strcmp(lista[i].nome, nome) == 0) {
            for (int j = i; j < total_itens - 1; j++) {
                lista[j] = lista[j + 1];
            }
            total_itens--;
            printf("Item removido!\n");
            return;
        }
    }
    printf("Item não encontrado!\n");
}

void mostrar_lista() {
    printf("Itens na lista:\n");
    for (int i = 0; i < total_itens; i++) {
        printf("%s - R$ %.2f\n", lista[i].nome, lista[i].preco);
    }
}

void calcular_total() {
    float total = 0;
    for (int i = 0; i < total_itens; i++) {
        total += lista[i].preco;
    }
    printf("Total: R$ %.2f\n", total);
}

int main() {
    int opcao;
    do {
        printf("\n1 - Adicionar item\n2 - Remover item\n3 - Mostrar lista\n4 - Calcular total\n0 - Sair\nEscolha: ");
        scanf("%d", &opcao);
        switch (opcao) {
            case 1: adicionar_item(); break;
            case 2: remover_item(); break;
            case 3: mostrar_lista(); break;
            case 4: calcular_total(); break;
            case 0: printf("Saindo...\n"); break;
            default: printf("Opção inválida!\n");
        }
    } while (opcao != 0);
    return 0;
}