/*
 * 串的模式匹配：BF（Brute Force，朴素匹配）—— 详细版
 * ------------------------------------------------------------
 * 思路：
 *   从主串的每个位置 i 开始，逐个字符和模式串比较。
 *   一旦失配，i 回到 i+1，j 回到 0。
 *
 * 复杂度：
 *   最好 O(n)，最坏 O(n*m)
 *   空间 O(1)
 *
 * 为什么需要 KMP：
 *   BF 失配后主串指针会回退，已经比较过的信息被浪费。
 *   KMP 利用 next 数组让主串指针不回退。
 *
 * 本文件额外统计：
 *   - 第一次匹配位置
 *   - 所有匹配位置
 *   - 字符比较次数
 */

#include <stdio.h>
#include <string.h>

#define MAX_MATCHES 64

/* 返回第一次匹配的下标；找不到返回 -1。comparisons 记录字符比较次数 */
int bf_search_first(const char *text, const char *pattern, int *comparisons) {
  if (text == NULL || pattern == NULL || comparisons == NULL) {
    return -1;
  }
  int n = (int)strlen(text);
  int m = (int)strlen(pattern);
  *comparisons = 0;
  if (m == 0) {
    return 0; /* 空模式串约定匹配在 0 */
  }
  if (m > n) {
    return -1;
  }

  for (int i = 0; i + m <= n; ++i) {
    int j = 0;
    while (j < m) {
      (*comparisons)++;
      if (text[i + j] != pattern[j]) {
        break;
      }
      j++;
    }
    if (j == m) {
      return i;
    }
  }
  return -1;
}

/* 找出所有匹配位置，返回匹配个数；positions 最多保存 max 个 */
int bf_search_all(const char *text, const char *pattern, int positions[],
                  int max, int *comparisons) {
  if (text == NULL || pattern == NULL || positions == NULL ||
      comparisons == NULL) {
    return 0;
  }
  int n = (int)strlen(text);
  int m = (int)strlen(pattern);
  *comparisons = 0;
  int found = 0;
  if (m == 0 || m > n) {
    return 0;
  }

  for (int i = 0; i + m <= n; ++i) {
    int j = 0;
    while (j < m) {
      (*comparisons)++;
      if (text[i + j] != pattern[j]) {
        break;
      }
      j++;
    }
    if (j == m) {
      if (found < max) {
        positions[found] = i;
      }
      found++;
    }
  }
  return found;
}

void print_positions(const int positions[], int count, int max) {
  printf("[");
  for (int i = 0; i < count && i < max; ++i) {
    printf("%d%s", positions[i], i + 1 == count ? "" : ", ");
  }
  if (count > max) {
    printf(", ...");
  }
  printf("]");
}

int main(void) {
  const char *text = "ABABABCABABABCABABABC";
  const char *patterns[] = {"ABABC", "ABC", "XYZ", "ABABABC"};
  int pattern_count = (int)(sizeof(patterns) / sizeof(patterns[0]));
  int positions[MAX_MATCHES];

  printf("主串：%s\n", text);
  printf("主串长度：%d\n\n", (int)strlen(text));

  for (int p = 0; p < pattern_count; ++p) {
    int comparisons = 0;
    int first = bf_search_first(text, patterns[p], &comparisons);
    int count = bf_search_all(text, patterns[p], positions, MAX_MATCHES,
                              &comparisons);
    printf("模式串：%s\n", patterns[p]);
    printf("  第一次匹配：%d\n", first);
    printf("  匹配次数：%d，位置：", count);
    print_positions(positions, count, MAX_MATCHES);
    printf("\n  字符比较次数：%d\n\n", comparisons);
  }

  printf("=== 边界测试 ===\n");
  int empty_comp = 0;
  int long_comp = 0;
  printf("空模式串：%d\n", bf_search_first(text, "", &empty_comp));
  printf("模式串比主串长：%d\n", bf_search_first("ab", "abc", &long_comp));

  return 0;
}
