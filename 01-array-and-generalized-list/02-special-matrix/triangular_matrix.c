/*
 * 三角矩阵压缩存储
 *
 * 下三角矩阵（含对角线）需要 n(n+1)/2 个元素：
 *   i >= j：index = i*(i+1)/2 + j
 *   上三角部分统一存常量（这里用 0）
 *
 * 上三角矩阵按行优先存储：
 *   i <= j：index = i*n - i*(i-1)/2 + (j-i)
 *   下三角部分统一存常量。
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct {
  int *data;
  int n;
  int kind; /* 0 = 下三角，1 = 上三角 */
  int constant;
} TriMatrix;

int tri_init(TriMatrix *m, int n, int kind, int constant) {
  if (m == NULL || n <= 0) {
    return 0;
  }
  m->n = n;
  m->kind = kind;
  m->constant = constant;
  m->data = (int *)calloc((size_t)n * (n + 1) / 2, sizeof(int));
  return m->data != NULL;
}

static int lower_index(int i, int j) { return i * (i + 1) / 2 + j; }

static int upper_index(int i, int j, int n) {
  return i * n - i * (i - 1) / 2 + (j - i);
}

int tri_set(TriMatrix *m, int i, int j, int value) {
  if (m == NULL || m->data == NULL || i < 0 || i >= m->n || j < 0 || j >= m->n) {
    return 0;
  }
  if (m->kind == 0) { /* 下三角 */
    if (i >= j) {
      m->data[lower_index(i, j)] = value;
    }
  } else { /* 上三角 */
    if (i <= j) {
      m->data[upper_index(i, j, m->n)] = value;
    }
  }
  return 1;
}

int tri_get(const TriMatrix *m, int i, int j) {
  if (m == NULL || m->data == NULL || i < 0 || i >= m->n || j < 0 || j >= m->n) {
    return 0;
  }
  if (m->kind == 0) {
    return (i >= j) ? m->data[lower_index(i, j)] : m->constant;
  }
  return (i <= j) ? m->data[upper_index(i, j, m->n)] : m->constant;
}

void tri_print(const TriMatrix *m) {
  for (int i = 0; i < m->n; ++i) {
    for (int j = 0; j < m->n; ++j) {
      printf("%4d", tri_get(m, i, j));
    }
    printf("\n");
  }
}

void tri_destroy(TriMatrix *m) {
  if (m != NULL) {
    free(m->data);
    m->data = NULL;
    m->n = 0;
  }
}

int main(void) {
  TriMatrix lower, upper;

  if (!tri_init(&lower, 5, 0, 0) || !tri_init(&upper, 5, 1, 0)) {
    printf("初始化失败\n");
    return 1;
  }

  for (int i = 0; i < 5; ++i) {
    for (int j = 0; j <= i; ++j) {
      tri_set(&lower, i, j, (i + 1) * 10 + (j + 1));
    }
    for (int j = i; j < 5; ++j) {
      tri_set(&upper, i, j, (i + 1) * 10 + (j + 1));
    }
  }

  printf("下三角矩阵：\n");
  tri_print(&lower);
  printf("\n上三角矩阵：\n");
  tri_print(&upper);

  tri_destroy(&lower);
  tri_destroy(&upper);
  return 0;
}
