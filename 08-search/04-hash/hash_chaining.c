/*
 * 哈希查找：链地址法（拉链法）
 *
 * 哈希表的每个桶保存一个单链表，所有哈希到同一位置的元素挂在同一链表上。
 * 冲突不会“占用”其他位置，装填因子可以大于 1。
 * 查找时间 = 计算哈希 + 遍历链表。
 */
#include <stdio.h>
#include <stdlib.h>

#define M 7

typedef struct Node {
  int key;
  struct Node *next;
} Node;

typedef struct {
  Node *buckets[M];
  int count;
} HashTable;

void hash_init(HashTable *h) {
  for (int i = 0; i < M; ++i) {
    h->buckets[i] = NULL;
  }
  h->count = 0;
}

int hash_func(int key) { return ((key % M) + M) % M; }

int hash_insert(HashTable *h, int key) {
  int pos = hash_func(key);
  for (Node *p = h->buckets[pos]; p != NULL; p = p->next) {
    if (p->key == key) {
      return 1;
    }
  }
  Node *node = (Node *)malloc(sizeof(Node));
  if (node == NULL) {
    return 0;
  }
  node->key = key;
  node->next = h->buckets[pos];
  h->buckets[pos] = node;
  h->count++;
  return 1;
}

int hash_search(const HashTable *h, int key, int *comparisons) {
  int pos = hash_func(key);
  *comparisons = 0;
  for (const Node *p = h->buckets[pos]; p != NULL; p = p->next) {
    (*comparisons)++;
    if (p->key == key) {
      return pos;
    }
  }
  return -1;
}

void hash_print(const HashTable *h) {
  printf("链地址法（装填因子 %.2f）：\n", (double)h->count / M);
  for (int i = 0; i < M; ++i) {
    printf("  [%d]: ", i);
    for (const Node *p = h->buckets[i]; p != NULL; p = p->next) {
      printf("%d -> ", p->key);
    }
    printf("NULL\n");
  }
}

void hash_destroy(HashTable *h) {
  for (int i = 0; i < M; ++i) {
    Node *p = h->buckets[i];
    while (p != NULL) {
      Node *next = p->next;
      free(p);
      p = next;
    }
    h->buckets[i] = NULL;
  }
  h->count = 0;
}

int main(void) {
  int keys[] = {15, 22, 8, 17, 29, 36, 45, 50};
  int n = (int)(sizeof(keys) / sizeof(keys[0]));

  HashTable h;
  hash_init(&h);
  for (int i = 0; i < n; ++i) {
    hash_insert(&h, keys[i]);
  }

  hash_print(&h);

  int comparisons;
  int pos = hash_search(&h, 29, &comparisons);
  printf("\n查找 29：桶 %d，比较 %d 次\n", pos, comparisons);

  pos = hash_search(&h, 99, &comparisons);
  printf("查找 99：%s，比较 %d 次\n", pos == -1 ? "未找到" : "找到", comparisons);

  hash_destroy(&h);
  return 0;
}
