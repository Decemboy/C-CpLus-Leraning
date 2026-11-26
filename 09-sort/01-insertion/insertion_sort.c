/*
 * 插入类排序：直接插入排序、折半插入排序
 *
 * 直接插入：把当前元素插入前面已经排好序的部分，平均 O(n^2)。
 * 折半插入：用二分查找确定插入位置，比较次数降到 O(n log n)，
 *           但移动元素仍是 O(n^2)，整体复杂度还是 O(n^2)。
 * 两者都是稳定排序。
 */
#include <stdio.h>

void print_array(const int *a, int n) {
  for (int i = 0; i < n; ++i) {
    printf("%d ", a[i]);
  }
  printf("\n");
}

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

void binary_insertion_sort(int *a, int n) {
  for (int i = 1; i < n; ++i) {
    int key = a[i];
    int low = 0;
    int high = i - 1;
    while (low <= high) {
      int mid = low + (high - low) / 2;
      if (a[mid] <= key) {
        low = mid + 1;
      } else {
        high = mid - 1;
      }
    }
    for (int j = i; j > low; --j) {
      a[j] = a[j - 1];
    }
    a[low] = key;
  }
}

int main(void) {
  int original[] = {49, 38, 65, 97, 76, 13, 27, 49, 55, 4};
  int n = (int)(sizeof(original) / sizeof(original[0]));

  int a[10];
  for (int i = 0; i < n; ++i) a[i] = original[i];

  printf("原数组：");
  print_array(a, n);

  insertion_sort(a, n);
  printf("直接插入排序：");
  print_array(a, n);

  for (int i = 0; i < n; ++i) a[i] = original[i];
  binary_insertion_sort(a, n);
  printf("折半插入排序：");
  print_array(a, n);

  return 0;
}
