#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Categoria {
    char nome[50];
    struct Categoria *subcategorias[10];
    int total_subcategorias;
} Categoria;

Categoria *lista[100];
int total_categorias = 0;

Categoria* criar_categoria(char *nome) {
    Categoria *nova = (Categoria*) malloc(sizeof(Categoria));
    strcpy(nova->nome, nome);
    nova->total_subcategorias = 0;
    return nova;
}

void adicionar_categoria() {
    char nome[50];
    printf("Nome da categoria: ");
    scanf(" %[^\n]", nome);

    Categoria *nova = criar_categoria(nome);
    lista[total_categorias++] = nova;

    char resposta;
    printf("Essa categoria é subcategoria de outra? (s/n): ");
    scanf(" %c", &resposta);
    if (resposta == 's') {
        char nome_superior[50];
        printf("Digite o nome da categoria superior: ");
        scanf(" %[^\n]", nome_superior);
        for (int i = 0; i < total_categorias; i++) {
            if (strcmp(lista[i]->nome, nome_superior) == 0) {
                lista[i]->subcategorias[lista[i]->total_subcategorias++] = nova;
                break;
            }
        }
    }
}

void exibir_categorias(Categoria *c, int nivel) {
    for (int i = 0; i < nivel; i++) printf("  ");
    printf("- %s\n", c->nome);
    for (int i = 0; i < c->total_subcategorias; i++) {
        exibir_categorias(c->subcategorias[i], nivel + 1);
    }
}

void listar_categorias() {
    printf("Categorias:\n");
    for (int i = 0; i < total_categorias; i++) {
        int subordinada = 0;
        for (int j = 0; j < total_categorias; j++) {
            for (int k = 0; k < lista[j]->total_subcategorias; k++) {
                if (lista[j]->subcategorias[k] == lista[i]) {
                    subordinada = 1;
                }
            }
        }
        if (!subordinada) {
            exibir_categorias(lista[i], 0);
        }
    }
}

void buscar_categoria() {
    char nome[50];
    printf("Digite o nome da categoria para buscar: ");
    scanf(" %[^\n]", nome);
    for (int i = 0; i < total_categorias; i++) {
        if (strcmp(lista[i]->nome, nome) == 0) {
            printf("Encontrada: %s\n", lista[i]->nome);
            return;
        }
    }
    printf("Categoria não encontrada!\n");
}

int main() {
    int opcao;
    do {
        printf("\n1 - Adicionar categoria\n2 - Listar categorias\n3 - Buscar categoria\n0 - Sair\nEscolha: ");
        scanf("%d", &opcao);
        switch (opcao) {
            case 1: adicionar_categoria(); break;
            case 2: listar_categorias(); break;
            case 3: buscar_categoria(); break;
            case 0: printf("Saindo...\n"); break;
            default: printf("Opção inválida!\n");
        }
    } while (opcao != 0);
    return 0;
}