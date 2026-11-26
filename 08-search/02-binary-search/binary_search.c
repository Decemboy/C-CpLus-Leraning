/*
 * 折半查找（二分查找）
 *
 * 前提：表必须有序（这里按升序）。
 * 每次比较中间元素，把查找区间缩小一半，时间复杂度 O(log n)。
 *
 * 判定树：以 mid 为根，左、右子区间递归形成左右子树。
 * 查找成功时的比较次数 = 该结点在判定树中的层数。
 */
#include <stdio.h>

int binary_search(const int *a, int n, int key, int *comparisons) {
  int low = 0, high = n - 1;
  *comparisons = 0;
  while (low <= high) {
    int mid = low + (high - low) / 2;
    (*comparisons)++;
    if (a[mid] == key) {
      return mid;
    }
    if (a[mid] < key) {
      low = mid + 1;
    } else {
      high = mid - 1;
    }
  }
  return -1;
}

int binary_search_recursive(const int *a, int low, int high, int key,
                            int *comparisons) {
  if (low > high) {
    return -1;
  }
  int mid = low + (high - low) / 2;
  (*comparisons)++;
  if (a[mid] == key) {
    return mid;
  }
  if (a[mid] < key) {
    return binary_search_recursive(a, mid + 1, high, key, comparisons);
  }
  return binary_search_recursive(a, low, mid - 1, key, comparisons);
}

/* 打印判定树（缩进表示层次） */
void print_judgment_tree(const int *a, int low, int high, int depth) {
  if (low > high) {
    return;
  }
  int mid = low + (high - low) / 2;
  for (int i = 0; i < depth; ++i) {
    printf("    ");
  }
  printf("%d\n", a[mid]);
  print_judgment_tree(a, low, mid - 1, depth + 1);
  print_judgment_tree(a, mid + 1, high, depth + 1);
}

int main(void) {
  int a[] = {1, 3, 5, 7, 9, 11, 13, 15, 17, 19, 21};
  int n = (int)(sizeof(a) / sizeof(a[0]));

  printf("有序表：");
  for (int i = 0; i < n; ++i) {
    printf("%d ", a[i]);
  }
  printf("\n判定树：\n");
  print_judgment_tree(a, 0, n - 1, 0);

  int comparisons;
  int index = binary_search(a, n, 9, &comparisons);
  printf("\n迭代查找 9：下标 %d，比较 %d 次\n", index, comparisons);

  index = binary_search_recursive(a, 0, n - 1, 8, &comparisons);
  printf("递归查找 8：下标 %d（-1 表示未找到），比较 %d 次\n", index,
         comparisons);

  return 0;
}
