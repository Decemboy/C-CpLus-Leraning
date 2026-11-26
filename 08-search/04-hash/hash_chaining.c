/*
 * 哈希查找：链地址法（拉链法）—— 详细版
 * ------------------------------------------------------------
 * 结构：
 *   buckets[0] -> 结点 -> 结点 -> NULL
 *   buckets[1] -> 结点 -> NULL
 *   ...
 *
 * 特点：
 *   - 冲突元素挂在同一桶的链表上
 *   - 装填因子可以大于 1
 *   - 删除比开放定址法简单，不需要墓碑
 *
 * 查找复杂度：
 *   平均 O(1 + α)，α = n / m
 *   最坏 O(n)（所有元素冲突到同一个桶）
 *
 * 易错点：
 *   - 删除结点要处理“头结点”和“中间结点”两种情况
 *   - 释放整个表要逐个 free 链表结点
 *   - 哈希函数要尽量均匀
 */

#include <stdio.h>
#include <stdlib.h>

#define BUCKET_COUNT 11

typedef struct Node {
  int key;
  struct Node *next;
} Node;

typedef struct {
  Node *buckets[BUCKET_COUNT];
  int count;
} ChainHash;

/* ------------------------- 初始化与销毁 ------------------------- */

void chain_init(ChainHash *h) {
  if (h == NULL) {
    return;
  }
  for (int i = 0; i < BUCKET_COUNT; ++i) {
    h->buckets[i] = NULL;
  }
  h->count = 0;
}

void chain_destroy(ChainHash *h) {
  if (h == NULL) {
    return;
  }
  for (int i = 0; i < BUCKET_COUNT; ++i) {
    Node *cur = h->buckets[i];
    while (cur != NULL) {
      Node *next = cur->next;
      free(cur);
      cur = next;
    }
    h->buckets[i] = NULL;
  }
  h->count = 0;
}

int chain_func(int key) { return ((key % BUCKET_COUNT) + BUCKET_COUNT) % BUCKET_COUNT; }

double chain_load_factor(const ChainHash *h) {
  return h == NULL ? 0.0 : (double)h->count / BUCKET_COUNT;
}

/* ------------------------- 插入 ------------------------- */

/* 返回 1 成功，2 已存在，0 内存失败 */
int chain_insert(ChainHash *h, int key) {
  if (h == NULL) {
    return 0;
  }
  int bucket = chain_func(key);
  for (Node *cur = h->buckets[bucket]; cur != NULL; cur = cur->next) {
    if (cur->key == key) {
      return 2;
    }
  }
  Node *node = (Node *)malloc(sizeof(Node));
  if (node == NULL) {
    return 0;
  }
  node->key = key;
  node->next = h->buckets[bucket];
  h->buckets[bucket] = node;
  h->count++;
  return 1;
}

/* ------------------------- 查找 ------------------------- */

/* 返回结点指针；comparisons 记录链表中比较次数 */
Node *chain_search(const ChainHash *h, int key, int *comparisons) {
  if (h == NULL || comparisons == NULL) {
    return NULL;
  }
  *comparisons = 0;
  int bucket = chain_func(key);
  for (Node *cur = h->buckets[bucket]; cur != NULL; cur = cur->next) {
    (*comparisons)++;
    if (cur->key == key) {
      return cur;
    }
  }
  return NULL;
}

/* ------------------------- 删除 ------------------------- */

/* 用二级指针删除，统一处理头结点和中间结点 */
int chain_remove(ChainHash *h, int key) {
  if (h == NULL) {
    return 0;
  }
  int bucket = chain_func(key);
  Node **link = &h->buckets[bucket];
  while (*link != NULL) {
    if ((*link)->key == key) {
      Node *target = *link;
      *link = target->next;
      free(target);
      h->count--;
      return 1;
    }
    link = &(*link)->next;
  }
  return 0;
}

/* ------------------------- 统计与打印 ------------------------- */

int chain_longest(const ChainHash *h) {
  int longest = 0;
  for (int i = 0; i < BUCKET_COUNT; ++i) {
    int length = 0;
    for (Node *cur = h->buckets[i]; cur != NULL; cur = cur->next) {
      length++;
    }
    if (length > longest) {
      longest = length;
    }
  }
  return longest;
}

void chain_print(const ChainHash *h, const char *name) {
  printf("%s（count=%d，α=%.2f，最长链=%d）：\n", name, h->count,
         chain_load_factor(h), chain_longest(h));
  for (int i = 0; i < BUCKET_COUNT; ++i) {
    printf("  [%2d] ", i);
    for (Node *cur = h->buckets[i]; cur != NULL; cur = cur->next) {
      printf("%d -> ", cur->key);
    }
    printf("NULL\n");
  }
}

/* ------------------------- 测试 ------------------------- */

int main(void) {
  ChainHash h;
  chain_init(&h);
  int keys[] = {23, 34, 45, 56, 67, 78, 23, 89, 90, 101, 112};
  int n = (int)(sizeof(keys) / sizeof(keys[0]));

  printf("=== 1. 插入（23 会重复） ===\n");
  for (int i = 0; i < n; ++i) {
    int result = chain_insert(&h, keys[i]);
    printf("insert %3d：%s\n", keys[i],
           result == 1 ? "成功" : (result == 2 ? "已存在" : "内存失败"));
  }
  chain_print(&h, "链地址法哈希表");

  printf("\n=== 2. 查找 ===\n");
  int comparisons = 0;
  Node *node = chain_search(&h, 78, &comparisons);
  printf("查找 78：%s，比较 %d 次\n", node != NULL ? "找到" : "未找到",
         comparisons);
  node = chain_search(&h, 99, &comparisons);
  printf("查找 99：%s，比较 %d 次\n", node != NULL ? "找到" : "未找到",
         comparisons);

  printf("\n=== 3. 删除 ===\n");
  printf("删除 23：%s\n", chain_remove(&h, 23) ? "成功" : "未找到");
  printf("删除 99：%s\n", chain_remove(&h, 99) ? "成功" : "未找到");
  chain_print(&h, "删除后");

  printf("\n=== 4. 删除后重新插入 ===\n");
  printf("插入 23：%s\n", chain_insert(&h, 23) == 1 ? "成功" : "失败");
  printf("插入 23：%s\n", chain_insert(&h, 23) == 2 ? "已存在" : "异常");
  chain_print(&h, "重新插入后");

  printf("\n=== 5. 装填因子 ===\n");
  printf("count=%d，bucket=%d，α=%.2f\n", h.count, BUCKET_COUNT,
         chain_load_factor(&h));

  chain_destroy(&h);
  return 0;
}
