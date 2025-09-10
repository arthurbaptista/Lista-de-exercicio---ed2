#include <stdio.h>
#include "lista_ordenada.h" 

int main(void) {
    NoInt *lista = NULL;
    int numero;
    int quantidade;
    int i;

    printf("Quantos números você deseja inserir na lista? ");
    scanf("%d", &quantidade);

    for (i = 0; i < quantidade; i++) {
        printf("Digite o %dº número: ", i + 1);
        scanf("%d", &numero);
        inserirOrdenado(&lista, numero);
    }

    printf("\n--- Inserção concluída ---\n");
    printf("Lista final ordenada: ");
    exibirLista(lista);

    printf("\nDigite o número que você deseja remover da lista: ");
    scanf("%d", &numero);

    removerElemento(&lista, numero);
    printf("Lista após tentar remover o número %d: ", numero);
    exibirLista(lista);

    limparListaInt(&lista);

    return 0;
}