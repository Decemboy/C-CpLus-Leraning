/*
 * 基数排序（LSD：最低位优先）
 *
 * 按个位、十位、百位……依次分配到 10 个桶中，再按桶顺序收集。
 * 每一轮分配和收集都是稳定的，最终整个序列有序。
 * 时间复杂度 O(d*(n+10))，d 为最大位数；空间 O(n+10)。
 * 适合非负整数；负数需要额外处理。
 */
#include <stdio.h>
#include <stdlib.h>

void print_array(const int *a, int n) {
  for (int i = 0; i < n; ++i) {
    printf("%d ", a[i]);
  }
  printf("\n");
}

int max_value(const int *a, int n) {
  int max = a[0];
  for (int i = 1; i < n; ++i) {
    if (a[i] > max) {
      max = a[i];
    }
  }
  return max;
}

void radix_sort(int *a, int n) {
  int max = max_value(a, n);
  int *output = (int *)malloc((size_t)n * sizeof(int));
  if (output == NULL) {
    return;
  }

  for (int exp = 1; max / exp > 0; exp *= 10) {
    int count[10] = {0};

    for (int i = 0; i < n; ++i) {
      int digit = (a[i] / exp) % 10;
      count[digit]++;
    }
    for (int i = 1; i < 10; ++i) {
      count[i] += count[i - 1];
    }
    /* 从后往前放，保证稳定 */
    for (int i = n - 1; i >= 0; --i) {
      int digit = (a[i] / exp) % 10;
      output[--count[digit]] = a[i];
    }
    for (int i = 0; i < n; ++i) {
      a[i] = output[i];
    }

    printf("按 %d 位排序：", exp);
    print_array(a, n);
  }

  free(output);
}

int main(void) {
  int a[] = {329, 457, 657, 839, 436, 720, 355, 12, 5};
  int n = (int)(sizeof(a) / sizeof(a[0]));

  printf("原数组：");
  print_array(a, n);
  radix_sort(a, n);
  printf("基数排序：");
  print_array(a, n);
  return 0;
}
