/*
 * 归并排序：二路归并（递归实现）
 *
 * 分治：把数组分成左右两半，分别排序，再合并两个有序子数组。
 * 时间复杂度 O(n log n)，空间 O(n)，稳定排序。
 * 适合链表排序、外部排序，以及需要稳定性的场景。
 */
#include <stdio.h>
#include <stdlib.h>

void print_array(const int *a, int n) {
  for (int i = 0; i < n; ++i) {
    printf("%d ", a[i]);
  }
  printf("\n");
}

static void merge(int *a, int *temp, int left, int mid, int right) {
  int i = left;
  int j = mid + 1;
  int k = left;

  while (i <= mid && j <= right) {
    if (a[i] <= a[j]) {
      temp[k++] = a[i++];
    } else {
      temp[k++] = a[j++];
    }
  }
  while (i <= mid) {
    temp[k++] = a[i++];
  }
  while (j <= right) {
    temp[k++] = a[j++];
  }
  for (int p = left; p <= right; ++p) {
    a[p] = temp[p];
  }
}

static void merge_sort_recursive(int *a, int *temp, int left, int right) {
  if (left >= right) {
    return;
  }
  int mid = left + (right - left) / 2;
  merge_sort_recursive(a, temp, left, mid);
  merge_sort_recursive(a, temp, mid + 1, right);
  merge(a, temp, left, mid, right);
}

int merge_sort(int *a, int n) {
  int *temp = (int *)malloc((size_t)n * sizeof(int));
  if (temp == NULL) {
    return 0;
  }
  merge_sort_recursive(a, temp, 0, n - 1);
  free(temp);
  return 1;
}

int main(void) {
  int a[] = {49, 38, 65, 97, 76, 13, 27, 49, 55, 4};
  int n = (int)(sizeof(a) / sizeof(a[0]));

  printf("原数组：");
  print_array(a, n);
  if (!merge_sort(a, n)) {
    printf("内存分配失败\n");
    return 1;
  }
  printf("归并排序：");
  print_array(a, n);
  return 0;
}
