#ifndef GRAFO_H
#define GRAFO_H
#include <limits.h>
#define INFINITO LLONG_MAX

typedef struct grafo Grafo;
Grafo *grafo_criar(int n, int direcionado);
/* Insere a aresta u até v e v ->u se não for direcionado*/
int grafo_inserir_aresta(Grafo *g, int u, int v, int peso);
void grafo_liberar(Grafo *g);
int grafo_dijkstra(const Grafo *g, int origem, long long dist[], int pred[], int passo_a_passo);
void grafo_imprimir_caminho(const Grafo *g, const int pred[], int v);
#endif