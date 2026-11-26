/*
 * 图的邻接矩阵存储（无向带权图）
 *
 * matrix[i][j] 保存边 (i,j) 的权值；0 表示没有边。
 * 优点：判断两点是否相邻 O(1)，适合稠密图。
 * 缺点：空间 O(V^2)，稀疏图浪费大。
 */
#include <stdio.h>

#define V 5

typedef struct {
  int matrix[V][V];
  int vertex_count;
} MatrixGraph;

void graph_init(MatrixGraph *g) {
  g->vertex_count = V;
  for (int i = 0; i < V; ++i) {
    for (int j = 0; j < V; ++j) {
      g->matrix[i][j] = 0;
    }
  }
}

void graph_add_undirected(MatrixGraph *g, int u, int v, int weight) {
  if (u < 0 || u >= V || v < 0 || v >= V) {
    return;
  }
  g->matrix[u][v] = weight;
  g->matrix[v][u] = weight;
}

void graph_print(const MatrixGraph *g) {
  printf("邻接矩阵：\n    ");
  for (int j = 0; j < V; ++j) {
    printf("%4d", j);
  }
  printf("\n");
  for (int i = 0; i < V; ++i) {
    printf("%2d  ", i);
    for (int j = 0; j < V; ++j) {
      if (g->matrix[i][j] == 0) {
        printf("   -");
      } else {
        printf("%4d", g->matrix[i][j]);
      }
    }
    printf("\n");
  }
}

int graph_degree(const MatrixGraph *g, int v) {
  int degree = 0;
  for (int j = 0; j < V; ++j) {
    if (g->matrix[v][j] != 0) {
      degree++;
    }
  }
  return degree;
}

int main(void) {
  MatrixGraph g;
  graph_init(&g);

  graph_add_undirected(&g, 0, 1, 4);
  graph_add_undirected(&g, 0, 2, 2);
  graph_add_undirected(&g, 1, 2, 1);
  graph_add_undirected(&g, 1, 3, 5);
  graph_add_undirected(&g, 2, 3, 8);
  graph_add_undirected(&g, 2, 4, 10);
  graph_add_undirected(&g, 3, 4, 2);

  graph_print(&g);
  printf("\n各顶点度：");
  for (int i = 0; i < V; ++i) {
    printf("%d:%d ", i, graph_degree(&g, i));
  }
  printf("\n");
  return 0;
}
