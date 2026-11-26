/*
 * 折半查找（二分查找）—— 详细版
 * ------------------------------------------------------------
 * 前提：表必须有序（本文件按升序）。
 *
 * 基础版本：
 *   left = 0, right = n - 1
 *   mid = left + (right - left) / 2
 *   a[mid] == target：找到
 *   a[mid] <  target：left = mid + 1
 *   a[mid] >  target：right = mid - 1
 *
 * 进阶版本：
 *   lower_bound：第一个 >= target 的下标
 *   upper_bound：第一个 >  target 的下标
 *   重复元素个数 = upper_bound - lower_bound
 *
 * 易错点：
 *   - mid 用 (left + right) / 2 可能溢出，写成 left + (right-left)/2
 *   - 循环条件 left <= right 与 right = mid - 1 配套
 *   - lower_bound/upper_bound 的区间是 [0, n)，不是 [0, n-1]
 *   - 二分只能用于有序表
 */

#include <stdio.h>

/* 返回下标，找不到返回 -1；comparisons 记录比较次数 */
int binary_search(const int a[], int n, int target, int *comparisons) {
  if (a == NULL || comparisons == NULL || n <= 0) {
    return -1;
  }
  int left = 0;
  int right = n - 1;
  *comparisons = 0;
  while (left <= right) {
    int mid = left + (right - left) / 2;
    (*comparisons)++;
    if (a[mid] == target) {
      return mid;
    }
    if (a[mid] < target) {
      left = mid + 1;
    } else {
      right = mid - 1;
    }
  }
  return -1;
}

/* 递归版本：理解“区间缩小”的思想 */
int binary_search_recursive(const int a[], int left, int right, int target,
                            int *comparisons) {
  if (a == NULL || comparisons == NULL || left > right) {
    return -1;
  }
  int mid = left + (right - left) / 2;
  (*comparisons)++;
  if (a[mid] == target) {
    return mid;
  }
  if (a[mid] < target) {
    return binary_search_recursive(a, mid + 1, right, target, comparisons);
  }
  return binary_search_recursive(a, left, mid - 1, target, comparisons);
}

/* 第一个 >= target 的下标；不存在返回 n */
int lower_bound(const int a[], int n, int target) {
  int left = 0;
  int right = n;
  while (left < right) {
    int mid = left + (right - left) / 2;
    if (a[mid] < target) {
      left = mid + 1;
    } else {
      right = mid;
    }
  }
  return left;
}

/* 第一个 > target 的下标；不存在返回 n */
int upper_bound(const int a[], int n, int target) {
  int left = 0;
  int right = n;
  while (left < right) {
    int mid = left + (right - left) / 2;
    if (a[mid] <= target) {
      left = mid + 1;
    } else {
      right = mid;
    }
  }
  return left;
}

/* 重复元素个数 */
int count_occurrences(const int a[], int n, int target) {
  return upper_bound(a, n, target) - lower_bound(a, n, target);
}

void print_array(const int a[], int n) {
  printf("[");
  for (int i = 0; i < n; ++i) {
    printf("%d%s", a[i], i + 1 == n ? "" : ", ");
  }
  printf("]\n");
}

int main(void) {
  int a[] = {1, 3, 3, 5, 7, 7, 7, 9, 11, 13, 15};
  int n = (int)(sizeof(a) / sizeof(a[0]));
  printf("有序数组：");
  print_array(a, n);
  printf("长度：%d\n\n", n);

  printf("=== 1. 基础二分 ===\n");
  int targets[] = {7, 1, 15, 8, 0, 20};
  for (int i = 0; i < (int)(sizeof(targets) / sizeof(targets[0])); ++i) {
    int comparisons = 0;
    int index = binary_search(a, n, targets[i], &comparisons);
    printf("查找 %2d：下标=%2d，比较=%d 次\n", targets[i], index,
           comparisons);
  }

  printf("\n=== 2. 递归二分 ===\n");
  int comparisons = 0;
  int index = binary_search_recursive(a, 0, n - 1, 7, &comparisons);
  printf("递归查找 7：下标=%d，比较=%d 次\n", index, comparisons);

  printf("\n=== 3. 重复元素范围 ===\n");
  int target = 7;
  int lower = lower_bound(a, n, target);
  int upper = upper_bound(a, n, target);
  printf("target=%d：lower_bound=%d，upper_bound=%d，重复个数=%d\n", target,
         lower, upper, count_occurrences(a, n, target));
  printf("第一个 7 的下标=%d，最后一个 7 的下标=%d\n", lower, upper - 1);

  printf("\n=== 4. 不存在的元素 ===\n");
  printf("lower_bound(8)=%d，upper_bound(8)=%d，count=%d\n",
         lower_bound(a, n, 8), upper_bound(a, n, 8),
         count_occurrences(a, n, 8));

  printf("\n=== 5. 边界 ===\n");
  printf("空数组查找：%d\n",
         binary_search(NULL, 0, 7, &comparisons)); /* 返回 -1 */
  printf("查找 -100：%d\n", binary_search(a, n, -100, &comparisons));
  printf("查找 100：%d\n", binary_search(a, n, 100, &comparisons));

  return 0;
}
