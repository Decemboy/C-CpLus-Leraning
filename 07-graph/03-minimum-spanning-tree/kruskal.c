/*
 * 最小生成树：Kruskal 算法（边排序 + 并查集）
 *
 * 把所有边按权值从小到大排序，依次尝试加入：
 *   如果两个端点不在同一个连通分量，就选这条边并合并集合；
 *   否则会形成环，跳过。
 * 适合稀疏图，复杂度主要取决于排序 O(E log E)。
 */
#include <stdio.h>
#include <stdlib.h>

#define V 6
#define E 10

typedef struct {
  int u;
  int v;
  int weight;
} Edge;

typedef struct {
  int parent[V];
  int rank[V];
} DSU;

void dsu_init(DSU *dsu) {
  for (int i = 0; i < V; ++i) {
    dsu->parent[i] = i;
    dsu->rank[i] = 0;
  }
}

int dsu_find(DSU *dsu, int x) {
  if (dsu->parent[x] != x) {
    dsu->parent[x] = dsu_find(dsu, dsu->parent[x]);
  }
  return dsu->parent[x];
}

int dsu_union(DSU *dsu, int a, int b) {
  int ra = dsu_find(dsu, a);
  int rb = dsu_find(dsu, b);
  if (ra == rb) {
    return 0;
  }
  if (dsu->rank[ra] < dsu->rank[rb]) {
    dsu->parent[ra] = rb;
  } else if (dsu->rank[ra] > dsu->rank[rb]) {
    dsu->parent[rb] = ra;
  } else {
    dsu->parent[rb] = ra;
    dsu->rank[ra]++;
  }
  return 1;
}

int cmp_edge(const void *a, const void *b) {
  const Edge *ea = (const Edge *)a;
  const Edge *eb = (const Edge *)b;
  return ea->weight - eb->weight;
}

void kruskal(Edge edges[], int n) {
  qsort(edges, (size_t)n, sizeof(Edge), cmp_edge);

  DSU dsu;
  dsu_init(&dsu);
  int total = 0;
  int chosen = 0;

  printf("Kruskal 选边：\n");
  for (int i = 0; i < n && chosen < V - 1; ++i) {
    if (dsu_union(&dsu, edges[i].u, edges[i].v)) {
      printf("  %d - %d  weight=%d\n", edges[i].u, edges[i].v, edges[i].weight);
      total += edges[i].weight;
      chosen++;
    }
  }

  if (chosen != V - 1) {
    printf("图不连通，无法生成完整生成树\n");
  } else {
    printf("最小生成树总权值：%d\n", total);
  }
}

int main(void) {
  Edge edges[E] = {
      {0, 1, 6}, {0, 2, 1}, {0, 3, 5}, {1, 2, 5}, {1, 4, 3},
      {2, 3, 5}, {2, 4, 6}, {2, 5, 4}, {3, 5, 2}, {4, 5, 6},
  };

  kruskal(edges, E);
  return 0;
}
