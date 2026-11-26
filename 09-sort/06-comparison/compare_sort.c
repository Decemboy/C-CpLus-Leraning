/*
 * 排序算法综合对比（简单基准）
 *
 * 对同一组随机数据分别运行：
 *   直接插入、希尔、冒泡、快速、简单选择、堆、归并、基数
 * 输出耗时并检查结果是否有序。
 *
 * 结果只反映数量级，具体时间和机器、编译器、数据分布有关。
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 5000

typedef void (*SortFn)(int *, int);

static double now_seconds(void) {
  return (double)clock() / (double)CLOCKS_PER_SEC;
}

static void swap(int *a, int *b) {
  int t = *a;
  *a = *b;
  *b = t;
}

static void insertion_sort(int *a, int n) {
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

static void shell_sort(int *a, int n) {
  for (int gap = n / 2; gap > 0; gap /= 2) {
    for (int i = gap; i < n; ++i) {
      int key = a[i];
      int j = i - gap;
      while (j >= 0 && a[j] > key) {
        a[j + gap] = a[j];
        j -= gap;
      }
      a[j + gap] = key;
    }
  }
}

static void bubble_sort(int *a, int n) {
  for (int i = 0; i < n - 1; ++i) {
    int swapped = 0;
    for (int j = 0; j < n - 1 - i; ++j) {
      if (a[j] > a[j + 1]) {
        swap(&a[j], &a[j + 1]);
        swapped = 1;
      }
    }
    if (!swapped) {
      break;
    }
  }
}

static int partition(int *a, int low, int high) {
  int pivot = a[high];
  int i = low - 1;
  for (int j = low; j < high; ++j) {
    if (a[j] <= pivot) {
      i++;
      swap(&a[i], &a[j]);
    }
  }
  swap(&a[i + 1], &a[high]);
  return i + 1;
}

static void quick_sort_range(int *a, int low, int high) {
  if (low >= high) {
    return;
  }
  int p = partition(a, low, high);
  quick_sort_range(a, low, p - 1);
  quick_sort_range(a, p + 1, high);
}

static void quick_sort(int *a, int n) { quick_sort_range(a, 0, n - 1); }

static void selection_sort(int *a, int n) {
  for (int i = 0; i < n - 1; ++i) {
    int min_index = i;
    for (int j = i + 1; j < n; ++j) {
      if (a[j] < a[min_index]) {
        min_index = j;
      }
    }
    if (min_index != i) {
      swap(&a[i], &a[min_index]);
    }
  }
}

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

static void heap_sort(int *a, int n) {
  for (int i = n / 2 - 1; i >= 0; --i) {
    sift_down(a, n, i);
  }
  for (int end = n - 1; end > 0; --end) {
    swap(&a[0], &a[end]);
    sift_down(a, end, 0);
  }
}

static void merge_range(int *a, int *temp, int left, int mid, int right) {
  int i = left;
  int j = mid + 1;
  int k = left;
  while (i <= mid && j <= right) {
    temp[k++] = (a[i] <= a[j]) ? a[i++] : a[j++];
  }
  while (i <= mid) temp[k++] = a[i++];
  while (j <= right) temp[k++] = a[j++];
  for (int p = left; p <= right; ++p) a[p] = temp[p];
}

static void merge_sort_rec(int *a, int *temp, int left, int right) {
  if (left >= right) return;
  int mid = left + (right - left) / 2;
  merge_sort_rec(a, temp, left, mid);
  merge_sort_rec(a, temp, mid + 1, right);
  merge_range(a, temp, left, mid, right);
}

static void merge_sort(int *a, int n) {
  int *temp = (int *)malloc((size_t)n * sizeof(int));
  if (temp == NULL) return;
  merge_sort_rec(a, temp, 0, n - 1);
  free(temp);
}

static void radix_sort(int *a, int n) {
  int max = a[0];
  for (int i = 1; i < n; ++i) {
    if (a[i] > max) max = a[i];
  }
  int *output = (int *)malloc((size_t)n * sizeof(int));
  if (output == NULL) return;
  for (int exp = 1; max / exp > 0; exp *= 10) {
    int count[10] = {0};
    for (int i = 0; i < n; ++i) count[(a[i] / exp) % 10]++;
    for (int i = 1; i < 10; ++i) count[i] += count[i - 1];
    for (int i = n - 1; i >= 0; --i) {
      int digit = (a[i] / exp) % 10;
      output[--count[digit]] = a[i];
    }
    for (int i = 0; i < n; ++i) a[i] = output[i];
  }
  free(output);
}

static int is_sorted(const int *a, int n) {
  for (int i = 1; i < n; ++i) {
    if (a[i - 1] > a[i]) return 0;
  }
  return 1;
}

static void benchmark(const char *name, SortFn fn, const int *original, int n) {
  int *work = (int *)malloc((size_t)n * sizeof(int));
  if (work == NULL) return;
  for (int i = 0; i < n; ++i) work[i] = original[i];

  double start = now_seconds();
  fn(work, n);
  double end = now_seconds();

  printf("%-10s 耗时 %.4f 秒，结果%s\n", name, end - start,
         is_sorted(work, n) ? "有序" : "出错");
  free(work);
}

int main(void) {
  int *original = (int *)malloc((size_t)N * sizeof(int));
  if (original == NULL) {
    printf("内存分配失败\n");
    return 1;
  }
  srand(12345);
  for (int i = 0; i < N; ++i) {
    original[i] = rand() % 100000;
  }

  printf("数据规模：%d 个随机整数\n", N);
  benchmark("直接插入", insertion_sort, original, N);
  benchmark("希尔排序", shell_sort, original, N);
  benchmark("冒泡排序", bubble_sort, original, N);
  benchmark("快速排序", quick_sort, original, N);
  benchmark("简单选择", selection_sort, original, N);
  benchmark("堆排序", heap_sort, original, N);
  benchmark("归并排序", merge_sort, original, N);
  benchmark("基数排序", radix_sort, original, N);

  free(original);

  /* 稳定性演示：关键字相同的元素保持原来的先后顺序 */
  typedef struct {
    int key;
    int order;
  } Item;
  Item items[] = {{2, 0}, {1, 1}, {2, 2}, {1, 3}};
  int m = (int)(sizeof(items) / sizeof(items[0]));
  for (int i = 1; i < m; ++i) {
    Item key = items[i];
    int j = i - 1;
    while (j >= 0 && items[j].key > key.key) {
      items[j + 1] = items[j];
      j--;
    }
    items[j + 1] = key;
  }
  printf("\n稳定性演示（直接插入）：");
  for (int i = 0; i < m; ++i) {
    printf("(%d,%d) ", items[i].key, items[i].order);
  }
  printf("\n相同 key 的 order 仍保持 1 在 3 前、0 在 2 前，说明稳定。\n");

  return 0;
}
