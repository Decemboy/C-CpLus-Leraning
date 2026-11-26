/*
 * 多源最短路径：Floyd 算法
 *
 * 动态规划思想：dist[i][j] 表示只允许经过前 k 个顶点时 i 到 j 的最短距离。
 * 三重循环，时间复杂度 O(V^3)，适合顶点数较少的图，允许负权边
 * （但不能有负权回路）。
 */
#include <stdio.h>

#define V 4
#define INF 999

typedef struct {
  int dist[V][V];
} FloydGraph;

void graph_init(FloydGraph *g) {
  for (int i = 0; i < V; ++i) {
    for (int j = 0; j < V; ++j) {
      g->dist[i][j] = (i == j) ? 0 : INF;
    }
  }
}

void graph_add_directed(FloydGraph *g, int u, int v, int weight) {
  g->dist[u][v] = weight;
}

void floyd(FloydGraph *g) {
  for (int k = 0; k < V; ++k) {
    for (int i = 0; i < V; ++i) {
      for (int j = 0; j < V; ++j) {
        if (g->dist[i][k] < INF && g->dist[k][j] < INF &&
            g->dist[i][k] + g->dist[k][j] < g->dist[i][j]) {
          g->dist[i][j] = g->dist[i][k] + g->dist[k][j];
        }
      }
    }
  }
}

void print_matrix(const FloydGraph *g) {
  printf("     ");
  for (int j = 0; j < V; ++j) {
    printf("%5d", j);
  }
  printf("\n");
  for (int i = 0; i < V; ++i) {
    printf("%3d  ", i);
    for (int j = 0; j < V; ++j) {
      if (g->dist[i][j] >= INF) {
        printf("%5s", "INF");
      } else {
        printf("%5d", g->dist[i][j]);
      }
    }
    printf("\n");
  }
}

int main(void) {
  FloydGraph g;
  graph_init(&g);

  graph_add_directed(&g, 0, 1, 5);
  graph_add_directed(&g, 0, 3, 10);
  graph_add_directed(&g, 1, 2, 3);
  graph_add_directed(&g, 2, 3, 1);
  graph_add_directed(&g, 3, 0, 2);

  floyd(&g);
  printf("Floyd 全源最短路径：\n");
  print_matrix(&g);
  return 0;
}
