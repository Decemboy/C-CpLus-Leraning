/*
 * 最小生成树：Prim 算法（邻接矩阵 + 顶点集合）
 *
 * 从一个顶点开始，每次选择“连接已选集合和未选集合”的最小边，
 * 把对应的未选顶点加入集合。适合稠密图，复杂度 O(V^2)。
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

void graph_add_undirected(MatrixGraph *g, int u, int v, int weight) {
  g->matrix[u][v] = weight;
  g->matrix[v][u] = weight;
}

void prim(const MatrixGraph *g, int start) {
  int dist[V];
  int parent[V];
  int visited[V];

  for (int i = 0; i < V; ++i) {
    dist[i] = INF;
    parent[i] = -1;
    visited[i] = 0;
  }
  dist[start] = 0;

  int total = 0;
  printf("Prim 选边：\n");

  for (int step = 0; step < V; ++step) {
    int u = -1;
    int min_dist = INF;
    for (int i = 0; i < V; ++i) {
      if (!visited[i] && dist[i] < min_dist) {
        min_dist = dist[i];
        u = i;
      }
    }
    if (u == -1) {
      printf("图不连通，无法生成完整生成树\n");
      return;
    }

    visited[u] = 1;
    if (parent[u] != -1) {
      printf("  %d - %d  weight=%d\n", parent[u], u, g->matrix[parent[u]][u]);
      total += g->matrix[parent[u]][u];
    }

    for (int v = 0; v < V; ++v) {
      if (!visited[v] && g->matrix[u][v] < dist[v]) {
        dist[v] = g->matrix[u][v];
        parent[v] = u;
      }
    }
  }

  printf("最小生成树总权值：%d\n", total);
}

int main(void) {
  MatrixGraph g;
  graph_init(&g);

  graph_add_undirected(&g, 0, 1, 6);
  graph_add_undirected(&g, 0, 2, 1);
  graph_add_undirected(&g, 0, 3, 5);
  graph_add_undirected(&g, 1, 2, 5);
  graph_add_undirected(&g, 1, 4, 3);
  graph_add_undirected(&g, 2, 3, 5);
  graph_add_undirected(&g, 2, 4, 6);
  graph_add_undirected(&g, 2, 5, 4);
  graph_add_undirected(&g, 3, 5, 2);
  graph_add_undirected(&g, 4, 5, 6);

  prim(&g, 0);
  return 0;
}
