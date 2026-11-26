/*
 * KMP 模式匹配 —— 详细版
 * ------------------------------------------------------------
 * 核心：
 *   next[i] 表示 pattern[0..i-1] 的“最长相等前后缀”长度。
 *   失配时主串指针 i 不回退，模式串指针 j 回到 next[j]。
 *
 * next 数组构造（下标从 0 开始，next[0] = -1）：
 *   i 指向当前后缀末尾，j 指向前缀末尾。
 *   相等：next[++i] = ++j
 *   不等：j = next[j]（继续找更短的前后缀）
 *
 * nextval 优化：
 *   如果 pattern[i] == pattern[next[i]]，那么回退到 next[i] 后
 *   仍然会失配，所以直接令 nextval[i] = nextval[next[i]]。
 *
 * 复杂度：
 *   求 next：O(m)
 *   匹配：O(n)
 *   总计 O(n+m)
 */

#include <stdio.h>
#include <string.h>

#define MAX_PATTERN 256
#define MAX_MATCHES 64

/* 构造普通 next 数组 */
void kmp_build_next(const char *pattern, int next[]) {
  int m = (int)strlen(pattern);
  if (m <= 0) {
    return;
  }
  next[0] = -1;
  int i = 0;
  int j = -1;
  while (i < m - 1) {
    if (j == -1 || pattern[i] == pattern[j]) {
      i++;
      j++;
      next[i] = j;
    } else {
      j = next[j];
    }
  }
}

/* 由 next 数组构造 nextval 数组 */
void kmp_build_nextval(const char *pattern, const int next[], int nextval[]) {
  int m = (int)strlen(pattern);
  if (m <= 0) {
    return;
  }
  nextval[0] = -1;
  for (int i = 1; i < m; ++i) {
    int k = next[i];
    if (k == -1) {
      nextval[i] = -1;
    } else if (pattern[i] == pattern[k]) {
      nextval[i] = nextval[k];
    } else {
      nextval[i] = k;
    }
  }
}

/*
 * 用指定 next 数组做 KMP，返回匹配个数。
 * positions 保存匹配起点，最多 max 个。
 */
int kmp_search_all(const char *text, const char *pattern, const int next[],
                   int positions[], int max, int *comparisons) {
  if (text == NULL || pattern == NULL || next == NULL || positions == NULL ||
      comparisons == NULL) {
    return 0;
  }
  int n = (int)strlen(text);
  int m = (int)strlen(pattern);
  *comparisons = 0;
  if (m == 0 || m > n) {
    return 0;
  }

  int i = 0; /* 主串指针，不回退 */
  int j = 0; /* 模式串指针 */
  int found = 0;
  while (i < n) {
    if (j == -1 || text[i] == pattern[j]) {
      (*comparisons)++;
      i++;
      j++;
      if (j == m) {
        if (found < max) {
          positions[found] = i - m;
        }
        found++;
        j = next[j - 1]; /* 继续找重叠匹配 */
      }
    } else {
      j = next[j];
    }
  }
  return found;
}

void print_int_array(const char *name, const int values[], int n) {
  printf("%s：[", name);
  for (int i = 0; i < n; ++i) {
    printf("%d%s", values[i], i + 1 == n ? "" : ", ");
  }
  printf("]\n");
}

void print_positions(const int positions[], int count) {
  printf("[");
  for (int i = 0; i < count; ++i) {
    printf("%d%s", positions[i], i + 1 == count ? "" : ", ");
  }
  printf("]");
}

int main(void) {
  const char *text = "ABABABCABABABCABABABC";
  const char *pattern = "ABABC";
  int next[MAX_PATTERN];
  int nextval[MAX_PATTERN];
  int positions[MAX_MATCHES];
  int comparisons = 0;

  printf("主串：%s\n", text);
  printf("模式串：%s\n\n", pattern);

  kmp_build_next(pattern, next);
  kmp_build_nextval(pattern, next, nextval);
  print_int_array("next   ", next, (int)strlen(pattern));
  print_int_array("nextval", nextval, (int)strlen(pattern));
  printf("\n");

  int count = kmp_search_all(text, pattern, next, positions, MAX_MATCHES,
                             &comparisons);
  printf("普通 next 匹配：\n");
  printf("  匹配次数：%d，位置：", count);
  print_positions(positions, count);
  printf("\n  字符比较次数：%d\n\n", comparisons);

  count = kmp_search_all(text, pattern, nextval, positions, MAX_MATCHES,
                         &comparisons);
  printf("nextval 匹配：\n");
  printf("  匹配次数：%d，位置：", count);
  print_positions(positions, count);
  printf("\n  字符比较次数：%d\n\n", comparisons);

  printf("=== 边界测试 ===\n");
  int empty_next[MAX_PATTERN] = {0};
  printf("模式串比主串长：%d\n",
         kmp_search_all("ab", "abc", empty_next, positions, MAX_MATCHES,
                        &comparisons));
  printf("空模式串：%d\n",
         kmp_search_all(text, "", empty_next, positions, MAX_MATCHES,
                        &comparisons));

  printf("\n=== 另一个例子：连续重复字符 ===\n");
  const char *text2 = "AAAAAAAAAB";
  const char *pattern2 = "AAAA";
  kmp_build_next(pattern2, next);
  kmp_build_nextval(pattern2, next, nextval);
  print_int_array("next   ", next, (int)strlen(pattern2));
  print_int_array("nextval", nextval, (int)strlen(pattern2));
  count = kmp_search_all(text2, pattern2, nextval, positions, MAX_MATCHES,
                         &comparisons);
  printf("匹配次数：%d，位置：", count);
  print_positions(positions, count);
  printf("\n字符比较次数：%d\n", comparisons);

  return 0;
}
