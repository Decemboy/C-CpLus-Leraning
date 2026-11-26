/*
 * 串的模式匹配：BF（Brute Force，朴素匹配）
 *
 * 从主串的每个位置开始，逐字符和模式串比较。
 * 最坏时间复杂度 O(n*m)，n 为主串长度，m 为模式串长度。
 * 本文件统计比较次数，方便和 KMP 对比。
 */
#include <stdio.h>
#include <string.h>

int bf_match(const char *text, const char *pattern, int *comparisons) {
  int n = (int)strlen(text);
  int m = (int)strlen(pattern);
  *comparisons = 0;

  if (m == 0) {
    return 0;
  }
  if (n < m) {
    return -1;
  }

  for (int i = 0; i <= n - m; ++i) {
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

int main(void) {
  const char *text = "ababcabcacbab";
  const char *pattern = "abcac";

  int comparisons;
  int index = bf_match(text, pattern, &comparisons);

  printf("主串：%s\n", text);
  printf("模式：%s\n", pattern);
  if (index >= 0) {
    printf("匹配位置：%d\n", index);
  } else {
    printf("未找到匹配\n");
  }
  printf("比较次数：%d\n", comparisons);
  return 0;
}
