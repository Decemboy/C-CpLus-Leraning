/*
 * 选择类排序：堆排序（大顶堆）
 *
 * 1. 把数组看成完全二叉树，从最后一个非叶结点开始向下调整，建大顶堆；
 * 2. 每次把堆顶（最大值）和末尾交换，堆大小减 1；
 * 3. 对新堆顶再做一次向下调整。
 *
 * 时间复杂度 O(n log n)，空间 O(1)，不稳定排序。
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

/* 向下调整：以 index 为根的子树满足大顶堆性质 */
static void sift_down(int *a, int n, int index) {
  while (1) {
    int left = index * 2 + 1;
    int right = left + 1;
    int largest = index;
    if (left < n && a[left] > a[largest]) {
      largest = left;
    }
    if (right < n && a[right] > a[largest]) {
      largest = right;
    }
    if (largest == index) {
      break;
    }
    swap(&a[index], &a[largest]);
    index = largest;
  }
}

void heap_sort(int *a, int n) {
  /* 建堆：从最后一个非叶结点开始 */
  for (int i = n / 2 - 1; i >= 0; --i) {
    sift_down(a, n, i);
  }
  printf("初始大顶堆：");
  print_array(a, n);

  for (int end = n - 1; end > 0; --end) {
    swap(&a[0], &a[end]);
    sift_down(a, end, 0);
  }
}

int main(void) {
  int a[] = {49, 38, 65, 97, 76, 13, 27, 49, 55, 4};
  int n = (int)(sizeof(a) / sizeof(a[0]));

  printf("原数组：");
  print_array(a, n);
  heap_sort(a, n);
  printf("堆排序：");
  print_array(a, n);
  return 0;
}
