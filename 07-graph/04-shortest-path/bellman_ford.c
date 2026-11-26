/*
 * 单源最短路径：Bellman-Ford 算法（允许负权边）
 *
 * 对每条边执行 V-1 轮松弛。如果第 V 轮还能松弛成功，
 * 说明存在从源点可达的负权回路。
 * 复杂度 O(V*E)，适合稀疏图、带负权边的图。
 */
#include <stdio.h>

#define V 5
#define E 10
#define INF 1000000

typedef struct {
  int u;
  int v;
  int weight;
} Edge;

int bellman_ford(int start, const Edge edges[], int edge_count, int dist[]) {
  for (int i = 0; i < V; ++i) {
    dist[i] = INF;
  }
  dist[start] = 0;

  for (int round = 0; round < V - 1; ++round) {
    int changed = 0;
    for (int i = 0; i < edge_count; ++i) {
      if (dist[edges[i].u] < INF &&
          dist[edges[i].u] + edges[i].weight < dist[edges[i].v]) {
        dist[edges[i].v] = dist[edges[i].u] + edges[i].weight;
        changed = 1;
      }
    }
    if (!changed) {
      break; /* 提前收敛 */
    }
  }

  /* 第 V 轮检测负权回路 */
  for (int i = 0; i < edge_count; ++i) {
    if (dist[edges[i].u] < INF &&
        dist[edges[i].u] + edges[i].weight < dist[edges[i].v]) {
      return 0;
    }
  }
  return 1;
}

int main(void) {
  Edge edges[E] = {
      {0, 1, 6},  {0, 2, 7}, {1, 2, 8},  {1, 3, 5}, {1, 4, -4},
      {2, 3, -3}, {2, 4, 9}, {3, 1, -2}, {4, 0, 2}, {4, 3, 7},
  };

  int dist[V];
  if (!bellman_ford(0, edges, E, dist)) {
    printf("存在从源点可达的负权回路\n");
    return 0;
  }

  printf("Bellman-Ford 从 0 出发的最短距离：\n");
  for (int i = 0; i < V; ++i) {
    if (dist[i] >= INF) {
      printf("  -> %d：不可达\n", i);
    } else {
      printf("  -> %d：%d\n", i, dist[i]);
    }
  }
  return 0;
}
