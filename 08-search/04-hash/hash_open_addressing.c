/*
 * 哈希查找：开放定址法
 *
 * 哈希函数：h(key) = key % M（除留余数法）。
 * 冲突处理：
 *   线性探测：h, h+1, h+2, ...（容易产生“堆积”）
 *   二次探测：h, h+1^2, h+2^2, ...（减少堆积，但可能找不到空位）
 *
 * 装填因子 α = 已存元素数 / 表长。α 越大，冲突越多，查找效率越低。
 */
#include <stdio.h>

#define M 11

typedef struct {
  int key;
  int used;
} Entry;

typedef struct {
  Entry table[M];
  int count;
} HashTable;

void hash_init(HashTable *h) {
  for (int i = 0; i < M; ++i) {
    h->table[i].key = 0;
    h->table[i].used = 0;
  }
  h->count = 0;
}

int hash_func(int key) { return ((key % M) + M) % M; }

int hash_insert_linear(HashTable *h, int key) {
  if (h->count >= M) {
    return 0;
  }
  int start = hash_func(key);
  for (int i = 0; i < M; ++i) {
    int pos = (start + i) % M;
    if (!h->table[pos].used) {
      h->table[pos].key = key;
      h->table[pos].used = 1;
      h->count++;
      return 1;
    }
    if (h->table[pos].key == key) {
      return 1; /* 已存在 */
    }
  }
  return 0;
}

int hash_insert_quadratic(HashTable *h, int key) {
  if (h->count >= M) {
    return 0;
  }
  int start = hash_func(key);
  for (int i = 0; i < M; ++i) {
    int pos = (start + i * i) % M;
    if (!h->table[pos].used) {
      h->table[pos].key = key;
      h->table[pos].used = 1;
      h->count++;
      return 1;
    }
    if (h->table[pos].key == key) {
      return 1;
    }
  }
  return 0;
}

int hash_search_linear(const HashTable *h, int key, int *comparisons) {
  int start = hash_func(key);
  *comparisons = 0;
  for (int i = 0; i < M; ++i) {
    int pos = (start + i) % M;
    (*comparisons)++;
    if (!h->table[pos].used) {
      return -1;
    }
    if (h->table[pos].key == key) {
      return pos;
    }
  }
  return -1;
}

int hash_search_quadratic(const HashTable *h, int key, int *comparisons) {
  int start = hash_func(key);
  *comparisons = 0;
  for (int i = 0; i < M; ++i) {
    int pos = (start + i * i) % M;
    (*comparisons)++;
    if (!h->table[pos].used) {
      return -1;
    }
    if (h->table[pos].key == key) {
      return pos;
    }
  }
  return -1;
}

void hash_print(const HashTable *h, const char *name) {
  printf("%s（装填因子 %.2f）：\n", name, (double)h->count / M);
  for (int i = 0; i < M; ++i) {
    printf("  [%2d] ", i);
    if (h->table[i].used) {
      printf("%d\n", h->table[i].key);
    } else {
      printf("空\n");
    }
  }
}

int main(void) {
  int keys[] = {23, 34, 45, 56, 67, 78, 89, 90};
  int n = (int)(sizeof(keys) / sizeof(keys[0]));

  HashTable linear, quadratic;
  hash_init(&linear);
  hash_init(&quadratic);
  for (int i = 0; i < n; ++i) {
    hash_insert_linear(&linear, keys[i]);
    hash_insert_quadratic(&quadratic, keys[i]);
  }

  hash_print(&linear, "线性探测");
  hash_print(&quadratic, "二次探测");

  int comparisons;
  int pos = hash_search_linear(&linear, 78, &comparisons);
  printf("\n线性探测查找 78：位置 %d，比较 %d 次\n", pos, comparisons);

  pos = hash_search_quadratic(&quadratic, 78, &comparisons);
  printf("二次探测查找 78：位置 %d，比较 %d 次\n", pos, comparisons);

  return 0;
}
