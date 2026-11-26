/*
 * 单链表 —— 带头结点完整操作版
 * ------------------------------------------------------------
 * 为什么用“头结点”（dummy head）：
 *   1. 头插、头删不用单独改 head 指针
 *   2. 空表和非空表操作统一
 *   3. 插入/删除时总能找到前驱结点
 *
 * 知识点：
 *   - 按位置访问 O(n)
 *   - 已知前驱时插入/删除 O(1)
 *   - 头插 O(1)，尾插维护 tail 时 O(1)
 *   - 原地反转 O(n) / O(1)
 *   - 快慢指针求中间结点
 *
 * 易错点：
 *   - 删除结点后要 free，不能只改指针
 *   - 反转后 head->next 要指向新的首结点
 *   - 遍历时先保存 next，再释放当前结点
 */

#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
  int data;
  struct Node *next;
} Node;

typedef struct {
  Node *head; /* 头结点，不存有效数据 */
  int length;
} SinglyList;

/* ------------------------- 初始化与销毁 ------------------------- */

int list_init(SinglyList *list) {
  if (list == NULL) {
    return 0;
  }
  list->head = (Node *)malloc(sizeof(Node));
  if (list->head == NULL) {
    list->length = 0;
    return 0;
  }
  list->head->data = 0;
  list->head->next = NULL;
  list->length = 0;
  return 1;
}

void list_destroy(SinglyList *list) {
  if (list == NULL) {
    return;
  }
  Node *cur = list->head;
  while (cur != NULL) {
    Node *next = cur->next;
    free(cur);
    cur = next;
  }
  list->head = NULL;
  list->length = 0;
}

void list_clear(SinglyList *list) {
  if (list == NULL || list->head == NULL) {
    return;
  }
  Node *cur = list->head->next;
  while (cur != NULL) {
    Node *next = cur->next;
    free(cur);
    cur = next;
  }
  list->head->next = NULL;
  list->length = 0;
}

int list_empty(const SinglyList *list) {
  return list == NULL || list->length == 0;
}

int list_size(const SinglyList *list) { return list == NULL ? 0 : list->length; }

/* ------------------------- 查找结点 ------------------------- */

/* 返回下标为 index 的结点；index 从 0 开始 */
static Node *node_at(const SinglyList *list, int index) {
  if (list == NULL || index < 0 || index >= list->length) {
    return NULL;
  }
  Node *cur = list->head->next;
  for (int i = 0; i < index; ++i) {
    cur = cur->next;
  }
  return cur;
}

/* 返回下标 index 的前驱结点；index 合法范围 0..length */
static Node *prev_at(const SinglyList *list, int index) {
  Node *prev = list->head;
  for (int i = 0; i < index; ++i) {
    prev = prev->next;
  }
  return prev;
}

/* ------------------------- 插入 ------------------------- */

/*
 * 在下标 index 插入 value。
 * index == 0 头插；index == length 尾插。
 */
int list_insert(SinglyList *list, int index, int value) {
  if (list == NULL || list->head == NULL || index < 0 || index > list->length) {
    return 0;
  }
  Node *prev = prev_at(list, index);
  Node *node = (Node *)malloc(sizeof(Node));
  if (node == NULL) {
    return 0;
  }
  node->data = value;
  node->next = prev->next;
  prev->next = node;
  list->length++;
  return 1;
}

int list_push_front(SinglyList *list, int value) { return list_insert(list, 0, value); }

int list_push_back(SinglyList *list, int value) {
  return list == NULL ? 0 : list_insert(list, list->length, value);
}

/* ------------------------- 删除 ------------------------- */

/* 删除下标 index 的结点，值写入 out_value（可为 NULL） */
int list_delete(SinglyList *list, int index, int *out_value) {
  if (list == NULL || list->head == NULL || index < 0 || index >= list->length) {
    return 0;
  }
  Node *prev = prev_at(list, index);
  Node *target = prev->next;
  if (out_value != NULL) {
    *out_value = target->data;
  }
  prev->next = target->next;
  free(target);
  list->length--;
  return 1;
}

/* 删除第一个值为 value 的结点，返回原下标；找不到返回 -1 */
int list_remove_value(SinglyList *list, int value) {
  if (list == NULL || list->head == NULL) {
    return -1;
  }
  Node *prev = list->head;
  while (prev->next != NULL) {
    if (prev->next->data == value) {
      Node *target = prev->next;
      int index = 0;
      for (Node *p = list->head->next; p != target; p = p->next) {
        index++;
      }
      prev->next = target->next;
      free(target);
      list->length--;
      return index;
    }
    prev = prev->next;
  }
  return -1;
}

/* ------------------------- 访问与查找 ------------------------- */

int list_get(const SinglyList *list, int index, int *out_value) {
  if (out_value == NULL) {
    return 0;
  }
  Node *node = node_at(list, index);
  if (node == NULL) {
    return 0;
  }
  *out_value = node->data;
  return 1;
}

