/*
 * 图的存储：邻接表 —— 完整操作版
 * ------------------------------------------------------------
 * 每个顶点挂一条边链表：
 *   head[0] -> (1,w) -> (2,w) -> NULL
 *   head[1] -> (3,w) -> NULL
 *
 * 优点：
 *   - 空间 O(n + e)，适合稀疏图
 *   - 遍历一个顶点的所有邻接点很方便
 * 缺点：
 *   - 判断 u、v 是否相邻需要遍历链表
 *   - 有向图求入度不如邻接矩阵方便
 *
 * 本文件实现：
 *   有向带权图：加边、删边、查边、出度/入度、打印、DFS、BFS、销毁
 */

#include <stdio.h>
#include <stdlib.h>

#define MAX_V 10

typedef struct EdgeNode {
  int to;
  int weight;
  struct EdgeNode *next;
} EdgeNode;

typedef struct {
  EdgeNode *head[MAX_V];
  int n;
  int directed;
  int edge_count;
} ListGraph;

/* ------------------------- 初始化与销毁 ------------------------- */

void lg_init(ListGraph *g, int n, int directed) {
  g->n = n;
  g->directed = directed;
  g->edge_count = 0;
  for (int i = 0; i < n; ++i) {
    g->head[i] = NULL;
  }
}

void lg_destroy(ListGraph *g) {
  if (g == NULL) return;
  for (int i = 0; i < g->n; ++i) {
    EdgeNode *cur = g->head[i];
    while (cur != NULL) {
      EdgeNode *next = cur->next;
      free(cur);
      cur = next;
    }
    g->head[i] = NULL;
  }
  g->edge_count = 0;
}

/* ------------------------- 边操作 ------------------------- */

static EdgeNode *lg_find_edge(const ListGraph *g, int u, int v) {
  for (EdgeNode *cur = g->head[u]; cur != NULL; cur = cur->next) {
    if (cur->to == v) return cur;
  }
  return NULL;
}

int lg_add_edge(ListGraph *g, int u, int v, int weight) {
  if (g == NULL || u < 0 || u >= g->n || v < 0 || v >= g->n || u == v) {
    return 0;
  }
  if (lg_find_edge(g, u, v) != NULL) {
    return 0; /* 不允许重复边 */
  }
  EdgeNode *node = (EdgeNode *)malloc(sizeof(EdgeNode));
  if (node == NULL) return 0;
  node->to = v;
  node->weight = weight;
  node->next = g->head[u];
  g->head[u] = node;
  g->edge_count++;

  if (!g->directed) {
    EdgeNode *back = (EdgeNode *)malloc(sizeof(EdgeNode));
    if (back == NULL) {
      /* 回滚已插入的边 */
      g->head[u] = node->next;
      free(node);
      g->edge_count--;
      return 0;
    }
    back->to = u;
    back->weight = weight;
    back->next = g->head[v];
    g->head[v] = back;
  }
  return 1;
}

int lg_remove_edge(ListGraph *g, int u, int v) {
  if (g == NULL || u < 0 || u >= g->n || v < 0 || v >= g->n) {
    return 0;
  }
  EdgeNode **link = &g->head[u];
  while (*link != NULL) {
    if ((*link)->to == v) {
      EdgeNode *target = *link;
      *link = target->next;
      free(target);
      g->edge_count--;

      if (!g->directed) {
        EdgeNode **back_link = &g->head[v];
        while (*back_link != NULL) {
          if ((*back_link)->to == u) {
            EdgeNode *back_target = *back_link;
            *back_link = back_target->next;
            free(back_target);
            break;
          }
          back_link = &(*back_link)->next;
        }
      }
      return 1;
    }
    link = &(*link)->next;
  }
  return 0;
}

int lg_has_edge(const ListGraph *g, int u, int v) {
  return lg_find_edge(g, u, v) != NULL;
}

