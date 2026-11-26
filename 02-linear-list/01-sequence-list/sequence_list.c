/*
 * 顺序表（动态数组）—— 完整操作版
 * ------------------------------------------------------------
 * 知识点：
 *   1. 逻辑相邻 = 物理相邻，支持 O(1) 随机访问
 *   2. 插入/删除要搬移元素，平均 O(n)
 *   3. 动态扩容：容量不足时申请更大的连续空间
 *   4. 边界：index 可取 0..length（插入）或 0..length-1（删除/访问）
 *
 * 易错点：
 *   - 插入时从后往前搬，删除时从前往后搬
 *   - 扩容失败不能破坏原表
 *   - 删除后 length 减一，capacity 不变
 *   - 销毁后指针置空，避免野指针
 *
 * 复杂度：
 *   随机访问 O(1)，按值查找 O(n)，插入/删除 O(n)，扩容均摊 O(1)
 */

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define SEQ_INIT_CAPACITY 4

typedef struct {
  int *data;
  int length;
  int capacity;
} SeqList;

/* ------------------------- 初始化与销毁 ------------------------- */

int seq_init(SeqList *list, int capacity) {
  if (list == NULL) {
    return 0;
  }
  if (capacity <= 0) {
    capacity = SEQ_INIT_CAPACITY;
  }
  list->data = (int *)malloc((size_t)capacity * sizeof(int));
  if (list->data == NULL) {
    list->length = 0;
    list->capacity = 0;
    return 0;
  }
  list->length = 0;
  list->capacity = capacity;
  return 1;
}

void seq_destroy(SeqList *list) {
  if (list == NULL) {
    return;
  }
  free(list->data);
  list->data = NULL;
  list->length = 0;
  list->capacity = 0;
}

void seq_clear(SeqList *list) {
  if (list != NULL) {
    list->length = 0;
  }
}

int seq_empty(const SeqList *list) {
  return list == NULL || list->length == 0;
}

int seq_size(const SeqList *list) {
  return list == NULL ? 0 : list->length;
}

/* ------------------------- 扩容 ------------------------- */

int seq_reserve(SeqList *list, int new_capacity) {
  if (list == NULL || new_capacity <= list->capacity) {
    return 1;
  }
  if ((size_t)new_capacity > SIZE_MAX / sizeof(int)) {
    return 0; /* 防止乘法溢出 */
  }
  int *new_data =
      (int *)realloc(list->data, (size_t)new_capacity * sizeof(int));
  if (new_data == NULL) {
    return 0; /* 扩容失败，原数据仍然有效 */
  }
  list->data = new_data;
  list->capacity = new_capacity;
  return 1;
}

/* ------------------------- 插入 ------------------------- */

/*
 * 在下标 index 处插入 value。
 * index == 0        头插
 * index == length   尾插
 * 返回 1 成功，0 失败。
 */
int seq_insert(SeqList *list, int index, int value) {
  if (list == NULL || index < 0 || index > list->length) {
    return 0;
  }
  if (list->length == list->capacity) {
    int new_capacity = list->capacity > 0 ? list->capacity * 2 : SEQ_INIT_CAPACITY;
    if (!seq_reserve(list, new_capacity)) {
      return 0;
    }
  }
  /* 从后往前搬，给 index 腾位置 */
  for (int i = list->length; i > index; --i) {
    list->data[i] = list->data[i - 1];
  }
  list->data[index] = value;
  list->length++;
  return 1;
}

int seq_push_back(SeqList *list, int value) {
  return list == NULL ? 0 : seq_insert(list, list->length, value);
}

int seq_push_front(SeqList *list, int value) { return seq_insert(list, 0, value); }

/* ------------------------- 删除 ------------------------- */

/*
 * 删除下标 index 处的元素，被删除的值写入 out_value（可为 NULL）。
 * 删除后后面的元素整体前移。
 */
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

/* 删除第一个值为 value 的元素；返回被删除元素的原下标，找不到返回 -1 */
int seq_remove_value(SeqList *list, int value) {
  int index = -1;
  if (list == NULL) {
    return -1;
  }
  for (int i = 0; i < list->length; ++i) {
    if (list->data[i] == value) {
      index = i;
      break;
    }
  }
  if (index < 0) {
    return -1;
  }
  seq_delete(list, index, NULL);
  return index;
}

/* ------------------------- 访问与修改 ------------------------- */

int seq_get(const SeqList *list, int index, int *out_value) {
  if (list == NULL || out_value == NULL || index < 0 || index >= list->length) {
    return 0;
  }
  *out_value = list->data[index];
  return 1; /* O(1) 随机访问 */
}

