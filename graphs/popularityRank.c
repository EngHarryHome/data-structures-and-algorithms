#include <stdio.h>
#include <stdlib.h>
#include "WGraph.h"

typedef struct {
    int vertex;
    float rank;
} NodeRank;

// Forward declarations
int inDegree(Graph g, Vertex v);
int outDegree(Graph g, Vertex v);
void sortByPopularity(NodeRank *ranks, int n);

int main(void) {
    int nV;
    printf("Enter the number of vertices: ");
    if (scanf("%d", &nV) != 1 || nV <= 0) {
        fprintf(stderr, "Invalid number of vertices.\n");
        return 1;
    }

    Graph g = newGraph(nV);

    int from, to;
    printf("Enter an edge (from): ");
    while (scanf("%d", &from) == 1) {
        printf("Enter an edge (to): ");
        if (scanf("%d", &to) != 1) break;
        if (from >= 0 && from < nV && to >= 0 && to < nV) {
            Edge e = {from, to, 1};
            insertEdge(g, e);
        }
        printf("Enter an edge (from): ");
    }

    printf("Done.\n\n");
    printf("Popularity ranking:\n");

    NodeRank *ranks = malloc(nV * sizeof(NodeRank));

    for (int v = 0; v < nV; v++) {
        int inDeg = inDegree(g, v);
        int outDeg = outDegree(g, v);
        float denom = (outDeg == 0) ? 0.5 : (float) outDeg;
        float rank = inDeg / denom;
        ranks[v].vertex = v;
        ranks[v].rank = rank;
    }

    sortByPopularity(ranks, nV);

    for (int i = 0; i < nV; i++) {
        printf("%d %.1f\n", ranks[i].vertex, ranks[i].rank);
    }

    free(ranks);
    freeGraph(g);
    return 0;
}

// Count incoming edges to vertex v
int inDegree(Graph g, Vertex v) {
    int count = 0;
    for (int i = 0; i < numOfVertices(g); i++) {
        if (adjacent(g, i, v) != 0) {
            count++;
        }
    }
    return count;
}

// Count outgoing edges from vertex v
int outDegree(Graph g, Vertex v) {
    int count = 0;
    for (int j = 0; j < numOfVertices(g); j++) {
        if (adjacent(g, v, j) != 0) {
            count++;
        }
    }
    return count;
}

// Sort descending by rank, ascending by vertex number
void sortByPopularity(NodeRank *ranks, int n) {
    for (int i = 1; i < n; i++) {
        NodeRank key = ranks[i];
        int j = i - 1;
        while (j >= 0 && 
              (ranks[j].rank < key.rank || 
              (ranks[j].rank == key.rank && ranks[j].vertex > key.vertex))) {
            ranks[j + 1] = ranks[j];
            j--;
        }
        ranks[j + 1] = key;
    }
}