/* 出度、入度 */
int lg_out_degree(const ListGraph *g, int v) {
  int count = 0;
  for (EdgeNode *cur = g->head[v]; cur != NULL; cur = cur->next) count++;
  return count;
}

int lg_in_degree(const ListGraph *g, int v) {
  int count = 0;
  for (int u = 0; u < g->n; ++u) {
    if (lg_find_edge(g, u, v) != NULL) count++;
  }
  return count;
}

/* ------------------------- 打印 ------------------------- */

void lg_print(const ListGraph *g) {
  printf("邻接表（%s图，顶点数=%d，边数=%d）：\n",
         g->directed ? "有向" : "无向", g->n, g->edge_count);
  for (int u = 0; u < g->n; ++u) {
    printf("  %d", u);
    for (EdgeNode *cur = g->head[u]; cur != NULL; cur = cur->next) {
      printf(" -> %d(w=%d)", cur->to, cur->weight);
    }
    printf(" -> NULL\n");
  }
}

/* ------------------------- DFS / BFS ------------------------- */

static void dfs_visit(const ListGraph *g, int v, int visited[], int order[],
                      int *count) {
  visited[v] = 1;
  order[(*count)++] = v;
  for (EdgeNode *cur = g->head[v]; cur != NULL; cur = cur->next) {
    if (!visited[cur->to]) {
      dfs_visit(g, cur->to, visited, order, count);
    }
  }
}

void lg_dfs(const ListGraph *g, int start) {
  int visited[MAX_V] = {0};
  int order[MAX_V];
  int count = 0;
  if (start < 0 || start >= g->n) {
    printf("起点非法\n");
    return;
  }
  dfs_visit(g, start, visited, order, &count);
  printf("DFS（从 %d 开始）：", start);
  for (int i = 0; i < count; ++i) printf("%d ", order[i]);
  printf("\n");
}

void lg_bfs(const ListGraph *g, int start) {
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
    for (EdgeNode *cur = g->head[v]; cur != NULL; cur = cur->next) {
      if (!visited[cur->to]) {
        visited[cur->to] = 1;
        queue[rear++] = cur->to;
      }
    }
  }
  printf("\n");
}

/* ------------------------- 测试 ------------------------- */

int main(void) {
  ListGraph g;
  lg_init(&g, 6, 1); /* 6 个顶点，有向图 */

  int edges[][3] = {
      {0, 1, 4}, {0, 2, 2}, {1, 3, 5},
      {2, 3, 1}, {3, 4, 3}, {4, 5, 2},
  };
  int m = (int)(sizeof(edges) / sizeof(edges[0]));
  for (int i = 0; i < m; ++i) {
    lg_add_edge(&g, edges[i][0], edges[i][1], edges[i][2]);
  }

  printf("=== 1. 邻接表 ===\n");
  lg_print(&g);

  printf("\n=== 2. 查询边与度 ===\n");
  printf("0->1 有边：%s\n", lg_has_edge(&g, 0, 1) ? "是" : "否");
  printf("1->0 有边：%s\n", lg_has_edge(&g, 1, 0) ? "是" : "否");
  printf("顶点 0：出度=%d，入度=%d\n", lg_out_degree(&g, 0),
         lg_in_degree(&g, 0));
  printf("顶点 3：出度=%d，入度=%d\n", lg_out_degree(&g, 3),
         lg_in_degree(&g, 3));

  printf("\n=== 3. DFS 与 BFS ===\n");
  lg_dfs(&g, 0);
  lg_bfs(&g, 0);

  printf("\n=== 4. 删除边 0->2 ===\n");
  printf("删除：%s\n", lg_remove_edge(&g, 0, 2) ? "成功" : "失败");
  printf("再次删除：%s\n", lg_remove_edge(&g, 0, 2) ? "成功" : "失败");
  lg_print(&g);

  printf("\n=== 5. 删除后遍历 ===\n");
  lg_dfs(&g, 0);
  lg_bfs(&g, 0);

  lg_destroy(&g);
  return 0;
}
