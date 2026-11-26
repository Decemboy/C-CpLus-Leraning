/*
 * 图的遍历：DFS（递归 + 非递归）与 BFS
 *
 * DFS 用栈（递归调用栈或显式栈），BFS 用队列。
 * 本文件还演示用 DFS 统计连通分量个数。
 */
#include <stdio.h>
#include <stdlib.h>

#define V 6

typedef struct EdgeNode {
  int to;
  int weight;
  struct EdgeNode *next;
} EdgeNode;

typedef struct {
  EdgeNode *head;
} Vertex;

typedef struct {
  Vertex vertices[V];
} Graph;

void graph_init(Graph *g) {
  for (int i = 0; i < V; ++i) {
    g->vertices[i].head = NULL;
  }
}

int graph_add_edge(Graph *g, int u, int v, int weight) {
  if (u < 0 || u >= V || v < 0 || v >= V) {
    return 0;
  }
  EdgeNode *a = (EdgeNode *)malloc(sizeof(EdgeNode));
  EdgeNode *b = (EdgeNode *)malloc(sizeof(EdgeNode));
  if (a == NULL || b == NULL) {
    free(a);
    free(b);
    return 0;
  }
  a->to = v;
  a->weight = weight;
  a->next = g->vertices[u].head;
  g->vertices[u].head = a;

  b->to = u;
  b->weight = weight;
  b->next = g->vertices[v].head;
  g->vertices[v].head = b;
  return 1;
}

void dfs_recursive(const Graph *g, int v, int visited[V]) {
  visited[v] = 1;
  printf("%d ", v);
  for (const EdgeNode *p = g->vertices[v].head; p != NULL; p = p->next) {
    if (!visited[p->to]) {
      dfs_recursive(g, p->to, visited);
    }
  }
}

void dfs_iterative(const Graph *g, int start, int visited[V]) {
  int stack[V * 4];
  int top = 0;
  stack[top++] = start;

  while (top > 0) {
    int v = stack[--top];
    if (visited[v]) {
      continue;
    }
    visited[v] = 1;
    printf("%d ", v);
    for (const EdgeNode *p = g->vertices[v].head; p != NULL; p = p->next) {
      if (!visited[p->to]) {
        stack[top++] = p->to;
      }
    }
  }
}

void bfs(const Graph *g, int start, int visited[V]) {
  int queue[V * 4];
  int front = 0, rear = 0;
  visited[start] = 1;
  queue[rear++] = start;

  while (front < rear) {
    int v = queue[front++];
    printf("%d ", v);
    for (const EdgeNode *p = g->vertices[v].head; p != NULL; p = p->next) {
      if (!visited[p->to]) {
        visited[p->to] = 1;
        queue[rear++] = p->to;
      }
    }
  }
}

int count_components(const Graph *g) {
  int visited[V] = {0};
  int count = 0;
  for (int v = 0; v < V; ++v) {
    if (!visited[v]) {
      count++;
      dfs_recursive(g, v, visited);
      printf("| ");
    }
  }
  return count;
}

void graph_destroy(Graph *g) {
  for (int i = 0; i < V; ++i) {
    EdgeNode *p = g->vertices[i].head;
    while (p != NULL) {
      EdgeNode *next = p->next;
      free(p);
      p = next;
    }
    g->vertices[i].head = NULL;
  }
}

int main(void) {
  Graph g;
  graph_init(&g);

  graph_add_edge(&g, 0, 1, 1);
  graph_add_edge(&g, 0, 2, 1);
  graph_add_edge(&g, 1, 2, 1);
  graph_add_edge(&g, 1, 3, 1);
  graph_add_edge(&g, 2, 4, 1);
  graph_add_edge(&g, 3, 4, 1);
  /* 顶点 5 是孤立点，用来演示连通分量 */

  int visited[V];

  for (int i = 0; i < V; ++i) visited[i] = 0;
  printf("DFS 递归：");
  dfs_recursive(&g, 0, visited);
  printf("\n");

  for (int i = 0; i < V; ++i) visited[i] = 0;
  printf("DFS 非递归：");
  dfs_iterative(&g, 0, visited);
  printf("\n");

  for (int i = 0; i < V; ++i) visited[i] = 0;
  printf("BFS：");
  bfs(&g, 0, visited);
  printf("\n");

  printf("连通分量：%d 个（按分量分组：", count_components(&g));
  printf("）\n");

  graph_destroy(&g);
  return 0;
}
