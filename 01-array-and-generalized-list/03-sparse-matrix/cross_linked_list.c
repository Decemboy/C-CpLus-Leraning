/*
 * 稀疏矩阵的十字链表存储（有向图式的二维链表）
 *
 * 每个非零元素同时挂在“行链表”和“列链表”上：
 *   right：同一行的下一个非零元素
 *   down ：同一列的下一个非零元素
 * 适合非零元素动态变化、需要按行/按列访问的场景。
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct OLNode {
  int row;
  int col;
  int value;
  struct OLNode *right;
  struct OLNode *down;
} OLNode, *OLink;

typedef struct {
  OLink *row_heads;
  OLink *col_heads;
  int rows;
  int cols;
  int count;
} CrossList;

typedef struct {
  int row;
  int col;
  int value;
} Triple;

int cross_create(CrossList *m, int rows, int cols, const Triple *triples,
                 int count) {
  if (m == NULL || rows <= 0 || cols <= 0) {
    return 0;
  }
  m->rows = rows;
  m->cols = cols;
  m->count = 0;
  m->row_heads = (OLink *)calloc((size_t)rows, sizeof(OLink));
  m->col_heads = (OLink *)calloc((size_t)cols, sizeof(OLink));
  if (m->row_heads == NULL || m->col_heads == NULL) {
    free(m->row_heads);
    free(m->col_heads);
    m->row_heads = m->col_heads = NULL;
    return 0;
  }

  for (int k = 0; k < count; ++k) {
    int r = triples[k].row;
    int c = triples[k].col;
    if (r < 0 || r >= rows || c < 0 || c >= cols) {
      continue;
    }

    OLNode *node = (OLNode *)malloc(sizeof(OLNode));
    if (node == NULL) {
      return 0;
    }
    node->row = r;
    node->col = c;
    node->value = triples[k].value;
    node->right = node->down = NULL;

    /* 按列号递增插入行链表 */
    OLink *p = &m->row_heads[r];
    while (*p != NULL && (*p)->col < c) {
      p = &(*p)->right;
    }
    node->right = *p;
    *p = node;

    /* 按行号递增插入列链表 */
    p = &m->col_heads[c];
    while (*p != NULL && (*p)->row < r) {
      p = &(*p)->down;
    }
    node->down = *p;
    *p = node;

    m->count++;
  }
  return 1;
}

void cross_print(const CrossList *m) {
  printf("十字链表按行输出：\n");
  for (int i = 0; i < m->rows; ++i) {
    OLink p = m->row_heads[i];
    for (int j = 0; j < m->cols; ++j) {
      if (p != NULL && p->col == j) {
        printf("%4d", p->value);
        p = p->right;
      } else {
        printf("%4d", 0);
      }
    }
    printf("\n");
  }
}

void cross_destroy(CrossList *m) {
  if (m == NULL) {
    return;
  }
  for (int i = 0; i < m->rows; ++i) {
    OLink p = m->row_heads[i];
    while (p != NULL) {
      OLink next = p->right;
      free(p);
      p = next;
    }
  }
  free(m->row_heads);
  free(m->col_heads);
  m->row_heads = m->col_heads = NULL;
  m->count = 0;
}

int main(void) {
  Triple triples[] = {
      {0, 2, 3}, {2, 0, 4}, {2, 3, 6}, {4, 1, 7}, {4, 4, 8},
  };
  CrossList m;
  if (!cross_create(&m, 5, 5, triples, (int)(sizeof(triples) / sizeof(triples[0])))) {
    printf("创建失败\n");
    return 1;
  }

  cross_print(&m);
  printf("非零元素个数：%d\n", m.count);
  cross_destroy(&m);
  return 0;
}
