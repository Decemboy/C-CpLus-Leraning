/*
 * 对称矩阵压缩存储
 *
 * 对称矩阵满足 a[i][j] == a[j][i]，只需保存下三角（含对角线）。
 * n 阶矩阵需要 n(n+1)/2 个元素，下标映射：
 *   i >= j：index = i*(i+1)/2 + j
 *   i <  j：交换 i、j 后套用上式
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct {
  int *data; /* 压缩后的一维数组 */
  int n;     /* 矩阵阶数 */
} SymMatrix;

int sym_init(SymMatrix *m, int n) {
  if (m == NULL || n <= 0) {
    return 0;
  }
  m->n = n;
  m->data = (int *)calloc((size_t)n * (n + 1) / 2, sizeof(int));
  return m->data != NULL;
}

static int sym_index(int i, int j) {
  if (i < j) {
    int t = i;
    i = j;
    j = t;
  }
  return i * (i + 1) / 2 + j;
}

int sym_set(SymMatrix *m, int i, int j, int value) {
  if (m == NULL || m->data == NULL || i < 0 || i >= m->n || j < 0 || j >= m->n) {
    return 0;
  }
  m->data[sym_index(i, j)] = value;
  return 1;
}

int sym_get(const SymMatrix *m, int i, int j) {
  if (m == NULL || m->data == NULL || i < 0 || i >= m->n || j < 0 || j >= m->n) {
    return 0;
  }
  return m->data[sym_index(i, j)];
}

void sym_print(const SymMatrix *m) {
  for (int i = 0; i < m->n; ++i) {
    for (int j = 0; j < m->n; ++j) {
      printf("%4d", sym_get(m, i, j));
    }
    printf("\n");
  }
}

void sym_destroy(SymMatrix *m) {
  if (m != NULL) {
    free(m->data);
    m->data = NULL;
    m->n = 0;
  }
}

int main(void) {
  SymMatrix m;
  if (!sym_init(&m, 5)) {
    printf("初始化失败\n");
    return 1;
  }

  /* 只写上三角，读取下三角时会自动映射到同一个存储位置 */
  for (int i = 0; i < 5; ++i) {
    for (int j = i; j < 5; ++j) {
      sym_set(&m, i, j, (i + 1) * 10 + (j + 1));
    }
  }

  printf("对称矩阵：\n");
  sym_print(&m);

  printf("\n压缩数组内容：");
  for (int k = 0; k < 5 * 6 / 2; ++k) {
    printf("%d ", m.data[k]);
  }
  printf("\n");

  printf("验证对称性：a[1][3]=%d, a[3][1]=%d\n", sym_get(&m, 1, 3),
         sym_get(&m, 3, 1));

  sym_destroy(&m);
  return 0;
}
