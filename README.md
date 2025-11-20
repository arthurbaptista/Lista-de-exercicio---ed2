
Este projeto contém implementações em C de diversas estruturas de dados
clássicas, incluindo:

-   Pilha
-   Fila
-   Lista Ligada
-   Árvore Binária de Busca
-   Hash Table
-   Grafos (lista de adjacência)
-   e outras estruturas complementares

Tudo foi organizado para facilitar estudo, testes e expansão do código.

------------------------------------------------------------------------

##  1. Pré‑requisitos

Para compilar e rodar o projeto, você precisa ter um compilador C
instalado.

### **Windows**

Instale o **MinGW**: 1. Baixe: https://www.mingw-w64.org/ 2. Instale com
suporte a `gcc`. 3. Adicione o MinGW no PATH. 4. Teste: `gcc --version`

### **Linux / WSL**

    sudo apt update
    sudo apt install build-essential

### **MacOS**

    xcode-select --install

------------------------------------------------------------------------

##  2. Como compilar o projeto

Após extrair o arquivo `.zip`, abra um terminal dentro da pasta do
projeto e rode:

    gcc main.c -o estruturas

Caso o projeto tenha sido dividido em vários arquivos `.c`, compile
assim:

    gcc *.c -o estruturas

------------------------------------------------------------------------

##  3. Como executar

Depois de compilar:

### No Windows:

    estruturas.exe

### No Linux/Mac:

    ./estruturas



