/*
 * 循环单链表 —— 完整操作版
 * ------------------------------------------------------------
 * 结构：
 *   头结点 -> 结点1 -> 结点2 -> ... -> 最后一个结点
 *      ^                                      |
 *      +--------------------------------------+
 *
 * 特点：
 *   - 最后一个结点的 next 指回头结点，形成环
 *   - 从任意结点出发都能遍历整个链表
 *   - 适合约瑟夫环、轮询调度、循环缓冲区
 *
 * 易错点：
 *   - 遍历结束条件不是 NULL，而是回到头结点
 *   - 插入/删除后要维护尾结点指针
 *   - 空表时 head->next 必须指向 head
 */

#include <stdio.h>
#include <stdlib.h>

typedef struct CNode {
  int data;
  struct CNode *next;
} CNode;

typedef struct {
  CNode *head; /* 头结点，既是哨兵也是环的入口 */
  CNode *tail; /* 尾结点，tail->next == head */
  int length;
} CircularList;

/* ------------------------- 初始化与销毁 ------------------------- */

int clist_init(CircularList *list) {
  if (list == NULL) {
    return 0;
  }
  list->head = (CNode *)malloc(sizeof(CNode));
  if (list->head == NULL) {
    list->tail = NULL;
    list->length = 0;
    return 0;
  }
  list->head->data = 0;
  list->head->next = list->head;
  list->tail = list->head;
  list->length = 0;
  return 1;
}

void clist_destroy(CircularList *list) {
  if (list == NULL || list->head == NULL) {
    return;
  }
  CNode *cur = list->head->next;
  while (cur != list->head) {
    CNode *next = cur->next;
    free(cur);
    cur = next;
  }
  free(list->head);
  list->head = list->tail = NULL;
  list->length = 0;
}

void clist_clear(CircularList *list) {
  if (list == NULL || list->head == NULL) {
    return;
  }
  CNode *cur = list->head->next;
  while (cur != list->head) {
    CNode *next = cur->next;
    free(cur);
    cur = next;
  }
  list->head->next = list->head;
  list->tail = list->head;
  list->length = 0;
}

int clist_empty(const CircularList *list) {
  return list == NULL || list->length == 0;
}

int clist_size(const CircularList *list) { return list == NULL ? 0 : list->length; }

/* ------------------------- 查找结点 ------------------------- */

/* 返回下标 index 的结点；index 从 0 开始 */
static CNode *clist_node_at(const CircularList *list, int index) {
  if (list == NULL || index < 0 || index >= list->length) {
    return NULL;
  }
  CNode *cur = list->head->next;
  for (int i = 0; i < index; ++i) {
    cur = cur->next;
  }
  return cur;
}

/* 返回下标 index 的前驱；index 合法范围 0..length */
static CNode *clist_prev_at(const CircularList *list, int index) {
  if (index == list->length) {
    return list->tail;
  }
  CNode *prev = list->head;
  for (int i = 0; i < index; ++i) {
    prev = prev->next;
  }
  return prev;
}

/* ------------------------- 插入 ------------------------- */

/* 在下标 index 插入；index == 0 头插，index == length 尾插 */
int clist_insert(CircularList *list, int index, int value) {
  if (list == NULL || list->head == NULL || index < 0 || index > list->length) {
    return 0;
  }
  CNode *prev = clist_prev_at(list, index);
  CNode *node = (CNode *)malloc(sizeof(CNode));
  if (node == NULL) {
    return 0;
  }
  node->data = value;
  node->next = prev->next;
  prev->next = node;
  if (prev == list->tail) {
    list->tail = node; /* 尾插后更新尾结点 */
  }
  list->length++;
  return 1;
}

int clist_push_front(CircularList *list, int value) {
  return clist_insert(list, 0, value);
}

int clist_push_back(CircularList *list, int value) {
  return list == NULL ? 0 : clist_insert(list, list->length, value);
}

/* ------------------------- 删除 ------------------------- */

int clist_delete(CircularList *list, int index, int *out_value) {
  if (list == NULL || list->head == NULL || index < 0 || index >= list->length) {
    return 0;
  }
  CNode *prev = clist_prev_at(list, index);
  CNode *target = prev->next;
  if (out_value != NULL) {
    *out_value = target->data;
  }
  prev->next = target->next;
  if (target == list->tail) {
    list->tail = prev; /* 删尾结点后回退尾指针 */
  }
  free(target);
  list->length--;
  return 1;
}

