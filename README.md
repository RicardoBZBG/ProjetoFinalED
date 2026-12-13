# Projeto Final de ED1 — Dijkstra

- **Nome:** Ricardo Bezerra Borges
- **Matrícula:** 20250114562
- **Algoritmo:** 9 — Dijkstra
- **Vídeo:** [LINK DO VÍDEO]

Escolhi o Dijkstra. O programa recebe um grafo com pesos (que não podem ser negativos) e um vértice de origem, e mostra qual é a menor distância da origem até cada vértice e por qual caminho se chega lá.

## Como o código está dividido

Separei em dois TADs, do jeito que fizemos na disciplina:

- **`grafo.h` / `grafo.c`**: o grafo, guardado com listas de adjacência. Funciona tanto direcionado quanto não direcionado, e os vértices vão de `0` a `V-1`. O Dijkstra (`grafo_dijkstra`) e a função que imprime o caminho (`grafo_imprimir_caminho`) estão aqui.
- **`heap.h` / `heap.c`**: uma heap mínima feita em vetor, que o Dijkstra usa como fila de prioridade para sempre pegar o vértice com a menor distância.
- **`main.c`**: lê a entrada, chama o algoritmo e imprime a tabela com o resultado.
- **`entrada.txt`**: o exemplo que usei no vídeo.

## Compilando e rodando

Para compilar:

```
gcc -Wall main.c grafo.c heap.c -o dijkstra
```

Para rodar com o exemplo:

```
./dijkstra < entrada.txt
```

Também dá para ver o algoritmo funcionando passo a passo, com cada vértice que é fechado e cada relaxamento de aresta. É só adicionar `-p`:

```
./dijkstra -p < entrada.txt
```

No Windows, troque `./dijkstra` por `dijkstra.exe`. No CMD o `<` funciona normal. No PowerShell ele não funciona, então use:

```
Get-Content entrada.txt | .\dijkstra.exe -p
```

## Como escrever a entrada

```
V E D
u v peso
...
origem
```

Na primeira linha vão o número de vértices (`V`), o número de arestas (`E`) e se o grafo é direcionado (`D` = `1`) ou não (`D` = `0`). Depois vêm `E` linhas, uma por aresta, no formato `u v peso`. Se o grafo não for direcionado, cada aresta vale para os dois lados. A última linha é o vértice de onde o algoritmo começa.

Os vértices precisam estar entre `0` e `V-1`, e os pesos são inteiros de `0` até `2147483647`. Guardei as distâncias em `long long` para a soma não estourar quando o caminho tem pesos grandes. Se a entrada tiver peso negativo, vértice que não existe ou estiver faltando alguma coisa, o programa avisa o erro e para.

## Exemplo (o mesmo do vídeo)

Usei como exemplo uma pizzaria (vértice 0) que precisa entregar em quatro casas: 1 = Bia, 2 = Caio, 3 = Duda e 4 = Edu. No vídeo e nos slides eles aparecem como A, B, C, D e E. O peso de cada aresta é o tempo em minutos.

`entrada.txt`:

```
5 7 0
0 1 4
0 2 2
1 2 1
1 3 5
2 3 8
2 4 10
3 4 2
0
```

Saída:

```
Origem: 0

Destino    Distancia  Caminho
0          0          0
1          3          0 -> 2 -> 1
2          2          0 -> 2
3          8          0 -> 2 -> 1 -> 3
4          10         0 -> 2 -> 1 -> 3 -> 4
```

Repare que para chegar na casa 1 compensa passar pela casa 2 primeiro (2 + 1 = 3 minutos) em vez de ir direto (4 minutos). Se algum vértice não puder ser alcançado a partir da origem, ele aparece com distância `-` e `sem caminho`.

## Complexidade

Usando a heap, o algoritmo fica em **O((V + E) log V)**. Toda vez que uma distância melhora, o código faz um `heap_inserir`, e isso acontece no máximo uma vez por aresta. Cada item que entra na heap sai uma única vez pelo `heap_remover_min`. As duas operações custam O(log V). Na verdade a heap pode chegar a ter até E + 1 itens, mas como log E ≤ 2 log V, o custo continua O(log V).

A memória usada é O(V + E): as listas de adjacência e os vetores de distância e de predecessor.
