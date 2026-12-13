#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "grafo.h"

static int erro(const char *msg) {
    fprintf(stderr, "Erro: %s\n", msg);
    return 1;
}

int main(int argc, char *argv[]) {
    int passo_a_passo = (argc > 1 && strcmp(argv[1], "-p") == 0);

    int n, m, direcionado;
    if (scanf("%d %d %d", &n, &m, &direcionado) != 3 || n <= 0 || m < 0 ||
        (direcionado != 0 && direcionado != 1))
        return erro("primeira linha deve ser: <vertices> <arestas> <direcionado: 0 ou 1>");

    Grafo *g = grafo_criar(n, direcionado);
    if (g == NULL) return erro("memória insuficiente");

    for (int i = 0; i < m; i++) {
        int u, v, peso;
        if (scanf("%d %d %d", &u, &v, &peso) != 3) {
            grafo_liberar(g);
            return erro("aresta mal formatada (use: u v peso)");
        }
        if (peso < 0) {
            grafo_liberar(g);
            return erro("peso negativo: o Dijkstra só funciona com pesos não negativos");
        }
        if (grafo_inserir_aresta(g, u, v, peso) == 0) {
            grafo_liberar(g);
            return erro("aresta com vértice inexistente");
        }
    }

    int origem;
    if (scanf("%d", &origem) != 1 || origem < 0 || origem >= n) {
        grafo_liberar(g);
        return erro("origem inválida");
    }

    long long *dist = malloc(n * sizeof(long long));
    int *pred = malloc(n * sizeof(int));
    if (dist == NULL || pred == NULL) {
        free(dist);
        free(pred);
        grafo_liberar(g);
        return erro("memória insuficiente");
    }

    if (passo_a_passo) printf("=== Passo a passo ===\n");
    if (grafo_dijkstra(g, origem, dist, pred, passo_a_passo) == 0) {
        free(dist);
        free(pred);
        grafo_liberar(g);
        return erro("falha ao executar o Dijkstra");
    }
    if (passo_a_passo) printf("\n");

    printf("Origem: %d\n\n", origem);
    printf("%-10s %-10s %s\n", "Destino", "Distancia", "Caminho");
    for (int v = 0; v < n; v++) {
        printf("%-10d ", v);
        if (dist[v] == INFINITO) {
            printf("%-10s %s\n", "-", "sem caminho");
        } else {
            printf("%-10lld ", dist[v]);
            grafo_imprimir_caminho(g, pred, v);
            printf("\n");
        }
    }

    free(dist);
    free(pred);
    grafo_liberar(g);
    return 0;
}