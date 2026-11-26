/*
 * 顺序表（动态数组实现）
 *
 * 特点：逻辑相邻的元素在物理内存中也相邻，支持 O(1) 随机访问。
 * 插入/删除平均需要移动一半元素，时间复杂度 O(n)。
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct {
  int *data;
  int length;
  int capacity;
} SeqList;

int seq_init(SeqList *list, int capacity) {
  if (list == NULL || capacity <= 0) {
    return 0;
  }
  list->data = (int *)malloc((size_t)capacity * sizeof(int));
  if (list->data == NULL) {
    return 0;
  }
  list->length = 0;
  list->capacity = capacity;
  return 1;
}

int seq_reserve(SeqList *list, int new_capacity) {
  if (list == NULL || new_capacity <= list->capacity) {
    return 1;
  }
  int *new_data = (int *)realloc(list->data, (size_t)new_capacity * sizeof(int));
  if (new_data == NULL) {
    return 0;
  }
  list->data = new_data;
  list->capacity = new_capacity;
  return 1;
}

/* 在下标 index 处插入，index 可取 0..length */
int seq_insert(SeqList *list, int index, int value) {
  if (list == NULL || index < 0 || index > list->length) {
    return 0;
  }
  if (list->length == list->capacity &&
      !seq_reserve(list, list->capacity * 2)) {
    return 0;
  }
  for (int i = list->length; i > index; --i) {
    list->data[i] = list->data[i - 1];
  }
  list->data[index] = value;
  list->length++;
  return 1;
}

/* 删除下标 index 处的元素 */
int seq_delete(SeqList *list, int index, int *out_value) {
  if (list == NULL || index < 0 || index >= list->length) {
    return 0;
  }
  if (out_value != NULL) {
    *out_value = list->data[index];
  }
  for (int i = index; i < list->length - 1; ++i) {
    list->data[i] = list->data[i + 1];
  }
  list->length--;
  return 1;
}

int seq_get(const SeqList *list, int index, int *out_value) {
  if (list == NULL || index < 0 || index >= list->length) {
    return 0;
  }
  *out_value = list->data[index];
  return 1;
}

int seq_set(SeqList *list, int index, int value) {
  if (list == NULL || index < 0 || index >= list->length) {
    return 0;
  }
  list->data[index] = value;
  return 1;
}

/* 按值查找，返回下标；找不到返回 -1 */
int seq_find(const SeqList *list, int value) {
  if (list == NULL) {
    return -1;
  }
  for (int i = 0; i < list->length; ++i) {
    if (list->data[i] == value) {
      return i;
    }
  }
  return -1;
}

void seq_print(const SeqList *list) {
  printf("length=%d capacity=%d: ", list->length, list->capacity);
  for (int i = 0; i < list->length; ++i) {
    printf("%d ", list->data[i]);
  }
  printf("\n");
}

void seq_destroy(SeqList *list) {
  if (list != NULL) {
    free(list->data);
    list->data = NULL;
    list->length = list->capacity = 0;
  }
}

int main(void) {
  SeqList list;
  if (!seq_init(&list, 4)) {
    printf("初始化失败\n");
    return 1;
  }

  for (int i = 1; i <= 6; ++i) {
    seq_insert(&list, list.length, i * 10);
  }
  printf("尾插 6 个元素：");
  seq_print(&list);

  seq_insert(&list, 0, 5);
  seq_insert(&list, 3, 35);
  printf("头插 5、下标 3 插入 35：");
  seq_print(&list);

  int removed;
  seq_delete(&list, 2, &removed);
  printf("删除下标 2（值 %d）：", removed);
  seq_print(&list);

  int value;
  seq_get(&list, 4, &value);
  printf("下标 4 的值：%d\n", value);
  printf("值 35 的下标：%d\n", seq_find(&list, 35));

  seq_set(&list, 4, 99);
  printf("把下标 4 改成 99：");
  seq_print(&list);

  seq_destroy(&list);
  return 0;
}