int list_set(SinglyList *list, int index, int value) {
  Node *node = node_at(list, index);
  if (node == NULL) {
    return 0;
  }
  node->data = value;
  return 1;
}

/* 按值查找第一个匹配结点，返回下标；找不到返回 -1 */
int list_find(const SinglyList *list, int value) {
  if (list == NULL || list->head == NULL) {
    return -1;
  }
  int index = 0;
  for (Node *cur = list->head->next; cur != NULL; cur = cur->next, ++index) {
    if (cur->data == value) {
      return index;
    }
  }
  return -1;
}

/* ------------------------- 进阶操作 ------------------------- */

/* 原地反转：prev/cur/next 三指针，最后接回头结点 */
void list_reverse(SinglyList *list) {
  if (list == NULL || list->head == NULL || list->length < 2) {
    return;
  }
  Node *prev = NULL;
  Node *cur = list->head->next;
  while (cur != NULL) {
    Node *next = cur->next;
    cur->next = prev;
    prev = cur;
    cur = next;
  }
  list->head->next = prev;
}

/* 快慢指针求中间结点；偶数个结点时返回偏左的那个 */
Node *list_middle(const SinglyList *list) {
  if (list == NULL || list->head == NULL || list->head->next == NULL) {
    return NULL;
  }
  Node *slow = list->head->next;
  Node *fast = list->head->next;
  while (fast->next != NULL && fast->next->next != NULL) {
    slow = slow->next;
    fast = fast->next->next;
  }
  return slow;
}

/* 删除有序单链表中的重复结点（只保留第一个） */
void list_remove_duplicates_sorted(SinglyList *list) {
  if (list == NULL || list->head == NULL) {
    return;
  }
  Node *cur = list->head->next;
  while (cur != NULL && cur->next != NULL) {
    if (cur->data == cur->next->data) {
      Node *dup = cur->next;
      cur->next = dup->next;
      free(dup);
      list->length--;
    } else {
      cur = cur->next;
    }
  }
}

void list_print(const SinglyList *list, const char *name) {
  printf("%s：length=%d，head -> ", name, list_size(list));
  if (list != NULL && list->head != NULL) {
    for (Node *cur = list->head->next; cur != NULL; cur = cur->next) {
      printf("%d -> ", cur->data);
    }
  }
  printf("NULL\n");
}

/* ------------------------- 测试 ------------------------- */

int main(void) {
  SinglyList list;
  if (!list_init(&list)) {
    printf("单链表初始化失败\n");
    return 1;
  }

  printf("=== 1. 尾插 ===\n");
  for (int i = 1; i <= 5; ++i) {
    list_push_back(&list, i * 10);
  }
  list_print(&list, "尾插 10..50");

  printf("\n=== 2. 头插与中间插入 ===\n");
  list_push_front(&list, 5);
  list_insert(&list, 3, 35);
  list_insert(&list, list.length, 60);
  list_print(&list, "头插 5、下标 3 插入 35、尾插 60");

  printf("\n=== 3. 边界检查 ===\n");
  printf("下标 %d 插入：%s\n", list.length + 1,
         list_insert(&list, list.length + 1, 999) ? "成功" : "失败");
  printf("下标 %d 删除：%s\n", list.length,
         list_delete(&list, list.length, NULL) ? "成功" : "失败");

  printf("\n=== 4. 删除 ===\n");
  int removed;
  list_delete(&list, 2, &removed);
  printf("删除下标 2，值 = %d\n", removed);
  int removed_index = list_remove_value(&list, 35);
  printf("删除值 35，原下标 = %d\n", removed_index);
  list_print(&list, "删除后");

  printf("\n=== 5. 查找、访问与修改 ===\n");
  int value;
  if (list_get(&list, 3, &value)) {
    printf("下标 3 的值 = %d\n", value);
  }
  list_set(&list, 3, 99);
  printf("把下标 3 改成 99，查找 99 的下标 = %d\n", list_find(&list, 99));

  printf("\n=== 6. 中间结点与反转 ===\n");
  Node *middle = list_middle(&list);
  printf("中间结点 = %d\n", middle == NULL ? -1 : middle->data);
  list_reverse(&list);
  list_print(&list, "反转后");

  printf("\n=== 7. 有序链表去重 ===\n");
  SinglyList sorted;
  list_init(&sorted);
  int values[] = {1, 1, 2, 3, 3, 3, 4, 5, 5};
  for (int i = 0; i < (int)(sizeof(values) / sizeof(values[0])); ++i) {
    list_push_back(&sorted, values[i]);
  }
  list_print(&sorted, "去重前");
  list_remove_duplicates_sorted(&sorted);
  list_print(&sorted, "去重后");

  list_destroy(&sorted);
  list_destroy(&list);
  return 0;
}
