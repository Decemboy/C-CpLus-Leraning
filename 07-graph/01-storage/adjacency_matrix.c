/*
 * 图的存储：邻接矩阵 —— 完整操作版
 * ------------------------------------------------------------
 * 用二维数组 matrix[i][j] 表示边：
 *   无权图：0/1
 *   带权图：权值，INF 表示不可达
 *
 * 优点：
 *   - 判断两点是否相邻 O(1)
 *   - 适合稠密图
 * 缺点：
 *   - 空间 O(n^2)
 *   - 稀疏图浪费空间
 *
 * 本文件还演示：
 *   增加/删除边、查询边、求度、DFS、BFS、连通分量计数
 */

#include <stdio.h>

#define MAX_V 10
#define INF 999999

typedef struct {
  int matrix[MAX_V][MAX_V];
  int n;
  int directed; /* 1 = 有向图，0 = 无向图 */
  int edge_count;
} MatrixGraph;

/* ------------------------- 初始化 ------------------------- */

void mg_init(MatrixGraph *g, int n, int directed) {
  g->n = n;
  g->directed = directed;
  g->edge_count = 0;
  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < n; ++j) {
      g->matrix[i][j] = (i == j) ? 0 : INF;
    }
  }
}

/* ------------------------- 边的操作 ------------------------- */

int mg_add_edge(MatrixGraph *g, int u, int v, int weight) {
  if (g == NULL || u < 0 || u >= g->n || v < 0 || v >= g->n || u == v) {
    return 0;
  }
  if (g->matrix[u][v] != INF) {
    return 0; /* 边已存在 */
  }
  g->matrix[u][v] = weight;
  if (!g->directed) {
    g->matrix[v][u] = weight;
  }
  g->edge_count++;
  return 1;
}

int mg_remove_edge(MatrixGraph *g, int u, int v) {
  if (g == NULL || u < 0 || u >= g->n || v < 0 || v >= g->n) {
    return 0;
  }
  if (g->matrix[u][v] == INF) {
    return 0;
  }
  g->matrix[u][v] = INF;
  if (!g->directed) {
    g->matrix[v][u] = INF;
  }
  g->edge_count--;
  return 1;
}

int mg_has_edge(const MatrixGraph *g, int u, int v) {
  if (g == NULL || u < 0 || u >= g->n || v < 0 || v >= g->n) {
    return 0;
  }
  return g->matrix[u][v] != INF;
}

/* 度：无向图返回度数；有向图返回出度，in_degree 返回入度 */
int mg_degree(const MatrixGraph *g, int v, int *in_degree) {
  if (g == NULL || v < 0 || v >= g->n) {
    return 0;
  }
  int out = 0, in = 0;
  for (int i = 0; i < g->n; ++i) {
    if (g->matrix[v][i] != INF && v != i) {
      out++;
    }
    if (g->matrix[i][v] != INF && i != v) {
      in++;
    }
  }
  if (in_degree != NULL) {
    *in_degree = in;
  }
  return g->directed ? out : out; /* 无向图 out == in */
}

/* ------------------------- 输出 ------------------------- */

void mg_print(const MatrixGraph *g) {
  printf("邻接矩阵（INF 表示无边）：\n");
  printf("     ");
  for (int j = 0; j < g->n; ++j) {
    printf("%4d", j);
  }
  printf("\n");
  for (int i = 0; i < g->n; ++i) {
    printf("%3d  ", i);
    for (int j = 0; j < g->n; ++j) {
      if (g->matrix[i][j] == INF) {
        printf(" INF");
      } else {
        printf("%4d", g->matrix[i][j]);
      }
    }
    printf("\n");
  }
  printf("顶点数=%d，边数=%d，%s图\n", g->n, g->edge_count,
         g->directed ? "有向" : "无向");
}

/* ------------------------- DFS / BFS ------------------------- */

static void dfs_visit(const MatrixGraph *g, int v, int visited[], int order[],
                      int *count) {
  visited[v] = 1;
  order[(*count)++] = v;
  for (int w = 0; w < g->n; ++w) {
    if (g->matrix[v][w] != INF && v != w && !visited[w]) {
      dfs_visit(g, w, visited, order, count);
    }
  }
}

void mg_dfs(const MatrixGraph *g, int start) {
  int visited[MAX_V] = {0};
  int order[MAX_V];
  int count = 0;
  if (start >= 0 && start < g->n) {
    dfs_visit(g, start, visited, order, &count);
  }
  printf("DFS（从 %d 开始）：", start);
  for (int i = 0; i < count; ++i) printf("%d ", order[i]);
  printf("\n");
}

void mg_bfs(const MatrixGraph *g, int start) {
  int visited[MAX_V] = {0};
  int queue[MAX_V];
  int front = 0, rear = 0;

  if (start < 0 || start >= g->n) {
    printf("起点非法\n");
    return;
  }
  visited[start] = 1;
  queue[rear++] = start;

  printf("BFS（从 %d 开始）：", start);
  while (front < rear) {
    int v = queue[front++];
    printf("%d ", v);
    for (int w = 0; w < g->n; ++w) {
      if (g->matrix[v][w] != INF && v != w && !visited[w]) {
        visited[w] = 1;
        queue[rear++] = w;
      }
    }
  }
  printf("\n");
}

/* 无向图连通分量计数 */
int mg_components(const MatrixGraph *g) {
  int visited[MAX_V] = {0};
  int count = 0;
  for (int v = 0; v < g->n; ++v) {
    if (!visited[v]) {
      int order[MAX_V];
      int reached = 0;
      dfs_visit(g, v, visited, order, &reached);
      count++;

      printf("  第 %d 个连通分量：", count);
      for (int i = 0; i < reached; ++i) printf("%d ", order[i]);
      printf("\n");
    }
  }
  return count;
}

/* ------------------------- 测试 ------------------------- */

int main(void) {
  MatrixGraph g;
  mg_init(&g, 6, 0); /* 6 个顶点，无向图 */

  int edges[][3] = {
      {0, 1, 6}, {0, 2, 1}, {0, 3, 5}, {1, 2, 5},
      {1, 4, 3}, {2, 3, 5}, {2, 4, 6}, {2, 5, 4},
      {3, 5, 2}, {4, 5, 6},
  };
  int m = (int)(sizeof(edges) / sizeof(edges[0]));
  for (int i = 0; i < m; ++i) {
    mg_add_edge(&g, edges[i][0], edges[i][1], edges[i][2]);
  }

  printf("=== 1. 邻接矩阵 ===\n");
  mg_print(&g);

  printf("\n=== 2. 查询边与度 ===\n");
  printf("0-1 有边：%s\n", mg_has_edge(&g, 0, 1) ? "是" : "否");
  printf("0-4 有边：%s\n", mg_has_edge(&g, 0, 4) ? "是" : "否");
  int in_degree = 0;
  printf("顶点 2 的度：%d\n", mg_degree(&g, 2, &in_degree));

  printf("\n=== 3. DFS 与 BFS ===\n");
  mg_dfs(&g, 0);
  mg_bfs(&g, 0);

  printf("\n=== 4. 删除边 0-3 ===\n");
  printf("删除：%s\n", mg_remove_edge(&g, 0, 3) ? "成功" : "失败");
  printf("再次删除：%s\n", mg_remove_edge(&g, 0, 3) ? "成功" : "失败");

  printf("\n=== 5. 连通分量 ===\n");
  printf("连通分量个数：%d\n", mg_components(&g));

  return 0;
}
