/*
 * 双链表 —— 带头尾哨兵完整操作版
 * ------------------------------------------------------------
 * 结构：
 *   head <-> 结点1 <-> 结点2 <-> ... <-> tail
 *   head、tail 是哨兵，不存有效数据
 *
 * 优点：
 *   - 已知结点时，插入/删除 O(1)
 *   - 可以双向遍历
 *   - 头尾哨兵让头插、尾插、头删、尾删都不用特判
 *
 * 易错点：
 *   - 插入时先接新结点的 prev/next，再改原结点的指针
 *   - 删除时要同时改前驱的 next 和后继的 prev
 *   - 反转时每个结点的 next/prev 都要交换，最后交换 head/tail
 */

#include <stdio.h>
#include <stdlib.h>

typedef struct DNode {
  int data;
  struct DNode *prev;
  struct DNode *next;
} DNode;

typedef struct {
  DNode *head; /* 头哨兵 */
  DNode *tail; /* 尾哨兵 */
  int length;
} DoubleList;

/* ------------------------- 初始化与销毁 ------------------------- */

int dlist_init(DoubleList *list) {
  if (list == NULL) {
    return 0;
  }
  DNode *head = (DNode *)malloc(sizeof(DNode));
  DNode *tail = (DNode *)malloc(sizeof(DNode));
  if (head == NULL || tail == NULL) {
    free(head);
    free(tail);
    list->head = list->tail = NULL;
    list->length = 0;
    return 0;
  }
  head->data = 0;
  head->prev = NULL;
  head->next = tail;
  tail->data = 0;
  tail->prev = head;
  tail->next = NULL;
  list->head = head;
  list->tail = tail;
  list->length = 0;
  return 1;
}

void dlist_destroy(DoubleList *list) {
  if (list == NULL) {
    return;
  }
  DNode *cur = list->head;
  while (cur != NULL) {
    DNode *next = cur->next;
    free(cur);
    cur = next;
  }
  list->head = list->tail = NULL;
  list->length = 0;
}

void dlist_clear(DoubleList *list) {
  if (list == NULL || list->head == NULL) {
    return;
  }
  DNode *cur = list->head->next;
  while (cur != list->tail) {
    DNode *next = cur->next;
    free(cur);
    cur = next;
  }
  list->head->next = list->tail;
  list->tail->prev = list->head;
  list->length = 0;
}

int dlist_empty(const DoubleList *list) {
  return list == NULL || list->length == 0;
}

int dlist_size(const DoubleList *list) { return list == NULL ? 0 : list->length; }

/* ------------------------- 查找结点 ------------------------- */

/* 返回下标 index 的结点；根据距离头/尾的远近选择遍历方向 */
static DNode *dlist_node_at(const DoubleList *list, int index) {
  if (list == NULL || index < 0 || index >= list->length) {
    return NULL;
  }
  if (index < list->length / 2) {
    DNode *cur = list->head->next;
    for (int i = 0; i < index; ++i) {
      cur = cur->next;
    }
    return cur;
  }
  DNode *cur = list->tail->prev;
  for (int i = list->length - 1; i > index; --i) {
    cur = cur->prev;
  }
  return cur;
}

/* ------------------------- 插入 ------------------------- */

/* 在下标 index 插入；index == 0 头插，index == length 尾插 */
int dlist_insert(DoubleList *list, int index, int value) {
  if (list == NULL || list->head == NULL || index < 0 || index > list->length) {
    return 0;
  }
  DNode *target = (index == list->length) ? list->tail : dlist_node_at(list, index);
  DNode *node = (DNode *)malloc(sizeof(DNode));
  if (node == NULL) {
    return 0;
  }
  node->data = value;
  node->prev = target->prev;
  node->next = target;
  target->prev->next = node;
  target->prev = node;
  list->length++;
  return 1;
}

int dlist_push_front(DoubleList *list, int value) {
  return dlist_insert(list, 0, value);
}

int dlist_push_back(DoubleList *list, int value) {
  return list == NULL ? 0 : dlist_insert(list, list->length, value);
}

/* ------------------------- 删除 ------------------------- */

/* 删除下标 index 的结点；值写入 out_value */
int dlist_delete(DoubleList *list, int index, int *out_value) {
  if (list == NULL || list->head == NULL || index < 0 || index >= list->length) {
    return 0;
  }
  DNode *target = dlist_node_at(list, index);
  if (out_value != NULL) {
    *out_value = target->data;
  }
  target->prev->next = target->next;
  target->next->prev = target->prev;
  free(target);
  list->length--;
  return 1;
}

