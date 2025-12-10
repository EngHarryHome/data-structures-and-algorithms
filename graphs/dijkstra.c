// Starting code for Dijkstra's algorithm ... COMP9024 25T1

#include <stdio.h>
#include <stdbool.h>
#include "PQueue.h"

#define VERY_HIGH_VALUE 999999

void dijkstraSSSP(Graph g, Vertex source) {
   int  dist[MAX_NODES];
   int  pred[MAX_NODES];
   bool vSet[MAX_NODES];  // vSet[v] = true <=> v has not been processed
   int s;

   PQueueInit();
   int nV = numOfVertices(g);
   for (s = 0; s < nV; s++) {
      joinPQueue(s);            // Add all vertices to the priority queue
      dist[s] = VERY_HIGH_VALUE; // Initially all distances are infinite
      pred[s] = -1;              // No predecessors yet
      vSet[s] = true;            // All vertices unvisited
   }
   dist[source] = 0; // Distance from source to itself is zero

   while (!PQueueIsEmpty()) {
      Vertex u = leavePQueue(dist); // Get the vertex with smallest dist[]
      vSet[u] = false;              // Mark as visited

      for (Vertex v = 0; v < nV; v++) {
         int weight = adjacent(g, u, v); // Check if there’s an edge u-v
         if (vSet[v] && weight > 0) {
            if (dist[u] + weight < dist[v]) {
               dist[v] = dist[u] + weight;
               pred[v] = u;
            }
         }
      }
   }

   // Print results
   for (s = 0; s < nV; s++) {
      if (dist[s] == VERY_HIGH_VALUE) {
         printf("%d: no path\n", s);
      } else {
         printf("%d: distance = %d, shortest path: ", s, dist[s]);

         // Build and print path in reverse order
         int path[MAX_NODES];
         int len = 0;
         int curr = s;
         while (curr != -1) {
            path[len++] = curr;
            curr = pred[curr];
         }
         for (int i = len - 1; i >= 0; i--) {
            printf("%d", path[i]);
            if (i > 0) {
               printf("-");
            }
         }
         printf("\n");
      }
   }
}

void reverseEdge(Edge *e) {
   Vertex temp = e->v;
   e->v = e->w;
   e->w = temp;
}

int main(void) {
   Edge e;
   int  n, source;

   printf("Enter the number of vertices: ");
   scanf("%d", &n);
   Graph g = newGraph(n);

   printf("Enter the source node: ");
   scanf("%d", &source);
   printf("Enter an edge (from): ");
   while (scanf("%d", &e.v) == 1) {
      printf("Enter an edge (to): ");
      scanf("%d", &e.w);
      printf("Enter the weight: ");
      scanf("%d", &e.weight);
      insertEdge(g, e);
      reverseEdge(&e);               // ensure to add edge in both directions
      insertEdge(g, e);
      printf("Enter an edge (from): ");
   }
   printf("Done.\n");
   
   dijkstraSSSP(g, source);
   freeGraph(g);
   return 0;
}
