/*
 * 插入类排序：希尔排序（缩小增量排序）
 *
 * 先按较大的增量 gap 分组做插入排序，让元素快速接近最终位置；
 * 再不断缩小 gap，最后 gap = 1 时做一次普通插入排序。
 * 时间复杂度与增量序列有关，常用 n/2、n/4、...、1，平均约 O(n^1.3)。
 * 希尔排序是不稳定排序。
 */
#include <stdio.h>

void print_array(const int *a, int n) {
  for (int i = 0; i < n; ++i) {
    printf("%d ", a[i]);
  }
  printf("\n");
}

void shell_sort(int *a, int n) {
  for (int gap = n / 2; gap > 0; gap /= 2) {
    for (int i = gap; i < n; ++i) {
      int key = a[i];
      int j = i - gap;
      while (j >= 0 && a[j] > key) {
        a[j + gap] = a[j];
        j -= gap;
      }
      a[j + gap] = key;
    }
    printf("gap=%d：", gap);
    print_array(a, n);
  }
}

int main(void) {
  int a[] = {49, 38, 65, 97, 76, 13, 27, 49, 55, 4};
  int n = (int)(sizeof(a) / sizeof(a[0]));

  printf("原数组：");
  print_array(a, n);
  shell_sort(a, n);
  printf("最终结果：");
  print_array(a, n);
  return 0;
}
