#include <stdio.h>
#include <stdlib.h>
#include "heap.h"

typedef struct {
    int vertice;
    long long dist;
} Item;

struct heap {
    Item *itens;
    int tamanho;
    int capacidade;
};

Heap *heap_criar(int capacidade) {
    if (capacidade < 1) capacidade = 1;

    Heap *h = malloc(sizeof(Heap));
    if (h == NULL) return NULL;

    h->itens = malloc(capacidade * sizeof(Item));
    if (h->itens == NULL) {
        free(h);
        return NULL;
    }

    h->tamanho = 0;
    h->capacidade = capacidade;
    return h;
}

void heap_liberar(Heap *h) {
    if (h == NULL) return;
    free(h->itens);
    free(h);
}

static void trocar(Item *a, Item *b) {
    Item temp = *a;
    *a = *b;
    *b = temp;
}
/* Sobe o item enquanto a distancia do item for menor que a do pai*/
static void subir(Heap *h, int i) {
    while (i > 0) {
        int pai = (i - 1) / 2;
        if (h->itens[i].dist >= h->itens[pai].dist) break;
        trocar(&h->itens[i], &h->itens[pai]);
        i = pai;
    }
}

static void descer(Heap *h, int i) {
    while (1) {
        int esq = 2 * i + 1;
        int dir = 2 * i + 2;
        int menor = i;

        if (esq < h->tamanho && h->itens[esq].dist < h->itens[menor].dist)
            menor = esq;
        if (dir < h->tamanho && h->itens[dir].dist < h->itens[menor].dist)
            menor = dir;

        if (menor == i) break;
        trocar(&h->itens[i], &h->itens[menor]);
        i = menor;
    }
}

int heap_inserir(Heap *h, int vertice, long long dist) {
    if (h == NULL) return 0;

    if (h->tamanho >= h->capacidade) {
        int nova_capacidade = h->capacidade * 2;
        Item *novos_itens = realloc(h->itens, nova_capacidade * sizeof(Item));
        if (novos_itens == NULL) return 0;
        h->itens = novos_itens;
        h->capacidade = nova_capacidade;
    }

    h->itens[h->tamanho].vertice = vertice;
    h->itens[h->tamanho].dist = dist;
    subir(h, h->tamanho);
    h->tamanho++;
    return 1;
}

int heap_remover_min(Heap *h, int *vertice, long long *dist) {
    if (h == NULL || h->tamanho == 0) return 0;

    if (vertice != NULL) *vertice = h->itens[0].vertice;
    if (dist != NULL) *dist = h->itens[0].dist;

    h->itens[0] = h->itens[h->tamanho - 1];
    h->tamanho--;
    descer(h, 0);
    return 1;
}