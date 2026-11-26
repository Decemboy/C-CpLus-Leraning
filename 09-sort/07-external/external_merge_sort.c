/*
 * 外部排序简介：多路平衡归并
 *
 * 外部排序处理的数据量大于内存，通常分两步：
 *   1. 置换-选择排序/内部排序生成若干有序归并段（run）；
 *   2. 对这些归并段做多路归并，直到得到完整有序文件。
 *
 * 本文件用内存中的 4 个有序段模拟“多路归并”，
 * 每轮从 4 个段头中选最小值输出。真正的外部排序会把段放在磁盘文件里。
 */
#include <stdio.h>

#define RUNS 4
#define RUN_LEN 4

void insertion_sort(int *a, int n) {
  for (int i = 1; i < n; ++i) {
    int key = a[i];
    int j = i - 1;
    while (j >= 0 && a[j] > key) {
      a[j + 1] = a[j];
      j--;
    }
    a[j + 1] = key;
  }
}

int main(void) {
  int data[RUNS * RUN_LEN] = {
      9, 3, 7, 1,
      8, 2, 6, 4,
      15, 11, 14, 10,
      13, 5, 12, 0,
  };

  int runs[RUNS][RUN_LEN];
  for (int r = 0; r < RUNS; ++r) {
    for (int j = 0; j < RUN_LEN; ++j) {
      runs[r][j] = data[r * RUN_LEN + j];
    }
    insertion_sort(runs[r], RUN_LEN);
  }

  printf("生成的 %d 个有序归并段：\n", RUNS);
  for (int r = 0; r < RUNS; ++r) {
    printf("  段%d：", r);
    for (int j = 0; j < RUN_LEN; ++j) {
      printf("%d ", runs[r][j]);
    }
    printf("\n");
  }

  int index[RUNS] = {0};
  int output[RUNS * RUN_LEN];
  int out_count = 0;

  while (out_count < RUNS * RUN_LEN) {
    int best_run = -1;
    int best_value = 0;
    for (int r = 0; r < RUNS; ++r) {
      if (index[r] < RUN_LEN) {
        int value = runs[r][index[r]];
        if (best_run == -1 || value < best_value) {
          best_run = r;
          best_value = value;
        }
      }
    }
    if (best_run == -1) {
      break;
    }
    output[out_count++] = best_value;
    index[best_run]++;
  }

  printf("\n多路归并结果：");
  for (int i = 0; i < out_count; ++i) {
    printf("%d ", output[i]);
  }
  printf("\n");
  return 0;
}
