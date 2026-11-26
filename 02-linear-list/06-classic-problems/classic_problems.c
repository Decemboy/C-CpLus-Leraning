/*
 * 单链表经典题型 —— 详细版
 * ------------------------------------------------------------
 * 包含：
 *   1. 原地反转
 *   2. 环检测（Floyd 快慢指针）与环入口
 *   3. 两个有序链表合并
 *   4. 两个链表相交结点
 *   5. 中间结点（快慢指针）
 *   6. 删除倒数第 n 个结点（双指针 + 哑结点）
 *
 * 这些题的核心不是背代码，而是掌握：
 *   - 指针改写顺序
 *   - 快慢指针
 *   - 哑结点统一边界
 *   - 双指针保持“距离”
 *   - 链表相交比较的是结点地址，不是 data
 */

#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
  int data;
  struct Node *next;
} Node;

/* ------------------------- 基础工具 ------------------------- */

static Node *new_node(int value) {
  Node *node = (Node *)malloc(sizeof(Node));
  if (node == NULL) {
    return NULL;
  }
  node->data = value;
  node->next = NULL;
  return node;
}

/* 尾插，返回头指针；空表时创建第一个结点 */
static Node *append(Node *head, int value) {
  Node *node = new_node(value);
  if (node == NULL) {
    return head;
  }
  if (head == NULL) {
    return node;
  }
  Node *tail = head;
  while (tail->next != NULL) {
    tail = tail->next;
  }
  tail->next = node;
  return head;
}

static Node *build_list(const int *values, int n) {
  Node *head = NULL;
  for (int i = 0; i < n; ++i) {
    head = append(head, values[i]);
  }
  return head;
}

static void print_list(const Node *head, const char *name) {
  printf("%s：", name);
  for (const Node *cur = head; cur != NULL; cur = cur->next) {
    printf("%d -> ", cur->data);
  }
  printf("NULL\n");
}

static void free_list(Node *head) {
  while (head != NULL) {
    Node *next = head->next;
    free(head);
    head = next;
  }
}

/* ------------------------- 1. 反转 ------------------------- */

/*
 * 三指针法：
 *   prev 保存已反转部分的头
 *   cur  当前待反转结点
 *   next 先保存 cur 的后继，防止断链
 */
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

/* ------------------------- 2. 环检测与入口 ------------------------- */

/*
 * 快慢指针相遇说明有环。
 * 设头到入口距离 a，入口到相遇点距离 b，环长 L：
 *   慢指针走 a+b，快指针走 a+b+kL
 *   快指针速度是慢指针 2 倍：2(a+b) = a+b+kL
 *   得 a = kL-b，因此从头和相遇点同时走，会在入口相遇。
 */
Node *detect_cycle(Node *head) {
  Node *slow = head;
  Node *fast = head;
  while (fast != NULL && fast->next != NULL) {
    slow = slow->next;
    fast = fast->next->next;
    if (slow == fast) {
      return slow; /* 返回相遇点 */
    }
  }
  return NULL;
}

Node *cycle_entry(Node *head) {
  Node *meeting = detect_cycle(head);
  if (meeting == NULL) {
    return NULL;
  }
  Node *p1 = head;
  Node *p2 = meeting;
  while (p1 != p2) {
    p1 = p1->next;
    p2 = p2->next;
  }
  return p1;
}

/* ------------------------- 3. 合并两个有序链表 ------------------------- */

/*
 * 用哑结点避免“第一个结点”特判。
 * 每次把较小的结点接到 tail 后面，最后接剩余部分。
 */
Node *merge_sorted(Node *a, Node *b) {
  Node dummy;
  dummy.data = 0;
  dummy.next = NULL;
  Node *tail = &dummy;

  while (a != NULL && b != NULL) {
    if (a->data <= b->data) {
      tail->next = a;
      a = a->next;
    } else {
      tail->next = b;
      b = b->next;
    }
    tail = tail->next;
  }
  tail->next = (a != NULL) ? a : b;
  return dummy.next;
}

/* ------------------------- 4. 相交结点 ------------------------- */

/*
 * 先求两个链表长度，让长的先走长度差；
 * 然后同步前进，第一次指针相同就是相交结点。
 * 注意：比较的是结点地址，不是 data。
 */
Node *find_intersection(Node *a, Node *b) {
  int len_a = 0;
  int len_b = 0;
  for (Node *p = a; p != NULL; p = p->next) len_a++;
  for (Node *p = b; p != NULL; p = p->next) len_b++;

  Node *longer = a;
  Node *shorter = b;
  int diff = len_a - len_b;
  if (diff < 0) {
    longer = b;
    shorter = a;
    diff = -diff;
  }
  for (int i = 0; i < diff; ++i) {
    longer = longer->next;
  }
  while (longer != NULL && shorter != NULL) {
    if (longer == shorter) {
      return longer;
    }
    longer = longer->next;
    shorter = shorter->next;
  }
  return NULL;
}