int seq_set(SeqList *list, int index, int value) {
  if (list == NULL || index < 0 || index >= list->length) {
    return 0;
  }
  list->data[index] = value;
  return 1;
}

/* 按值查找第一个匹配元素，返回下标；找不到返回 -1 */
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

/* ------------------------- 进阶操作 ------------------------- */

/* 原地反转：首尾交换，O(n) 时间、O(1) 额外空间 */
void seq_reverse(SeqList *list) {
  if (list == NULL) {
    return;
  }
  for (int left = 0, right = list->length - 1; left < right;
       ++left, --right) {
    int temp = list->data[left];
    list->data[left] = list->data[right];
    list->data[right] = temp;
  }
}

/*
 * 合并两个递增有序顺序表，结果仍然递增。
 * 要求 out 已经初始化；函数会清空 out 再写入。
 */
int seq_merge_sorted(const SeqList *a, const SeqList *b, SeqList *out) {
  if (a == NULL || b == NULL || out == NULL) {
    return 0;
  }
  int total = a->length + b->length;
  if (!seq_reserve(out, total > 0 ? total : 1)) {
    return 0;
  }
  out->length = 0;
  int i = 0;
  int j = 0;
  while (i < a->length && j < b->length) {
    if (a->data[i] <= b->data[j]) {
      out->data[out->length++] = a->data[i++];
    } else {
      out->data[out->length++] = b->data[j++];
    }
  }
  while (i < a->length) {
    out->data[out->length++] = a->data[i++];
  }
  while (j < b->length) {
    out->data[out->length++] = b->data[j++];
  }
  return 1;
}

void seq_print(const SeqList *list, const char *name) {
  printf("%s：length=%d，capacity=%d，[", name,
         list == NULL ? 0 : list->length, list == NULL ? 0 : list->capacity);
  if (list != NULL) {
    for (int i = 0; i < list->length; ++i) {
      printf("%d%s", list->data[i], i + 1 == list->length ? "" : ", ");
    }
  }
  printf("]\n");
}

/* ------------------------- 测试 ------------------------- */

int main(void) {
  SeqList list;
  if (!seq_init(&list, 2)) {
    printf("顺序表初始化失败\n");
    return 1;
  }

  printf("=== 1. 尾插与扩容 ===\n");
  for (int i = 1; i <= 6; ++i) {
    if (!seq_push_back(&list, i * 10)) {
      printf("尾插 %d 失败\n", i * 10);
    }
  }
  seq_print(&list, "尾插 10..60");

  printf("\n=== 2. 头插与中间插入 ===\n");
  seq_push_front(&list, 5);
  seq_insert(&list, 3, 35);
  seq_insert(&list, list.length, 70);
  seq_print(&list, "头插 5、下标 3 插入 35、尾插 70");

  printf("\n=== 3. 边界检查 ===\n");
  printf("在下标 %d 插入（越界）：%s\n", list.length + 1,
         seq_insert(&list, list.length + 1, 999) ? "成功" : "失败");
  printf("删除下标 %d（越界）：%s\n", list.length,
         seq_delete(&list, list.length, NULL) ? "成功" : "失败");

  printf("\n=== 4. 删除与按值删除 ===\n");
  int removed;
  seq_delete(&list, 2, &removed);
  printf("删除下标 2，值 = %d\n", removed);
  int removed_index = seq_remove_value(&list, 35);
  printf("删除值 35，原下标 = %d\n", removed_index);
  seq_print(&list, "删除后");

  printf("\n=== 5. 随机访问与修改 ===\n");
  int value;
  if (seq_get(&list, 4, &value)) {
    printf("下标 4 的值 = %d\n", value);
  }
  seq_set(&list, 4, 99);
  printf("把下标 4 改成 99，查找 99 的下标 = %d\n", seq_find(&list, 99));

  printf("\n=== 6. 原地反转 ===\n");
  seq_reverse(&list);
  seq_print(&list, "反转后");

  printf("\n=== 7. 合并两个有序表 ===\n");
  SeqList a, b, merged;
  seq_init(&a, 4);
  seq_init(&b, 4);
  seq_init(&merged, 1);
  int av[] = {1, 4, 7, 10};
  int bv[] = {2, 3, 8, 11, 12};
  for (int i = 0; i < 4; ++i) seq_push_back(&a, av[i]);
  for (int i = 0; i < 5; ++i) seq_push_back(&b, bv[i]);
  if (seq_merge_sorted(&a, &b, &merged)) {
    seq_print(&a, "有序表 A");
    seq_print(&b, "有序表 B");
    seq_print(&merged, "合并结果");
  }

  seq_destroy(&a);
  seq_destroy(&b);
  seq_destroy(&merged);
  seq_destroy(&list);
  return 0;
}
