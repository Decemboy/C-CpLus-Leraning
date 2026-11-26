/*
 * 交换类排序：冒泡排序（带优化）
 *
 * 每轮比较相邻元素，把较大的元素逐步“冒”到末尾。
 * 如果某一轮没有发生交换，说明数组已经有序，可以提前结束。
 * 最坏/平均 O(n^2)，最好 O(n)，稳定排序。
 */
#include <stdio.h>

void print_array(const int *a, int n) {
  for (int i = 0; i < n; ++i) {
    printf("%d ", a[i]);
  }
  printf("\n");
}

void bubble_sort(int *a, int n) {
  for (int i = 0; i < n - 1; ++i) {
    int swapped = 0;
    for (int j = 0; j < n - 1 - i; ++j) {
      if (a[j] > a[j + 1]) {
        int t = a[j];
        a[j] = a[j + 1];
        a[j + 1] = t;
        swapped = 1;
      }
    }
    printf("第 %d 轮：", i + 1);
    print_array(a, n);
    if (!swapped) {
      printf("本轮无交换，提前结束\n");
      break;
    }
  }
}

int main(void) {
  int a[] = {49, 38, 65, 97, 76, 13, 27, 49, 55, 4};
  int n = (int)(sizeof(a) / sizeof(a[0]));

  printf("原数组：");
  print_array(a, n);
  bubble_sort(a, n);
  printf("最终结果：");
  print_array(a, n);
  return 0;
}