/* ------------------------- 5. 中间结点 ------------------------- */

/* 偶数个结点时返回偏左的中间结点 */
Node *middle_node(Node *head) {
  Node *slow = head;
  Node *fast = head;
  while (fast != NULL && fast->next != NULL && fast->next->next != NULL) {
    slow = slow->next;
    fast = fast->next->next;
  }
  return slow;
}

/* ------------------------- 6. 删除倒数第 n 个结点 ------------------------- */

/*
 * 哑结点 + 双指针：
 *   first 先走 n+1 步，然后 first/second 同步走；
 *   当 first 到 NULL 时，second 正好在待删除结点的前驱。
 */
Node *remove_nth_from_end(Node *head, int n) {
  if (n <= 0) {
    return head;
  }
  Node dummy;
  dummy.data = 0;
  dummy.next = head;
  Node *first = &dummy;
  Node *second = &dummy;

  for (int i = 0; i <= n; ++i) {
    if (first == NULL) {
      return head; /* n 大于链表长度 */
    }
    first = first->next;
  }
  while (first != NULL) {
    first = first->next;
    second = second->next;
  }
  Node *target = second->next;
  if (target != NULL) {
    second->next = target->next;
    free(target);
  }
  return dummy.next;
}

/* ------------------------- 测试 ------------------------- */

int main(void) {
  printf("=== 1. 反转链表 ===\n");
  int a[] = {1, 2, 3, 4, 5};
  Node *list = build_list(a, 5);
  print_list(list, "原链表");
  list = reverse_list(list);
  print_list(list, "反转后");
  free_list(list);

  printf("\n=== 2. 环检测与入口 ===\n");
  int c[] = {1, 2, 3, 4, 5, 6};
  Node *cycle = build_list(c, 6);
  Node *tail = cycle;
  while (tail->next != NULL) tail = tail->next;
  Node *entry = cycle->next->next; /* 结点 3 */
  tail->next = entry;
  Node *meeting = detect_cycle(cycle);
  Node *found_entry = cycle_entry(cycle);
  printf("是否有环：%s\n", meeting != NULL ? "是" : "否");
  printf("环入口：%d\n", found_entry != NULL ? found_entry->data : -1);
  tail->next = NULL; /* 断环，才能安全释放 */
  free_list(cycle);

  printf("\n=== 3. 合并两个有序链表 ===\n");
  int a1[] = {2, 4, 6, 8};
  int b1[] = {1, 3, 5, 7, 9};
  Node *left = build_list(a1, 4);
  Node *right = build_list(b1, 5);
  print_list(left, "链表 A");
  print_list(right, "链表 B");
  Node *merged = merge_sorted(left, right);
  print_list(merged, "合并结果");
  free_list(merged);

  printf("\n=== 4. 相交结点 ===\n");
  int shared_values[] = {6, 7, 8};
  Node *shared = build_list(shared_values, 3);
  Node *ha = build_list((int[]){1, 2}, 2);
  Node *hb = build_list((int[]){3, 4}, 2);
  Node *pa = ha;
  while (pa->next != NULL) pa = pa->next;
  pa->next = shared; /* A 接到公共段 */
  Node *pb = hb;
  while (pb->next != NULL) pb = pb->next;
  pb->next = shared; /* B 接到同一个公共段 */
  print_list(ha, "链表 A");
  print_list(hb, "链表 B");
  Node *intersection = find_intersection(ha, hb);
  printf("相交结点：%d\n", intersection != NULL ? intersection->data : -1);
  /* 先释放 B 的前缀，再释放 A（A 会带着公共段一起释放） */
  pb = hb;
  while (pb != shared) {
    Node *next = pb->next;
    free(pb);
    pb = next;
  }
  free_list(ha);

  printf("\n=== 5. 中间结点 ===\n");
  int m[] = {1, 2, 3, 4, 5, 6};
  Node *mid_list = build_list(m, 6);
  Node *mid = middle_node(mid_list);
  printf("中间结点（偏左）：%d\n", mid != NULL ? mid->data : -1);
  free_list(mid_list);

  printf("\n=== 6. 删除倒数第 n 个结点 ===\n");
  int r[] = {1, 2, 3, 4, 5};
  Node *remove_list = build_list(r, 5);
  print_list(remove_list, "删除前");
  remove_list = remove_nth_from_end(remove_list, 2);
  print_list(remove_list, "删除倒数第 2 个后");
  free_list(remove_list);

  return 0;
}
