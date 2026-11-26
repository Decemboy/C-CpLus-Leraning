/*
 * 顺序表与链表的性能对比（简单基准）
 *
 * 对比三件事：
 *   1. 头部插入：顺序表要整体后移 O(n)，链表头插 O(1)
 *   2. 尾部插入：顺序表均摊 O(1)，链表维护尾指针也是 O(1)
 *   3. 随机访问：顺序表 O(1)，链表 O(n)
 *
 * 结果受编译器优化、机器性能影响，只看数量级，不必纠结具体毫秒。
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 20000
#define ACCESS_OPS 10000

typedef struct LNode {
  int data;
  struct LNode *next;
} LNode;

static double now_seconds(void) {
  return (double)clock() / (double)CLOCKS_PER_SEC;
}

int main(void) {
  int *seq = (int *)malloc((size_t)N * sizeof(int));
  LNode *head = NULL;
  LNode *tail = NULL;
  if (seq == NULL) {
    printf("内存分配失败\n");
    return 1;
  }

  /* 顺序表头部插入：每次都要把已有元素后移一位 */
  double t1 = now_seconds();
  int seq_len = 0;
  for (int i = 0; i < N; ++i) {
    for (int j = seq_len; j > 0; --j) {
      seq[j] = seq[j - 1];
    }
    seq[0] = i;
    seq_len++;
  }
  double t2 = now_seconds();
  printf("顺序表头部插入 %d 次：%.4f 秒\n", N, t2 - t1);

  /* 链表头部插入：只改指针 */
  t1 = now_seconds();
  for (int i = 0; i < N; ++i) {
    LNode *node = (LNode *)malloc(sizeof(LNode));
    if (node == NULL) {
      printf("内存分配失败\n");
      free(seq);
      return 1;
    }
    node->data = i;
    node->next = head;
    head = node;
    if (tail == NULL) {
      tail = node;
    }
  }
  t2 = now_seconds();
  printf("单链表头部插入 %d 次：%.4f 秒\n", N, t2 - t1);

  /* 顺序表随机访问 */
  volatile long long sink = 0;
  t1 = now_seconds();
  for (int k = 0; k < ACCESS_OPS; ++k) {
    int index = (k * 7919) % N;
    sink += seq[index];
  }
  t2 = now_seconds();
  printf("顺序表随机访问 %d 次：%.4f 秒（sink=%lld）\n", ACCESS_OPS, t2 - t1,
         sink);

  /* 链表随机访问：每次都从头走 index 步 */
  sink = 0;
  t1 = now_seconds();
  for (int k = 0; k < ACCESS_OPS; ++k) {
    int index = (k * 7919) % N;
    LNode *p = head;
    for (int step = 0; step < index && p != NULL; ++step) {
      p = p->next;
    }
    if (p != NULL) {
      sink += p->data;
    }
  }
  t2 = now_seconds();
  printf("单链表随机访问 %d 次：%.4f 秒（sink=%lld）\n", ACCESS_OPS, t2 - t1,
         sink);

  /* 释放链表 */
  while (head != NULL) {
    LNode *next = head->next;
    free(head);
    head = next;
  }
  free(seq);
  return 0;
}
