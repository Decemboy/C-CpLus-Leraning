/*
 * 关键路径（AOE 网）
 *
 * AOE 网：顶点表示事件，有向边表示活动，边权表示活动持续时间。
 *   事件最早发生时间 ve：从源点正向递推，取所有前驱的最大值。
 *   事件最迟发生时间 vl：从汇点反向递推，取所有后继的最小值。
 *   活动最早开始 e = ve[u]
 *   活动最迟开始 l = vl[v] - weight
 *   e == l 的活动就是关键活动，它们组成关键路径。
 */
#include <stdio.h>
#include <stdlib.h>

#define V 6

typedef struct {
  int u;
  int v;
  int weight;
} Edge;

int main(void) {
  Edge edges[] = {
      {0, 1, 3}, {0, 2, 2}, {1, 3, 2}, {2, 3, 4},
      {3, 4, 3}, {2, 5, 3}, {4, 5, 2},
  };
  int edge_count = (int)(sizeof(edges) / sizeof(edges[0]));

  int indegree[V] = {0};
  for (int i = 0; i < edge_count; ++i) {
    indegree[edges[i].v]++;
  }

  /* 拓扑排序，得到正向递推顺序 */
  int queue[V];
  int front = 0, rear = 0;
  int topo[V];
  int count = 0;
  for (int i = 0; i < V; ++i) {
    if (indegree[i] == 0) {
      queue[rear++] = i;
    }
  }
  while (front < rear) {
    int u = queue[front++];
    topo[count++] = u;
    for (int i = 0; i < edge_count; ++i) {
      if (edges[i].u == u && --indegree[edges[i].v] == 0) {
        queue[rear++] = edges[i].v;
      }
    }
  }

  if (count != V) {
    printf("AOE 网存在环，无法计算关键路径\n");
    return 0;
  }

  int ve[V] = {0};
  for (int i = 0; i < V; ++i) {
    int u = topo[i];
    for (int j = 0; j < edge_count; ++j) {
      if (edges[j].u == u && ve[u] + edges[j].weight > ve[edges[j].v]) {
        ve[edges[j].v] = ve[u] + edges[j].weight;
      }
    }
  }

  int finish = ve[topo[V - 1]];
  int vl[V];
  for (int i = 0; i < V; ++i) {
    vl[i] = finish;
  }
  for (int i = V - 1; i >= 0; --i) {
    int u = topo[i];
    for (int j = 0; j < edge_count; ++j) {
      if (edges[j].u == u && vl[edges[j].v] - edges[j].weight < vl[u]) {
        vl[u] = vl[edges[j].v] - edges[j].weight;
      }
    }
  }

  printf("事件最早/最迟时间：\n");
  for (int i = 0; i < V; ++i) {
    printf("  事件%d：ve=%d vl=%d\n", i, ve[i], vl[i]);
  }

  printf("\n关键活动：\n");
  for (int i = 0; i < edge_count; ++i) {
    int early = ve[edges[i].u];
    int late = vl[edges[i].v] - edges[i].weight;
    if (early == late) {
      printf("  %d -> %d  weight=%d  (e=%d, l=%d)\n", edges[i].u,
             edges[i].v, edges[i].weight, early, late);
    }
  }
  printf("关键路径长度：%d\n", finish);

  return 0;
}
