#ifndef HEAP_H
#define HEAP_H

typedef struct heap Heap;

Heap *heap_criar(int capacidade);

void heap_liberar(Heap *h);

int heap_inserir(Heap *h, int vertice, long long dist);

int heap_remover_min(Heap *h, int *vertice, long long *dist);

#endif