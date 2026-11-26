/*
 * 有向图的十字链表存储
 *
 * 每条弧结点同时挂在两个链表中：
 *   next_out：同一个起点的下一条出弧
 *   next_in ：同一个终点的下一条入弧
 * 因此既能快速找某个顶点的所有出边，也能快速找所有入边。
 */
#include <stdio.h>
#include <stdlib.h>

#define V 4

typedef struct ArcNode {
  int from;
  int to;
  int weight;
  struct ArcNode *next_out;
  struct ArcNode *next_in;
} ArcNode;

typedef struct {
  ArcNode *first_out;
  ArcNode *first_in;
} Vertex;

typedef struct {
  Vertex vertices[V];
} CrossGraph;

void graph_init(CrossGraph *g) {
  for (int i = 0; i < V; ++i) {
    g->vertices[i].first_out = NULL;
    g->vertices[i].first_in = NULL;
  }
}

int graph_add_arc(CrossGraph *g, int from, int to, int weight) {
  if (from < 0 || from >= V || to < 0 || to >= V) {
    return 0;
  }
  ArcNode *arc = (ArcNode *)malloc(sizeof(ArcNode));
  if (arc == NULL) {
    return 0;
  }
  arc->from = from;
  arc->to = to;
  arc->weight = weight;

  arc->next_out = g->vertices[from].first_out;
  g->vertices[from].first_out = arc;

  arc->next_in = g->vertices[to].first_in;
  g->vertices[to].first_in = arc;
  return 1;
}

void graph_print(const CrossGraph *g) {
  for (int i = 0; i < V; ++i) {
    printf("顶点 %d\n", i);
    printf("  出弧：");
    for (const ArcNode *p = g->vertices[i].first_out; p != NULL;
         p = p->next_out) {
      printf("-> %d(w=%d) ", p->to, p->weight);
    }
    printf("\n  入弧：");
    for (const ArcNode *p = g->vertices[i].first_in; p != NULL;
         p = p->next_in) {
      printf("<-> %d(w=%d) ", p->from, p->weight);
    }
    printf("\n");
  }
}

void graph_destroy(CrossGraph *g) {
  for (int i = 0; i < V; ++i) {
    ArcNode *p = g->vertices[i].first_out;
    while (p != NULL) {
      ArcNode *next = p->next_out;
      free(p);
      p = next;
    }
  }
  for (int i = 0; i < V; ++i) {
    g->vertices[i].first_out = g->vertices[i].first_in = NULL;
  }
}

int main(void) {
  CrossGraph g;
  graph_init(&g);

  graph_add_arc(&g, 0, 1, 3);
  graph_add_arc(&g, 0, 2, 5);
  graph_add_arc(&g, 1, 2, 1);
  graph_add_arc(&g, 1, 3, 4);
  graph_add_arc(&g, 2, 3, 2);

  printf("有向图十字链表：\n");
  graph_print(&g);

  graph_destroy(&g);
  return 0;
}
