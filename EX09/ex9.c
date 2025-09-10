#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Modulo {
    char nome[50];
    struct Modulo *submodulos[10];
    int total_submodulos;
} Modulo;

Modulo *todos_os_modulos[100]; 
int total_modulos = 0;

Modulo *modulos_principais[100];
int total_modulos_principais = 0;

Modulo* criar_modulo(char *nome) {
    Modulo *novo = (Modulo*) malloc(sizeof(Modulo));
    if (novo == NULL) {
        printf("Erro de alocação de memória!\n");
        exit(1);
    }
    strcpy(novo->nome, nome);
    novo->total_submodulos = 0;
    return novo;
}

Modulo* buscar_topico_recursivo(Modulo* raiz, const char* nome) {
    if (raiz == NULL) {
        return NULL;
    }
    if (strcmp(raiz->nome, nome) == 0) {
        return raiz;
    }
    for (int i = 0; i < raiz->total_submodulos; i++) {
        Modulo* encontrado = buscar_topico_recursivo(raiz->submodulos[i], nome);
        if (encontrado != NULL) {
            return encontrado;
        }
    }
    return NULL;
}

void buscarTopico() {
    char nome[50];
    printf("Digite o nome do módulo/tópico para buscar: ");
    scanf(" %[^\n]", nome);

    Modulo* encontrado = NULL;
    for (int i = 0; i < total_modulos_principais; i++) {
        encontrado = buscar_topico_recursivo(modulos_principais[i], nome);
        if (encontrado) {
            break;
        }
    }

    if (encontrado) {
        printf("Tópico encontrado: %s\n", encontrado->nome);
        if (encontrado->total_submodulos > 0) {
            printf("  Ele contém %d submódulo(s).\n", encontrado->total_submodulos);
        }
    } else {
        printf("Tópico não encontrado!\n");
    }
}

void adicionarModulo() {
    char nome[50];
    printf("Nome do módulo/tópico: ");
    scanf(" %[^\n]", nome);

    for (int i = 0; i < total_modulos; i++) {
        if (strcmp(todos_os_modulos[i]->nome, nome) == 0) {
            printf("Erro: Já existe um módulo com este nome!\n");
            return;
        }
    }

    Modulo *novo = criar_modulo(nome);
    todos_os_modulos[total_modulos++] = novo;

    char resposta;
    printf("Este tópico é um submódulo de outro? (s/n): ");
    scanf(" %c", &resposta);

    if (resposta == 's' || resposta == 'S') {
        char nome_superior[50];
        printf("Digite o nome do módulo superior: ");
        scanf(" %[^\n]", nome_superior);
        
        Modulo *pai = NULL;
        for (int i = 0; i < total_modulos; i++) {
            if (strcmp(todos_os_modulos[i]->nome, nome_superior) == 0) {
                pai = todos_os_modulos[i];
                break;
            }
        }

        if (pai != NULL) {
            pai->submodulos[pai->total_submodulos++] = novo;
            printf("Submódulo '%s' adicionado a '%s'.\n", nome, nome_superior);
        } else {
            printf("Módulo superior '%s' não encontrado. O novo módulo será um módulo principal.\n", nome_superior);
            modulos_principais[total_modulos_principais++] = novo;
        }

    } else {
        modulos_principais[total_modulos_principais++] = novo;
        printf("Módulo principal '%s' adicionado.\n", nome);
    }
}

void exibir_hierarquia(Modulo *m, int nivel) {
    for (int i = 0; i < nivel; i++) printf("    ");
    printf("- %s\n", m->nome);
    for (int i = 0; i < m->total_submodulos; i++) {
        exibir_hierarquia(m->submodulos[i], nivel + 1);
    }
}

void listarTopicos() {
    printf("\n--- Hierarquia de Tópicos do Curso ---\n");
    if (total_modulos_principais == 0) {
        printf("Nenhum módulo principal cadastrado.\n");
        return;
    }
    for (int i = 0; i < total_modulos_principais; i++) {
        exibir_hierarquia(modulos_principais[i], 0);
    }
    printf("---------------------------------------\n");
}

void liberar_memoria(Modulo *raiz) {
    if (raiz == NULL) return;
    for (int i = 0; i < raiz->total_submodulos; i++) {
        liberar_memoria(raiz->submodulos[i]);
    }
    free(raiz);
}

int main() {
    int opcao;
    do {
        printf("\n--- Gestor de Tópicos do Curso ---\n");
        printf("1 - Adicionar Módulo/Tópico\n");
        printf("2 - Listar Tópicos (Hierarquia)\n");
        printf("3 - Buscar Tópico\n");
        printf("0 - Sair\n");
        printf("Escolha uma opção: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1: adicionarModulo(); break;
            case 2: listarTopicos(); break;
            case 3: buscarTopico(); break;
            case 0: printf("Saindo e liberando memória...\n"); break;
            default: printf("Opção inválida!\n");
        }
    } while (opcao != 0);

    for (int i = 0; i < total_modulos_principais; i++) {
        liberar_memoria(modulos_principais[i]);
    }

    return 0;
}