/* 删除第一个值为 value 的结点，返回原下标；找不到返回 -1 */
int clist_remove_value(CircularList *list, int value) {
  if (list == NULL || list->head == NULL) {
    return -1;
  }
  CNode *prev = list->head;
  int index = 0;
  while (prev->next != list->head) {
    if (prev->next->data == value) {
      CNode *target = prev->next;
      prev->next = target->next;
      if (target == list->tail) {
        list->tail = prev;
      }
      free(target);
      list->length--;
      return index;
    }
    prev = prev->next;
    index++;
  }
  return -1;
}

/* ------------------------- 访问与查找 ------------------------- */

int clist_get(const CircularList *list, int index, int *out_value) {
  CNode *node = clist_node_at(list, index);
  if (node == NULL || out_value == NULL) {
    return 0;
  }
  *out_value = node->data;
  return 1;
}

int clist_set(CircularList *list, int index, int value) {
  CNode *node = clist_node_at(list, index);
  if (node == NULL) {
    return 0;
  }
  node->data = value;
  return 1;
}

int clist_find(const CircularList *list, int value) {
  if (list == NULL || list->head == NULL) {
    return -1;
  }
  CNode *cur = list->head->next;
  int index = 0;
  while (cur != list->head) {
    if (cur->data == value) {
      return index;
    }
    cur = cur->next;
    index++;
  }
  return -1;
}

/* ------------------------- 约瑟夫环 ------------------------- */

/*
 * n 个人围成一圈，从 1 开始报数，报到 k 的人出圈。
 * 用循环链表模拟，输出出圈顺序。
 */
void josephus(int n, int k, const char *name) {
  if (n <= 0 || k <= 0) {
    return;
  }
  CircularList list;
  if (!clist_init(&list)) {
    return;
  }
  for (int i = 1; i <= n; ++i) {
    clist_push_back(&list, i);
  }

  printf("%s（n=%d，k=%d）：", name, n, k);
  int pos = 0;
  while (list.length > 1) {
    pos = (pos + k - 1) % list.length; /* 当前出圈人的下标 */
    int out;
    clist_delete(&list, pos, &out);
    printf("%d ", out);
    if (pos == list.length) {
      pos = 0; /* 删除的是最后一个，下一轮从头开始 */
    }
  }
  printf("最后剩下：%d\n", list.head->next->data);
  clist_destroy(&list);
}

void clist_print(const CircularList *list, const char *name) {
  printf("%s：length=%d，head -> ", name, clist_size(list));
  if (list != NULL && list->head != NULL) {
    CNode *cur = list->head->next;
    while (cur != list->head) {
      printf("%d -> ", cur->data);
      cur = cur->next;
    }
  }
  printf("head（回到起点）\n");
}

/* ------------------------- 测试 ------------------------- */

int main(void) {
  CircularList list;
  if (!clist_init(&list)) {
    printf("循环链表初始化失败\n");
    return 1;
  }

  printf("=== 1. 尾插 ===\n");
  for (int i = 1; i <= 5; ++i) {
    clist_push_back(&list, i * 10);
  }
  clist_print(&list, "尾插 10..50");

  printf("\n=== 2. 头插与中间插入 ===\n");
  clist_push_front(&list, 5);
  clist_insert(&list, 3, 35);
  clist_insert(&list, list.length, 60);
  clist_print(&list, "头插 5、下标 3 插入 35、尾插 60");

  printf("\n=== 3. 边界检查 ===\n");
  printf("下标 %d 插入：%s\n", list.length + 1,
         clist_insert(&list, list.length + 1, 999) ? "成功" : "失败");
  printf("下标 %d 删除：%s\n", list.length,
         clist_delete(&list, list.length, NULL) ? "成功" : "失败");

  printf("\n=== 4. 删除与按值删除 ===\n");
  int removed;
  clist_delete(&list, 2, &removed);
  printf("删除下标 2，值 = %d\n", removed);
  printf("删除值 35，原下标 = %d\n", clist_remove_value(&list, 35));
  clist_print(&list, "删除后");

  printf("\n=== 5. 访问、修改与查找 ===\n");
  int value;
  if (clist_get(&list, 4, &value)) {
    printf("下标 4 的值 = %d\n", value);
  }
  clist_set(&list, 4, 99);
  printf("把下标 4 改成 99，查找 99 的下标 = %d\n", clist_find(&list, 99));

  printf("\n=== 6. 约瑟夫环 ===\n");
  josephus(8, 3, "8 人报数到 3 出圈");
  josephus(5, 2, "5 人报数到 2 出圈");

  clist_destroy(&list);
  return 0;
}
