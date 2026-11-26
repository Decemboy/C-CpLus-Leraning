/*
 * 交换类排序：快速排序 —— 两种分区 + 随机基准
 * ------------------------------------------------------------
 * 分治：
 *   1. 选基准 pivot
 *   2. 分区，把比 pivot 小的放左边、大的放右边
 *   3. 递归左右子区间
 *
 * 两种常见分区：
 *   Lomuto：以 a[high] 为基准，用 i 记录小于区的末尾，代码直观
 *   Hoare ：双指针从两端向中间走，交换逆序对，划分更均衡
 *
 * 基准选择：
 *   - 固定选最后一个元素：有序数组会退化 O(n^2)
 *   - 随机选基准：避免人为构造的最坏情况
 *
 * 平均 O(n log n)，最坏 O(n^2)，不稳定，空间 O(log n)（递归栈）
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
  long long comparisons;
  long long swaps;
} Stats;

static void stat_swap(int *a, int i, int j, Stats *stats) {
  int t = a[i];
  a[i] = a[j];
  a[j] = t;
  stats->swaps++;
}

/* ------------------------- Lomuto 分区 ------------------------- */

/* 返回 pivot 的最终下标；区间 [low, high] */
static int partition_lomuto(int *a, int low, int high, Stats *stats) {
  int pivot = a[high];
  int i = low - 1;
  for (int j = low; j < high; ++j) {
    stats->comparisons++;
    if (a[j] <= pivot) {
      i++;
      if (i != j) {
        stat_swap(a, i, j, stats);
      }
    }
  }
  if (i + 1 != high) {
    stat_swap(a, i + 1, high, stats);
  }
  return i + 1;
}

static void quick_lomuto_rec(int *a, int low, int high, Stats *stats) {
  if (low >= high) {
    return;
  }
  int pivot_index = partition_lomuto(a, low, high, stats);
  quick_lomuto_rec(a, low, pivot_index - 1, stats);
  quick_lomuto_rec(a, pivot_index + 1, high, stats);
}

void quick_sort_lomuto(int *a, int n, Stats *stats) {
  stats->comparisons = stats->swaps = 0;
  if (n > 1) {
    quick_lomuto_rec(a, 0, n - 1, stats);
  }
}

/* ------------------------- Hoare 分区 ------------------------- */

/* 返回分界点 j：左区间 [low, j]，右区间 [j+1, high] */
static int partition_hoare(int *a, int low, int high, Stats *stats) {
  int pivot = a[low];
  int i = low - 1;
  int j = high + 1;

  while (1) {
    do {
      i++;
      stats->comparisons++;
    } while (a[i] < pivot);

    do {
      j--;
      stats->comparisons++;
    } while (a[j] > pivot);

    if (i >= j) {
      return j;
    }
    stat_swap(a, i, j, stats);
  }
}

/* 随机选基准：先和 a[low] 交换，再复用 Hoare 分区 */
void quick_sort_hoare(int *a, int n, Stats *stats) {
  stats->comparisons = stats->swaps = 0;
  if (n <= 1) {
    return;
  }
  srand(2024);
  /* 迭代写法避免有序数据导致递归过深 */
  int stack_low[64], stack_high[64];
  int top = 0;
  stack_low[top] = 0;
  stack_high[top] = n - 1;
  top++;

  while (top > 0) {
    top--;
    int low = stack_low[top];
    int high = stack_high[top];
    if (low >= high) {
      continue;
    }

    int pivot_index = low + rand() % (high - low + 1);
    if (pivot_index != low) {
      stat_swap(a, low, pivot_index, stats);
    }

    int split = partition_hoare(a, low, high, stats);
    /* 先压右区间，再压左区间，保证先处理左区间 */
    if (split + 1 < high) {
      stack_low[top] = split + 1;
      stack_high[top] = high;
      top++;
    }
    if (low < split) {
      stack_low[top] = low;
      stack_high[top] = split;
      top++;
    }
  }
}

/* ------------------------- 工具与测试 ------------------------- */

static int is_sorted(const int *a, int n) {
  for (int i = 1; i < n; ++i) {
    if (a[i - 1] > a[i]) return 0;
  }
  return 1;
}

static void print_array(const int *a, int n) {
  for (int i = 0; i < n; ++i) printf("%d ", a[i]);
  printf("\n");
}

static void fill_random(int *a, int n, unsigned seed) {
  srand(seed);
  for (int i = 0; i < n; ++i) a[i] = rand() % 1000;
}

int main(void) {
  printf("=== 1. Lomuto 分区排序 ===\n");
  int a[] = {49, 38, 65, 97, 76, 13, 27, 49, 55, 4};
  int n = (int)(sizeof(a) / sizeof(a[0]));
  printf("原数组：");
  print_array(a, n);

  Stats stats;
  quick_sort_lomuto(a, n, &stats);
  printf("排序后：");
  print_array(a, n);
  printf("比较次数=%lld，交换次数=%lld，结果%s\n", stats.comparisons,
         stats.swaps, is_sorted(a, n) ? "有序" : "出错");

  printf("\n=== 2. 随机基准 + Hoare 分区 ===\n");
  int size = 2000;
  int *random_data = (int *)malloc((size_t)size * sizeof(int));
  int *sorted_data = (int *)malloc((size_t)size * sizeof(int));
  if (random_data == NULL || sorted_data == NULL) {
    printf("内存分配失败\n");
    free(random_data);
    free(sorted_data);
    return 1;
  }
  fill_random(random_data, size, 12345);
  for (int i = 0; i < size; ++i) sorted_data[i] = i; /* 已有序，Lomuto 的最坏情况 */

  int *copy = (int *)malloc((size_t)size * sizeof(int));
  if (copy == NULL) {
    printf("内存分配失败\n");
    free(random_data);
    free(sorted_data);
    return 1;
  }

  for (int i = 0; i < size; ++i) copy[i] = sorted_data[i];
  Stats lomuto_stats;
  quick_sort_lomuto(copy, size, &lomuto_stats);
  printf("有序数组 + Lomuto：比较=%lld，交换=%lld，结果%s\n",
         lomuto_stats.comparisons, lomuto_stats.swaps,
         is_sorted(copy, size) ? "有序" : "出错");

  for (int i = 0; i < size; ++i) copy[i] = sorted_data[i];
  Stats hoare_stats;
  quick_sort_hoare(copy, size, &hoare_stats);
  printf("有序数组 + 随机基准 Hoare：比较=%lld，交换=%lld，结果%s\n",
         hoare_stats.comparisons, hoare_stats.swaps,
         is_sorted(copy, size) ? "有序" : "出错");

  printf("\n=== 3. 大量重复元素 ===\n");
  for (int i = 0; i < size; ++i) copy[i] = 7;
  quick_sort_hoare(copy, size, &hoare_stats);
  printf("全为 7：比较=%lld，交换=%lld，结果%s\n", hoare_stats.comparisons,
         hoare_stats.swaps, is_sorted(copy, size) ? "有序" : "出错");

  free(random_data);
  free(sorted_data);
  free(copy);
  return 0;
}
