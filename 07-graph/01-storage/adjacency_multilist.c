/*
 * 无向图的邻接多重表存储
 *
 * 每条无向边只存一个边结点，同时挂在两个顶点的边链表上：
 *   ilink：同一 ivex 顶点的下一条边
 *   jlink：同一 jvex 顶点的下一条边
 *
 * 与邻接表相比，找某条边的两个端点、删除边更方便，适合无向图。
 */
#include <stdio.h>
#include <stdlib.h>

#define V 4

typedef struct EdgeNode {
  int ivex;
  int jvex;
  int weight;
  struct EdgeNode *ilink;
  struct EdgeNode *jlink;
  struct EdgeNode *owner_next; /* 仅用于统一释放，不参与图结构 */
} EdgeNode;

typedef struct {
  EdgeNode *first_edge;
} Vertex;

typedef struct {
  Vertex vertices[V];
  EdgeNode *all_edges;
} MultiListGraph;

void graph_init(MultiListGraph *g) {
  for (int i = 0; i < V; ++i) {
    g->vertices[i].first_edge = NULL;
  }
  g->all_edges = NULL;
}

int graph_add_edge(MultiListGraph *g, int u, int v, int weight) {
  if (u < 0 || u >= V || v < 0 || v >= V) {
    return 0;
  }
  EdgeNode *edge = (EdgeNode *)malloc(sizeof(EdgeNode));
  if (edge == NULL) {
    return 0;
  }
  edge->ivex = u;
  edge->jvex = v;
  edge->weight = weight;

  edge->ilink = g->vertices[u].first_edge;
  g->vertices[u].first_edge = edge;

  edge->jlink = g->vertices[v].first_edge;
  g->vertices[v].first_edge = edge;

  edge->owner_next = g->all_edges;
  g->all_edges = edge;
  return 1;
}

static int other_vertex(const EdgeNode *edge, int v) {
  return edge->ivex == v ? edge->jvex : edge->ivex;
}

void graph_print_vertex(const MultiListGraph *g, int v) {
  printf("顶点 %d 的邻边：", v);
  for (const EdgeNode *p = g->vertices[v].first_edge; p != NULL;) {
    printf("%d(w=%d) ", other_vertex(p, v), p->weight);
    p = (p->ivex == v) ? p->ilink : p->jlink;
  }
  printf("\n");
}

void graph_destroy(MultiListGraph *g) {
  EdgeNode *p = g->all_edges;
  while (p != NULL) {
    EdgeNode *next = p->owner_next;
    free(p);
    p = next;
  }
  g->all_edges = NULL;
  for (int v = 0; v < V; ++v) {
    g->vertices[v].first_edge = NULL;
  }
}

int main(void) {
  MultiListGraph g;
  graph_init(&g);

  graph_add_edge(&g, 0, 1, 4);
  graph_add_edge(&g, 0, 2, 2);
  graph_add_edge(&g, 1, 2, 1);
  graph_add_edge(&g, 1, 3, 5);
  graph_add_edge(&g, 2, 3, 8);

  printf("无向图邻接多重表：\n");
  for (int v = 0; v < V; ++v) {
    graph_print_vertex(&g, v);
  }

  graph_destroy(&g);
  return 0;
}
