/*
 * 二维数组地址计算（行优先 / 列优先）
 *
 * 设二维数组 a[R][C]，每个元素占 size 字节：
 *   行优先：LOC(i,j) = base + (i * C + j) * size
 *   列优先：LOC(i,j) = base + (j * R + i) * size
 *
 * 本文件用同一块连续内存模拟二维数组，直接打印下标和偏移，
 * 方便对照公式理解“数组下标从 0 开始”带来的差异。
 */
#include <stddef.h>
#include <stdio.h>

#define R 3
#define C 4

int main(void) {
  int a[R][C];
  int value = 1;

  for (int i = 0; i < R; ++i) {
    for (int j = 0; j < C; ++j) {
      a[i][j] = value++;
    }
  }

  size_t base = (size_t)&a[0][0];
  size_t elem_size = sizeof(a[0][0]);

  printf("二维数组 a[%d][%d]，每个元素 %zu 字节\n", R, C, elem_size);
  printf("首地址 base = %p\n\n", (void *)base);

  printf("行优先（Row-major）:\n");
  for (int i = 0; i < R; ++i) {
    for (int j = 0; j < C; ++j) {
      size_t offset = (size_t)(i * C + j);
      printf("a[%d][%d] value=%-2d offset=%2zu address=%p\n", i, j, a[i][j],
             offset, (void *)(base + offset * elem_size));
    }
  }

  printf("\n列优先（Column-major）:\n");
  for (int i = 0; i < R; ++i) {
    for (int j = 0; j < C; ++j) {
      size_t offset = (size_t)(j * R + i);
      printf("a[%d][%d] value=%-2d offset=%2zu address=%p\n", i, j, a[i][j],
             offset, (void *)(base + offset * elem_size));
    }
  }

  return 0;
}
