#include <stdio.h>
#include "arquivos.h"

int main(void) {
    NoFS *root = criarPasta(NULL, "root");
    NoFS *docs = criarPasta(root, "docs");
    criarArquivo(docs, "trabalho.pdf");
    criarArquivo(docs, "resumo.txt");
    NoFS *src = criarPasta(root, "src");
    criarArquivo(src, "main.c");
    criarArquivo(src, "util.c");

    printf("Conteudo de /root:\n");
    listarConteudo(root);

    NoFS *busca = buscarElemento(root, "src");
    if (busca) {
        printf("\nConteudo de /root/src:\n");
        listarConteudo(busca);
    }

    liberarFS(root);
    return 0;
}
