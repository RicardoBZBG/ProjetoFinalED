#include <stdio.h>
#include "heap.h"
#include <stdlib.h>
#include "grafo.h"

typedef struct aresta {
    int destino; // vértice de destino
    int peso; // peso da aresta
    struct aresta *prox; // próxima aresta na lista
} Aresta;

struct grafo {
    int n; // número de vértices
    int direcionado; // 1 se o grafo for direcionado, 0 caso contrário
    Aresta **adj; // lista de adjacência
};

Grafo *grafo_criar(int n, int direcionado) {
    if (n <= 0) return NULL;

    Grafo *g = malloc(sizeof(Grafo));
    if (g == NULL) return NULL;

    g->n = n;
    g->direcionado = direcionado;
    g->adj = calloc(n, sizeof(Aresta *));
    if (g->adj == NULL) {
        free(g);
        return NULL;
    }
    return g;
}

void grafo_liberar(Grafo *g) {
    if (g == NULL) return;

    for (int i = 0; i < g->n; i++) {
        Aresta *atual = g->adj[i];
        while (atual != NULL) {
            Aresta *temp = atual;
            atual = temp->prox;
            free(temp);
        }
    }
    free(g->adj);
    free(g);
}

/* Insere u -> v  no inicio da lista encadeada*/
static int inserir_aresta(Grafo *g, int u, int v, int peso) {
    Aresta *nova = malloc(sizeof(Aresta));
    if (nova == NULL) return 0;

    nova->destino = v;
    nova->peso = peso;
    nova->prox = g->adj[u];
    g->adj[u] = nova;
    return 1;
}

int grafo_inserir_aresta(Grafo *g, int u, int v, int peso) {
    if (g == NULL || u < 0 || u >= g->n || v < 0 || v >= g->n) return 0;

    if (!inserir_aresta(g, u, v, peso)) return 0;

    if (!g->direcionado) {
        if (!inserir_aresta(g, v, u, peso)) return 0;
    }
    return 1;
}

/* Algoritmo de Dijkstra e impressão de caminho*/

int grafo_dijkstra(const Grafo *g, int origem, long long dist[], int pred[], int passo_a_passo) {
    if (g == NULL || origem < 0 || origem >= g->n) return 0;

    int n = g->n;
    if (origem < 0 || origem >= n) return 0;

    int *fechado = calloc(n , sizeof(int));
    Heap *h = heap_criar(n);
    if (fechado == NULL || h == NULL) {
        free(fechado);
        heap_liberar(h);
        return 0;
    }

    for (int v = 0; v < n; v++) {
        dist[v] = INFINITO;
        pred[v] = -1;

    }
    dist[origem] = 0;
    heap_inserir(h, origem, 0);

    int u, passo = 0;
    long long d;
    while (heap_remover_min(h, &u, &d)) {
        if (fechado[u]) continue;
        fechado[u] = 1;

        if (passo_a_passo) {
            printf("Passo %d: fecha %d (dist %lld)\n", ++passo, u, dist[u]);
        }

        for (Aresta *a = g->adj[u]; a != NULL; a = a->prox) {
            int v = a->destino;
            if (fechado[v]) continue;

            long long nova_dist = dist[u] + a->peso;
            if (nova_dist < dist[v]) {
                if (passo_a_passo) {
                    printf("    %d -> %d: %lld + %d = %lld", u, v, dist[u], a->peso, nova_dist);
                    if (dist[v] != INFINITO) printf(" (anterior %lld)\n", dist[v]);
                    else printf(" (anterior INFINITO)\n");
                }
                dist[v] = nova_dist;
                pred[v] = u;
                if (!heap_inserir(h, v, nova_dist)) {
                    free(fechado);
                    heap_liberar(h);
                    return 0;
                }
            } else if (passo_a_passo) printf("    %d -> %d: %lld + %d = %lld (não atualiza)\n", u, v, dist[u], a->peso, nova_dist);

        }
    }
    free(fechado);
    heap_liberar(h);
    return 1;
}

void grafo_imprimir_caminho(const Grafo *g, const int pred[], int v) {
    if (g == NULL || pred == NULL || v < 0 || v >= g->n) return;

    if (pred[v] != -1) {
        grafo_imprimir_caminho(g, pred, pred[v]);
        printf(" -> ");
    }
    printf("%d", v);
}