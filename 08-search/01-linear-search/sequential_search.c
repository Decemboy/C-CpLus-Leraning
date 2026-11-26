/*
 * 顺序查找（线性查找）
 *
 * 从前往后逐个比较，适合无序表。
 * 平均查找长度 ASL(成功) = (n+1)/2，时间复杂度 O(n)。
 * 哨兵优化：把关键字放在 a[0]，循环中不用每次判断下标越界。
 */
#include <stdio.h>

/* 普通顺序查找，返回下标；找不到返回 -1 */
int sequential_search(const int *a, int n, int key, int *comparisons) {
  *comparisons = 0;
  for (int i = 0; i < n; ++i) {
    (*comparisons)++;
    if (a[i] == key) {
      return i;
    }
  }
  return -1;
}

/* 哨兵顺序查找：a[0] 放哨兵，数据在 a[1..n] */
int sequential_search_sentinel(int *a, int n, int key, int *comparisons) {
  a[0] = key;
  int i = n;
  *comparisons = 0;
  while (a[i] != key) {
    (*comparisons)++;
    i--;
  }
  return i == 0 ? -1 : i;
}

int main(void) {
  int a[] = {0, 18, 25, 33, 47, 52, 66, 79}; /* a[0] 留给哨兵 */
  int n = (int)(sizeof(a) / sizeof(a[0])) - 1;

  printf("顺序表：");
  for (int i = 1; i <= n; ++i) {
    printf("%d ", a[i]);
  }
  printf("\n");

  int comparisons;
  int index = sequential_search(a + 1, n, 47, &comparisons);
  printf("普通查找 47：下标 %d，比较 %d 次\n", index, comparisons);

  index = sequential_search_sentinel(a, n, 47, &comparisons);
  printf("哨兵查找 47：下标 %d，比较 %d 次\n", index, comparisons);

  index = sequential_search_sentinel(a, n, 60, &comparisons);
  printf("哨兵查找 60：下标 %d（-1 表示未找到），比较 %d 次\n", index,
         comparisons);

  printf("ASL(成功) = (n+1)/2 = %.1f\n", (n + 1) / 2.0);
  return 0;
}
