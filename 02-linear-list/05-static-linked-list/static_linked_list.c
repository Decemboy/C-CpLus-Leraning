/*
 * 静态链表（用数组模拟链表）
 *
 * 每个结点保存 data 和 next（下一个结点在数组中的下标）。
 * 用 next == -1 表示链尾；空闲结点通过 free 指针串成空闲链表。
 * 适合不支持指针的环境，或者需要“下标定位”的题目。
 */
#include <stdio.h>

#define MAX_SIZE 10

typedef struct {
  int data;
  int next;
} StaticNode;

typedef struct {
  StaticNode nodes[MAX_SIZE];
  int head;   /* 头结点下标，-1 表示空表 */
  int free;   /* 空闲链表头下标 */
  int length;
} StaticList;

void static_init(StaticList *list) {
  list->head = -1;
  list->free = 0;
  list->length = 0;
  for (int i = 0; i < MAX_SIZE - 1; ++i) {
    list->nodes[i].next = i + 1;
  }
  list->nodes[MAX_SIZE - 1].next = -1;
}

static int static_malloc(StaticList *list) {
  if (list->free == -1) {
    return -1;
  }
  int index = list->free;
  list->free = list->nodes[index].next;
  return index;
}

static void static_free(StaticList *list, int index) {
  list->nodes[index].next = list->free;
  list->free = index;
}

/* 在下标 index 处插入，index 可取 0..length */
int static_insert(StaticList *list, int index, int value) {
  if (list == NULL || index < 0 || index > list->length) {
    return 0;
  }
  int new_index = static_malloc(list);
  if (new_index == -1) {
    return 0;
  }
  list->nodes[new_index].data = value;

  if (index == 0) {
    list->nodes[new_index].next = list->head;
    list->head = new_index;
  } else {
    int prev = list->head;
    for (int i = 0; i < index - 1; ++i) {
      prev = list->nodes[prev].next;
    }
    list->nodes[new_index].next = list->nodes[prev].next;
    list->nodes[prev].next = new_index;
  }
  list->length++;
  return 1;
}

int static_delete(StaticList *list, int index, int *out_value) {
  if (list == NULL || index < 0 || index >= list->length) {
    return 0;
  }

  int removed;
  if (index == 0) {
    removed = list->head;
    list->head = list->nodes[removed].next;
  } else {
    int prev = list->head;
    for (int i = 0; i < index - 1; ++i) {
      prev = list->nodes[prev].next;
    }
    removed = list->nodes[prev].next;
    list->nodes[prev].next = list->nodes[removed].next;
  }

  if (out_value != NULL) {
    *out_value = list->nodes[removed].data;
  }
  static_free(list, removed);
  list->length--;
  return 1;
}

int static_get(const StaticList *list, int index, int *out_value) {
  if (list == NULL || index < 0 || index >= list->length) {
    return 0;
  }
  int p = list->head;
  for (int i = 0; i < index; ++i) {
    p = list->nodes[p].next;
  }
  *out_value = list->nodes[p].data;
  return 1;
}

void static_print(const StaticList *list) {
  printf("length=%d: ", list->length);
  for (int p = list->head; p != -1; p = list->nodes[p].next) {
    printf("%d ", list->nodes[p].data);
  }
  printf("\n");
}

int main(void) {
  StaticList list;
  static_init(&list);

  for (int i = 1; i <= 5; ++i) {
    static_insert(&list, list.length, i * 10);
  }
  printf("尾插 5 个元素：");
  static_print(&list);

  static_insert(&list, 0, 5);
  static_insert(&list, 3, 35);
  printf("头插 5、下标 3 插入 35：");
  static_print(&list);

  int removed;
  static_delete(&list, 2, &removed);
  printf("删除下标 2（值 %d）：", removed);
  static_print(&list);

  int value;
  static_get(&list, 3, &value);
  printf("下标 3 的值：%d\n", value);

  /* 再插入两个元素，验证空闲结点被复用 */
  static_insert(&list, 1, 77);
  static_insert(&list, 1, 88);
  printf("连续两次在下标 1 插入：");
  static_print(&list);

  return 0;
}
