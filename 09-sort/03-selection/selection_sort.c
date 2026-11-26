/*
 * 选择类排序：简单选择排序
 *
 * 每一轮在未排序区间中找到最小元素，和未排序区间的第一个元素交换。
 * 比较次数固定为 n(n-1)/2，交换次数最多 n-1。
 * 时间复杂度 O(n^2)，不稳定排序。
 */
#include <stdio.h>

void print_array(const int *a, int n) {
  for (int i = 0; i < n; ++i) {
    printf("%d ", a[i]);
  }
  printf("\n");
}

void selection_sort(int *a, int n) {
  for (int i = 0; i < n - 1; ++i) {
    int min_index = i;
    for (int j = i + 1; j < n; ++j) {
      if (a[j] < a[min_index]) {
        min_index = j;
      }
    }
    if (min_index != i) {
      int t = a[i];
      a[i] = a[min_index];
      a[min_index] = t;
    }
    printf("第 %d 轮：", i + 1);
    print_array(a, n);
  }
}

int main(void) {
  int a[] = {49, 38, 65, 97, 76, 13, 27, 49, 55, 4};
  int n = (int)(sizeof(a) / sizeof(a[0]));

  printf("原数组：");
  print_array(a, n);
  selection_sort(a, n);
  printf("最终结果：");
  print_array(a, n);
  return 0;
}
