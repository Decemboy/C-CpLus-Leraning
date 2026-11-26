/*
 * 拓扑排序：Kahn 算法（基于入度 + 队列）
 *
 * 每次输出一个入度为 0 的顶点，并把它的所有后继入度减 1。
 * 如果最终输出的顶点数小于 V，说明图中存在环。
 * 典型应用：课程先修关系、任务调度、编译依赖。
 */
#include <stdio.h>
#include <stdlib.h>

#define V 6

typedef struct EdgeNode {
  int to;
  struct EdgeNode *next;
} EdgeNode;

typedef struct {
  EdgeNode *head;
  int indegree;
} Vertex;

typedef struct {
  Vertex vertices[V];
} Graph;

void graph_init(Graph *g) {
  for (int i = 0; i < V; ++i) {
    g->vertices[i].head = NULL;
    g->vertices[i].indegree = 0;
  }
}

void graph_add_edge(Graph *g, int from, int to) {
  EdgeNode *edge = (EdgeNode *)malloc(sizeof(EdgeNode));
  if (edge == NULL) {
    return;
  }
  edge->to = to;
  edge->next = g->vertices[from].head;
  g->vertices[from].head = edge;
  g->vertices[to].indegree++;
}

int topological_sort(Graph *g) {
  int queue[V];
  int front = 0, rear = 0;
  int order[V];
  int count = 0;

  for (int i = 0; i < V; ++i) {
    if (g->vertices[i].indegree == 0) {
      queue[rear++] = i;
    }
  }

  while (front < rear) {
    int u = queue[front++];
    order[count++] = u;
    for (const EdgeNode *p = g->vertices[u].head; p != NULL; p = p->next) {
      if (--g->vertices[p->to].indegree == 0) {
        queue[rear++] = p->to;
      }
    }
  }

  printf("拓扑序列：");
  for (int i = 0; i < count; ++i) {
    printf("%d ", order[i]);
  }
  printf("\n");

  if (count != V) {
    printf("图中存在环，无法完成拓扑排序\n");
    return 0;
  }
  return 1;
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

  graph_add_edge(&g, 0, 1);
  graph_add_edge(&g, 0, 2);
  graph_add_edge(&g, 1, 3);
  graph_add_edge(&g, 2, 3);
  graph_add_edge(&g, 3, 4);
  graph_add_edge(&g, 2, 5);
  graph_add_edge(&g, 4, 5);

  topological_sort(&g);
  graph_destroy(&g);
  return 0;
}
