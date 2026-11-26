/*
 * KMP 模式匹配
 *
 * next[i] 表示 pattern[0..i-1] 的最长相等前后缀长度（部分匹配表）。
 * 匹配失败时，主串指针 i 不回退，模式串指针 j 回退到 next[j]，
 * 时间复杂度 O(n + m)。
 *
 * 本文件同时演示：
 *   1. 普通 next 数组
 *   2. 优化后的 nextval 数组（避免 pattern[j] 和 pattern[next[j]] 重复比较）
 */
#include <stdio.h>
#include <string.h>

void build_next(const char *pattern, int *next) {
  int m = (int)strlen(pattern);
  next[0] = -1;
  int i = 0; /* 当前已经匹配的前缀长度 */
  int j = -1;
  while (i < m - 1) {
    if (j == -1 || pattern[i] == pattern[j]) {
      ++i;
      ++j;
      next[i] = j;
    } else {
      j = next[j];
    }
  }
}

void build_nextval(const char *pattern, const int *next, int *nextval) {
  int m = (int)strlen(pattern);
  nextval[0] = -1;
  for (int i = 1; i < m; ++i) {
    if (pattern[i] == pattern[next[i]]) {
      nextval[i] = nextval[next[i]];
    } else {
      nextval[i] = next[i];
    }
  }
}

int kmp_match(const char *text, const char *pattern, const int *next,
              int *comparisons) {
  int n = (int)strlen(text);
  int m = (int)strlen(pattern);
  int i = 0;
  int j = 0;
  *comparisons = 0;

  while (i < n && j < m) {
    (*comparisons)++;
    if (j == -1 || text[i] == pattern[j]) {
      ++i;
      ++j;
    } else {
      j = next[j];
    }
  }
  if (j == m) {
    return i - m;
  }
  return -1;
}

void print_array(const char *name, const int *a, int n) {
  printf("%s: ", name);
  for (int i = 0; i < n; ++i) {
    printf("%d ", a[i]);
  }
  printf("\n");
}

int main(void) {
  const char *text = "ababcabcacbab";
  const char *pattern = "abcac";
  int m = (int)strlen(pattern);
  int next[32];
  int nextval[32];

  build_next(pattern, next);
  build_nextval(pattern, next, nextval);

  printf("主串：%s\n", text);
  printf("模式：%s\n", pattern);
  print_array("next   ", next, m);
  print_array("nextval", nextval, m);

  int comparisons;
  int index = kmp_match(text, pattern, next, &comparisons);
  printf("KMP 匹配位置：%d\n", index);
  printf("KMP 比较次数：%d\n", comparisons);

  return 0;
}