/* 删除第一个值为 value 的结点，返回原下标；找不到返回 -1 */
int dlist_remove_value(DoubleList *list, int value) {
  if (list == NULL || list->head == NULL) {
    return -1;
  }
  int index = 0;
  for (DNode *cur = list->head->next; cur != list->tail;
       cur = cur->next, ++index) {
    if (cur->data == value) {
      cur->prev->next = cur->next;
      cur->next->prev = cur->prev;
      free(cur);
      list->length--;
      return index;
    }
  }
  return -1;
}

/* ------------------------- 访问与查找 ------------------------- */

int dlist_get(const DoubleList *list, int index, int *out_value) {
  DNode *node = dlist_node_at(list, index);
  if (node == NULL || out_value == NULL) {
    return 0;
  }
  *out_value = node->data;
  return 1;
}

int dlist_set(DoubleList *list, int index, int value) {
  DNode *node = dlist_node_at(list, index);
  if (node == NULL) {
    return 0;
  }
  node->data = value;
  return 1;
}

int dlist_find(const DoubleList *list, int value) {
  if (list == NULL || list->head == NULL) {
    return -1;
  }
  int index = 0;
  for (DNode *cur = list->head->next; cur != list->tail;
       cur = cur->next, ++index) {
    if (cur->data == value) {
      return index;
    }
  }
  return -1;
}

/* ------------------------- 进阶操作 ------------------------- */

/* 原地反转：交换每个结点的 prev/next，最后交换 head/tail */
void dlist_reverse(DoubleList *list) {
  if (list == NULL || list->head == NULL || list->length < 2) {
    return;
  }
  DNode *cur = list->head;
  while (cur != NULL) {
    DNode *next = cur->next;
    cur->next = cur->prev;
    cur->prev = next;
    cur = next;
  }
  DNode *temp = list->head;
  list->head = list->tail;
  list->tail = temp;
}

void dlist_print_forward(const DoubleList *list, const char *name) {
  printf("%s（正向）：", name);
  if (list != NULL && list->head != NULL) {
    for (DNode *cur = list->head->next; cur != list->tail; cur = cur->next) {
      printf("%d <-> ", cur->data);
    }
  }
  printf("NULL\n");
}

void dlist_print_backward(const DoubleList *list, const char *name) {
  printf("%s（反向）：", name);
  if (list != NULL && list->tail != NULL) {
    for (DNode *cur = list->tail->prev; cur != list->head; cur = cur->prev) {
      printf("%d <-> ", cur->data);
    }
  }
  printf("NULL\n");
}

/* ------------------------- 测试 ------------------------- */

int main(void) {
  DoubleList list;
  if (!dlist_init(&list)) {
    printf("双链表初始化失败\n");
    return 1;
  }

  printf("=== 1. 尾插 ===\n");
  for (int i = 1; i <= 5; ++i) {
    dlist_push_back(&list, i * 10);
  }
  dlist_print_forward(&list, "尾插 10..50");
  dlist_print_backward(&list, "尾插 10..50");

  printf("\n=== 2. 头插与中间插入 ===\n");
  dlist_push_front(&list, 5);
  dlist_insert(&list, 3, 35);
  dlist_insert(&list, list.length, 60);
  dlist_print_forward(&list, "头插 5、下标 3 插入 35、尾插 60");

  printf("\n=== 3. 边界检查 ===\n");
  printf("下标 %d 插入：%s\n", list.length + 1,
         dlist_insert(&list, list.length + 1, 999) ? "成功" : "失败");
  printf("下标 %d 删除：%s\n", list.length,
         dlist_delete(&list, list.length, NULL) ? "成功" : "失败");

  printf("\n=== 4. 删除与按值删除 ===\n");
  int removed;
  dlist_delete(&list, 3, &removed);
  printf("删除下标 3，值 = %d\n", removed);
  printf("删除值 35，原下标 = %d\n", dlist_remove_value(&list, 35));
  dlist_print_forward(&list, "删除后");

  printf("\n=== 5. 访问、修改与查找 ===\n");
  int value;
  if (dlist_get(&list, 4, &value)) {
    printf("下标 4 的值 = %d\n", value);
  }
  dlist_set(&list, 4, 99);
  printf("把下标 4 改成 99，查找 99 的下标 = %d\n", dlist_find(&list, 99));

  printf("\n=== 6. 原地反转 ===\n");
  dlist_reverse(&list);
  dlist_print_forward(&list, "反转后");
  dlist_print_backward(&list, "反转后");

  dlist_destroy(&list);
  return 0;
}
