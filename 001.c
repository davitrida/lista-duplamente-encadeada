#include <stdio.h>
#include <stdlib.h>


// Estrutura do nó

typedef struct No {
    int valor;
    struct No *anterior;
    struct No *proximo;
} No;


// Criar novo nó

No* criarNo(int valor) {
    No *novo = (No*) malloc(sizeof(No));

    if (novo == NULL) {
        printf("Erro de alocacao!\n");
        exit(1);
    }

    novo->valor = valor;
    novo->anterior = NULL;
    novo->proximo = NULL;

    return novo;
}


// Inserir no início

No* inserirInicio(No *lista, int valor) {
    No *novo = criarNo(valor);

    if (lista != NULL) {
        novo->proximo = lista;
        lista->anterior = novo;
    }

    return novo; // novo vira o início da lista
}


// Inserir no final

No* inserirFinal(No *lista, int valor) {
    No *novo = criarNo(valor);

    if (lista == NULL) {
        return novo;
    }

    No *aux = lista;

    while (aux->proximo != NULL) {
        aux = aux->proximo;
    }

    aux->proximo = novo;
    novo->anterior = aux;

    return lista;
}


// Remover nó por valor

No* remover(No *lista, int valor) {
    if (lista == NULL) return NULL;

    No *aux = lista;

    // procura o nó
    while (aux != NULL && aux->valor != valor) {
        aux = aux->proximo;
    }

    if (aux == NULL) {
        printf("Valor nao encontrado!\n");
        return lista;
    }

    // caso 1: primeiro nó
    if (aux->anterior == NULL) {
        lista = aux->proximo;
        if (lista != NULL)
            lista->anterior = NULL;
    }
    // caso 2: último nó
    else if (aux->proximo == NULL) {
        aux->anterior->proximo = NULL;
    }
    // caso 3: meio da lista
    else {
        aux->anterior->proximo = aux->proximo;
        aux->proximo->anterior = aux->anterior;
    }

    free(aux);

    return lista;
}

// Imprimir lista (ida)

void imprimir(No *lista) {
    No *aux = lista;

    printf("Lista: ");

    while (aux != NULL) {
        printf("%d ", aux->valor);
        aux = aux->proximo;
    }

    printf("\n");
}


// Liberar memória

void liberar(No *lista) {
    No *aux;

    while (lista != NULL) {
        aux = lista;
        lista = lista->proximo;
        free(aux);
    }
}


// MAIN (teste)

int main() {
    No *lista = NULL;

    lista = inserirInicio(lista, 10);
    lista = inserirInicio(lista, 5);
    lista = inserirFinal(lista, 20);
    lista = inserirFinal(lista, 30);

    imprimir(lista);

    lista = remover(lista, 10);
    imprimir(lista);

    liberar(lista);

    return 0;
}