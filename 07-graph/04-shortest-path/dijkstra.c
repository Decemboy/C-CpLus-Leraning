/*
 * 单源最短路径：Dijkstra 算法（非负权边）
 *
 * 维护一个未确定最短距离的顶点集合，每次选出 dist 最小的顶点 u，
 * 用 u 的所有出边松弛邻居。适合边权非负的图。
 * 复杂度 O(V^2)；用优先队列可降到 O((V+E)logV)。
 */
#include <stdio.h>

#define V 6
#define INF 999

typedef struct {
  int matrix[V][V];
} MatrixGraph;

void graph_init(MatrixGraph *g) {
  for (int i = 0; i < V; ++i) {
    for (int j = 0; j < V; ++j) {
      g->matrix[i][j] = (i == j) ? 0 : INF;
    }
  }
}

void graph_add_directed(MatrixGraph *g, int u, int v, int weight) {
  g->matrix[u][v] = weight;
}

void print_path(const int *prev, int v) {
  if (v == -1) {
    return;
  }
  if (prev[v] != -1) {
    print_path(prev, prev[v]);
    printf(" -> ");
  }
  printf("%d", v);
}

void dijkstra(const MatrixGraph *g, int start) {
  int dist[V];
  int prev[V];
  int visited[V];

  for (int i = 0; i < V; ++i) {
    dist[i] = INF;
    prev[i] = -1;
    visited[i] = 0;
  }
  dist[start] = 0;

  for (int step = 0; step < V; ++step) {
    int u = -1;
    int best = INF;
    for (int i = 0; i < V; ++i) {
      if (!visited[i] && dist[i] < best) {
        best = dist[i];
        u = i;
      }
    }
    if (u == -1) {
      break;
    }
    visited[u] = 1;

    for (int v = 0; v < V; ++v) {
      if (!visited[v] && g->matrix[u][v] < INF &&
          dist[u] + g->matrix[u][v] < dist[v]) {
        dist[v] = dist[u] + g->matrix[u][v];
        prev[v] = u;
      }
    }
  }

  printf("从 %d 出发的最短路径：\n", start);
  for (int v = 0; v < V; ++v) {
    if (dist[v] == INF) {
      printf("  -> %d：不可达\n", v);
    } else {
      printf("  -> %d：距离 %2d，路径 ", v, dist[v]);
      print_path(prev, v);
      printf("\n");
    }
  }
}

int main(void) {
  MatrixGraph g;
  graph_init(&g);

  graph_add_directed(&g, 0, 1, 7);
  graph_add_directed(&g, 0, 2, 9);
  graph_add_directed(&g, 0, 5, 14);
  graph_add_directed(&g, 1, 2, 10);
  graph_add_directed(&g, 1, 3, 15);
  graph_add_directed(&g, 2, 3, 11);
  graph_add_directed(&g, 2, 5, 2);
  graph_add_directed(&g, 3, 4, 6);
  graph_add_directed(&g, 4, 5, 9);

  dijkstra(&g, 0);
  return 0;
}
