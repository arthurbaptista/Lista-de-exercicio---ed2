#include <stdio.h>
#include <string.h>

#define MAX_PRODUTOS 100

typedef struct {
    int codigo;
    char nome[50];
    int quantidade;
} Produto;

Produto lista[MAX_PRODUTOS];
int total_produtos = 0;

void adicionar_produto() {
    if (total_produtos >= MAX_PRODUTOS) {
        printf("Lista cheia!\n");
        return;
    }
    printf("Código: ");
    scanf("%d", &lista[total_produtos].codigo);
    printf("Nome: ");
    scanf(" %[^\n]", lista[total_produtos].nome);
    printf("Quantidade: ");
    scanf("%d", &lista[total_produtos].quantidade);
    total_produtos++;
}

void mostrar_lista() {
    printf("Produtos:\n");
    for (int i = 0; i < total_produtos; i++) {
        printf("Código: %d, Nome: %s, Quantidade: %d\n", lista[i].codigo, lista[i].nome, lista[i].quantidade);
    }
}

void remover_produto() {
    int codigo;
    printf("Digite o código do produto a remover: ");
    scanf("%d", &codigo);
    for (int i = 0; i < total_produtos; i++) {
        if (lista[i].codigo == codigo) {
            for (int j = i; j < total_produtos - 1; j++) {
                lista[j] = lista[j + 1];
            }
            total_produtos--;
            printf("Produto removido!\n");
            return;
        }
    }
    printf("Produto não encontrado!\n");
}

int main() {
    int opcao;
    do {
        printf("\n1 - Adicionar produto\n2 - Remover produto\n3 - Mostrar lista\n0 - Sair\nEscolha: ");
        scanf("%d", &opcao);
        switch (opcao) {
            case 1: adicionar_produto(); break;
            case 2: remover_produto(); break;
            case 3: mostrar_lista(); break;
            case 0: printf("Saindo...\n"); break;
            default: printf("Opção inválida!\n");
        }
    } while (opcao != 0);
    return 0;
}