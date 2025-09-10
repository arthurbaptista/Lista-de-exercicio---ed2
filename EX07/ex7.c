#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Funcionario {
    char nome[50];
    int matricula;
    struct Funcionario *subordinados[10];
    int total_subordinados;
} Funcionario;

Funcionario *lista[100];
int total_funcionarios = 0;

Funcionario* criar_funcionario(char *nome, int matricula) {
    Funcionario *novo = (Funcionario*) malloc(sizeof(Funcionario));
    strcpy(novo->nome, nome);
    novo->matricula = matricula;
    novo->total_subordinados = 0;
    return novo;
}

void adicionar_funcionario() {
    char nome[50];
    int matricula;
    printf("Nome do funcionário: ");
    scanf(" %[^\n]", nome);
    printf("Matrícula: ");
    scanf("%d", &matricula);

    Funcionario *novo = criar_funcionario(nome, matricula);
    lista[total_funcionarios++] = novo;

    char resposta;
    printf("Esse funcionário é subordinado de alguém? (s/n): ");
    scanf(" %c", &resposta);
    if (resposta == 's') {
        int matricula_superior;
        printf("Digite a matrícula do superior: ");
        scanf("%d", &matricula_superior);
        for (int i = 0; i < total_funcionarios; i++) {
            if (lista[i]->matricula == matricula_superior) {
                lista[i]->subordinados[lista[i]->total_subordinados++] = novo;
                break;
            }
        }
    }
}

void exibir_hierarquia(Funcionario *f, int nivel) {
    for (int i = 0; i < nivel; i++) printf("  ");
    printf("- %s (Matrícula: %d)\n", f->nome, f->matricula);
    for (int i = 0; i < f->total_subordinados; i++) {
        exibir_hierarquia(f->subordinados[i], nivel + 1);
    }
}

void mostrar_hierarquia() {
    printf("Hierarquia:\n");
    for (int i = 0; i < total_funcionarios; i++) {
        int subordinado = 0;
        for (int j = 0; j < total_funcionarios; j++) {
            for (int k = 0; k < lista[j]->total_subordinados; k++) {
                if (lista[j]->subordinados[k] == lista[i]) {
                    subordinado = 1;
                }
            }
        }
        if (!subordinado) {
            exibir_hierarquia(lista[i], 0);
        }
    }
}

void buscar_funcionario() {
    int matricula;
    printf("Digite a matrícula para buscar: ");
    scanf("%d", &matricula);
    for (int i = 0; i < total_funcionarios; i++) {
        if (lista[i]->matricula == matricula) {
            printf("Encontrado: %s (Matrícula: %d)\n", lista[i]->nome, lista[i]->matricula);
            return;
        }
    }
    printf("Funcionário não encontrado!\n");
}

int main() {
    int opcao;
    do {
        printf("\n1 - Adicionar funcionário\n2 - Mostrar hierarquia\n3 - Buscar funcionário\n0 - Sair\nEscolha: ");
        scanf("%d", &opcao);
        switch (opcao) {
            case 1: adicionar_funcionario(); break;
            case 2: mostrar_hierarquia(); break;
            case 3: buscar_funcionario(); break;
            case 0: printf("Saindo...\n"); break;
            default: printf("Opção inválida!\n");
        }
    } while (opcao != 0);
    return 0;
}