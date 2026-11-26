/*
 * 图的邻接表存储（有向带权图）
 *
 * 每个顶点维护一个出边链表；有向图只存出边，无向图每条边要存两次。
 * 优点：空间 O(V+E)，适合稀疏图；找某点的所有邻接点很方便。
 */
#include <stdio.h>
#include <stdlib.h>

#define V 5

typedef struct EdgeNode {
  int to;
  int weight;
  struct EdgeNode *next;
} EdgeNode;

typedef struct {
  EdgeNode *head;
  int out_degree;
  int in_degree;
} Vertex;

typedef struct {
  Vertex vertices[V];
} AdjListGraph;

void graph_init(AdjListGraph *g) {
  for (int i = 0; i < V; ++i) {
    g->vertices[i].head = NULL;
    g->vertices[i].out_degree = 0;
    g->vertices[i].in_degree = 0;
  }
}

int graph_add_edge(AdjListGraph *g, int from, int to, int weight) {
  if (from < 0 || from >= V || to < 0 || to >= V) {
    return 0;
  }
  EdgeNode *edge = (EdgeNode *)malloc(sizeof(EdgeNode));
  if (edge == NULL) {
    return 0;
  }
  edge->to = to;
  edge->weight = weight;
  edge->next = g->vertices[from].head; /* 头插，顺序不敏感 */
  g->vertices[from].head = edge;
  g->vertices[from].out_degree++;
  g->vertices[to].in_degree++;
  return 1;
}

void graph_print(const AdjListGraph *g) {
  for (int i = 0; i < V; ++i) {
    printf("%d (出度=%d, 入度=%d): ", i, g->vertices[i].out_degree,
           g->vertices[i].in_degree);
    for (const EdgeNode *p = g->vertices[i].head; p != NULL; p = p->next) {
      printf("-> %d(w=%d) ", p->to, p->weight);
    }
    printf("\n");
  }
}

void graph_destroy(AdjListGraph *g) {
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
  AdjListGraph g;
  graph_init(&g);

  graph_add_edge(&g, 0, 1, 4);
  graph_add_edge(&g, 0, 2, 2);
  graph_add_edge(&g, 1, 2, 1);
  graph_add_edge(&g, 1, 3, 5);
  graph_add_edge(&g, 2, 3, 8);
  graph_add_edge(&g, 3, 4, 2);

  printf("邻接表（有向图）：\n");
  graph_print(&g);

  graph_destroy(&g);
  return 0;
}
