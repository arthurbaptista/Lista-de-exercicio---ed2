#ifndef ARQUIVOS_H
#define ARQUIVOS_H

typedef enum { TIPO_PASTA=1, TIPO_ARQUIVO=2 } TipoNo;

typedef struct NoFS {
    char nome[80];
    TipoNo tipo;
    struct NoFS *primeiroFilho;
    struct NoFS *proximoIrmao;
} NoFS;

NoFS* criarPasta(NoFS *pai, const char nome[]);
NoFS* criarArquivo(NoFS *pai, const char nome[]);
void listarConteudo(const NoFS *pasta);
NoFS* buscarElemento(NoFS *raiz, const char nome[]);
void liberarFS(NoFS *raiz);

#endif
