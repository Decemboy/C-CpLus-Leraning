/*
 * 单链表经典题型
 *
 * 包含：
 *   1. 链表反转（迭代）
 *   2. 环检测（Floyd 快慢指针）+ 找环入口
 *   3. 两个有序链表合并
 *   4. 两个链表相交节点查找
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
  int data;
  struct Node *next;
} Node;

static Node *new_node(int value) {
  Node *node = (Node *)malloc(sizeof(Node));
  if (node != NULL) {
    node->data = value;
    node->next = NULL;
  }
  return node;
}

static Node *build_list(const int *values, int n) {
  Node dummy = {0, NULL};
  Node *tail = &dummy;
  for (int i = 0; i < n; ++i) {
    Node *node = new_node(values[i]);
    if (node == NULL) {
      break;
    }
    tail->next = node;
    tail = node;
  }
  return dummy.next;
}

static void print_list(const Node *head) {
  for (const Node *p = head; p != NULL; p = p->next) {
    printf("%d", p->data);
    if (p->next != NULL) {
      printf(" -> ");
    }
  }
  printf("\n");
}

static void free_list(Node *head) {
  while (head != NULL) {
    Node *next = head->next;
    free(head);
    head = next;
  }
}

/* 1. 反转单链表，返回新的头结点 */
Node *reverse_list(Node *head) {
  Node *prev = NULL;
  Node *cur = head;
  while (cur != NULL) {
    Node *next = cur->next;
    cur->next = prev;
    prev = cur;
    cur = next;
  }
  return prev;
}

/* 2. 快慢指针判断是否有环，返回相遇点；无环返回 NULL */
Node *detect_cycle(Node *head) {
  Node *slow = head;
  Node *fast = head;
  while (fast != NULL && fast->next != NULL) {
    slow = slow->next;
    fast = fast->next->next;
    if (slow == fast) {
      return slow;
    }
  }
  return NULL;
}

/* 有环时找环入口：相遇后，一个指针回头结点，同速前进 */
Node *cycle_entry(Node *head) {
  Node *meet = detect_cycle(head);
  if (meet == NULL) {
    return NULL;
  }
  Node *p = head;
  while (p != meet) {
    p = p->next;
    meet = meet->next;
  }
  return p;
}

/* 3. 合并两个升序链表，返回新链表头（不破坏原链表） */
Node *merge_sorted(Node *a, Node *b) {
  Node dummy = {0, NULL};
  Node *tail = &dummy;
  while (a != NULL && b != NULL) {
    if (a->data <= b->data) {
      tail->next = new_node(a->data);
      a = a->next;
    } else {
      tail->next = new_node(b->data);
      b = b->next;
    }
    if (tail->next == NULL) {
      return NULL;
    }
    tail = tail->next;
  }
  Node *rest = (a != NULL) ? a : b;
  while (rest != NULL) {
    tail->next = new_node(rest->data);
    if (tail->next == NULL) {
      return NULL;
    }
    tail = tail->next;
    rest = rest->next;
  }
  return dummy.next;
}

/* 4. 两个链表相交，返回第一个公共结点；不相交返回 NULL */
Node *find_intersection(Node *a, Node *b) {
  int len_a = 0, len_b = 0;
  for (Node *p = a; p != NULL; p = p->next) {
    len_a++;
  }
  for (Node *p = b; p != NULL; p = p->next) {
    len_b++;
  }

  Node *pa = a;
  Node *pb = b;
  while (len_a > len_b) {
    pa = pa->next;
    len_a--;
  }
  while (len_b > len_a) {
    pb = pb->next;
    len_b--;
  }
  while (pa != NULL && pb != NULL && pa != pb) {
    pa = pa->next;
    pb = pb->next;
  }
  return pa;
}

int main(void) {
  int values[] = {1, 2, 3, 4, 5};
  Node *list = build_list(values, 5);

  printf("原链表：");
  print_list(list);
  list = reverse_list(list);
  printf("反转后：");
  print_list(list);
  free_list(list);

  /* 环检测：1 -> 2 -> 3 -> 4 -> 2 */
  Node *cycle = build_list(values, 4);
  cycle->next->next->next->next = cycle->next;
  Node *meet = detect_cycle(cycle);
  Node *entry = cycle_entry(cycle);
  printf("\n环检测：%s", meet != NULL ? "有环" : "无环");
  if (entry != NULL) {
    printf("，环入口 = %d", entry->data);
  }
  printf("\n");
  cycle->next->next->next->next = NULL; /* 断开环再释放 */
  free_list(cycle);

  /* 有序链表合并 */
  Node *a = build_list((int[]){1, 3, 5, 7}, 4);
  Node *b = build_list((int[]){2, 4, 6, 8, 10}, 5);
  Node *merged = merge_sorted(a, b);
  printf("\n合并有序链表：");
  print_list(merged);
  free_list(a);
  free_list(b);
  free_list(merged);

  /* 相交链表：A: 1 2 3 6 7，B: 4 5 6 */
  Node *shared = new_node(6);
  shared->next = new_node(7);
  Node *ia = new_node(1);
  ia->next = new_node(2);
  ia->next->next = new_node(3);
  ia->next->next->next = shared;
  Node *ib = new_node(4);
  ib->next = new_node(5);
  ib->next->next = shared;

  Node *cross = find_intersection(ia, ib);
  printf("\n相交节点：%d\n", cross != NULL ? cross->data : -1);
  /* ia 和 ib 共享 shared，不能分别 free_list，避免重复释放；进程结束自动回收 */

  return 0;
}
