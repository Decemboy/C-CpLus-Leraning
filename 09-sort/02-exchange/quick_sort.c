/*
 * 交换类排序：快速排序
 *
 * 分治思想：
 *   1. 选一个基准 pivot（这里取区间最后一个元素）；
 *   2. 分区：比 pivot 小的放左边，大的放右边；
 *   3. 递归排序左右两个子区间。
 *
 * 平均 O(n log n)，最坏 O(n^2)（数组已有序且基准选得不好），
 * 不稳定排序。这里是 Lomuto 分区法。
 */
#include <stdio.h>

void print_array(const int *a, int n) {
  for (int i = 0; i < n; ++i) {
    printf("%d ", a[i]);
  }
  printf("\n");
}

static void swap(int *a, int *b) {
  int t = *a;
  *a = *b;
  *b = t;
}

/* 返回 pivot 最终位置 */
int partition(int *a, int low, int high) {
  int pivot = a[high];
  int i = low - 1;
  for (int j = low; j < high; ++j) {
    if (a[j] <= pivot) {
      i++;
      swap(&a[i], &a[j]);
    }
  }
  swap(&a[i + 1], &a[high]);
  return i + 1;
}

void quick_sort(int *a, int low, int high) {
  if (low >= high) {
    return;
  }
  int pivot_index = partition(a, low, high);
  quick_sort(a, low, pivot_index - 1);
  quick_sort(a, pivot_index + 1, high);
}

int main(void) {
  int a[] = {49, 38, 65, 97, 76, 13, 27, 49, 55, 4};
  int n = (int)(sizeof(a) / sizeof(a[0]));

  printf("原数组：");
  print_array(a, n);
  quick_sort(a, 0, n - 1);
  printf("快速排序：");
  print_array(a, n);
  return 0;
}
