/*
 * 稀疏矩阵的三元组存储（行、列、值）
 *
 * 只保存非零元素，适合非零元素远少于总元素的情况。
 * 本文件演示：由二维数组创建三元组、打印、转置。
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct {
  int row;
  int col;
  int value;
} Triple;

typedef struct {
  Triple *items;
  int rows;
  int cols;
  int count;
} SparseMatrix;

int sparse_create(SparseMatrix *m, int rows, int cols, int dense[][5]) {
  if (m == NULL || rows <= 0 || cols <= 0) {
    return 0;
  }
  m->rows = rows;
  m->cols = cols;
  m->count = 0;
  m->items = (Triple *)malloc((size_t)rows * cols * sizeof(Triple));
  if (m->items == NULL) {
    return 0;
  }
  for (int i = 0; i < rows; ++i) {
    for (int j = 0; j < cols; ++j) {
      if (dense[i][j] != 0) {
        m->items[m->count++] = (Triple){i, j, dense[i][j]};
      }
    }
  }
  return 1;
}

void sparse_print(const SparseMatrix *m) {
  printf("rows=%d cols=%d count=%d\n", m->rows, m->cols, m->count);
  printf("row col value\n");
  for (int k = 0; k < m->count; ++k) {
    printf("%3d %3d %5d\n", m->items[k].row, m->items[k].col,
           m->items[k].value);
  }
}

SparseMatrix sparse_transpose(const SparseMatrix *m) {
  SparseMatrix t = {0};
  t.rows = m->cols;
  t.cols = m->rows;
  t.count = m->count;
  t.items = (Triple *)malloc((size_t)t.count * sizeof(Triple));
  if (t.items == NULL) {
    t.count = 0;
    return t;
  }

  int k = 0;
  for (int col = 0; col < m->cols; ++col) {
    for (int p = 0; p < m->count; ++p) {
      if (m->items[p].col == col) {
        t.items[k++] = (Triple){m->items[p].col, m->items[p].row,
                                m->items[p].value};
      }
    }
  }
  return t;
}

void sparse_destroy(SparseMatrix *m) {
  if (m != NULL) {
    free(m->items);
    m->items = NULL;
    m->count = 0;
  }
}

int main(void) {
  int dense[5][5] = {
      {0, 0, 3, 0, 0},
      {0, 0, 0, 0, 0},
      {4, 0, 0, 6, 0},
      {0, 0, 0, 0, 0},
      {0, 7, 0, 0, 8},
  };

  SparseMatrix m;
  if (!sparse_create(&m, 5, 5, dense)) {
    printf("创建失败\n");
    return 1;
  }

  printf("原矩阵三元组：\n");
  sparse_print(&m);

  SparseMatrix t = sparse_transpose(&m);
  printf("\n转置后三元组：\n");
  sparse_print(&t);

  sparse_destroy(&m);
  sparse_destroy(&t);
  return 0;
}
