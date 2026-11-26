/*
 * 静态链表 —— 用数组模拟链表
 * ------------------------------------------------------------
 * 每个结点：
 *   data：数据
 *   next：下一个结点在数组中的下标，-1 表示链尾
 *
 * 两条链：
 *   1. 数据链：head 指向第一个有效结点
 *   2. 空闲链：free_head 指向第一个可分配结点
 *
 * 适用场景：
 *   - 不支持指针的语言/环境
 *   - 需要“结点下标”而不是地址的题目
 *   - 固定容量、不想频繁 malloc/free
 *
 * 易错点：
 *   - 申请结点要先从空闲链摘下
 *   - 释放结点要挂回空闲链
 *   - 删除后前驱的 next 要跨过被删结点
 *   - 初始化时所有结点要串成空闲链
 */

#include <stdio.h>

#define MAX_NODES 20
#define NIL (-1)

typedef struct {
  int data;
  int next;
} SNode;

typedef struct {
  SNode nodes[MAX_NODES];
  int head;      /* 数据链头结点下标 */
  int free_head; /* 空闲链头结点下标 */
  int length;
} StaticList;

/* ------------------------- 初始化与空闲链 ------------------------- */

void slist_init(StaticList *list) {
  if (list == NULL) {
    return;
  }
  list->head = NIL;
  list->free_head = 0;
  list->length = 0;
  for (int i = 0; i < MAX_NODES; ++i) {
    list->nodes[i].data = 0;
    list->nodes[i].next = (i + 1 < MAX_NODES) ? i + 1 : NIL;
  }
}

/* 从空闲链申请一个结点，返回下标；没有空闲返回 -1 */
int slist_alloc(StaticList *list) {
  if (list == NULL || list->free_head == NIL) {
    return NIL;
  }
  int index = list->free_head;
  list->free_head = list->nodes[index].next;
  list->nodes[index].next = NIL;
  return index;
}

/* 把下标 index 的结点挂回空闲链 */
void slist_free(StaticList *list, int index) {
  if (list == NULL || index < 0 || index >= MAX_NODES) {
    return;
  }
  list->nodes[index].next = list->free_head;
  list->free_head = index;
}

int slist_empty(const StaticList *list) {
  return list == NULL || list->length == 0;
}

int slist_size(const StaticList *list) { return list == NULL ? 0 : list->length; }

/* 返回数据链中第 index 个结点的下标；找不到返回 -1 */
static int slist_node_at(const StaticList *list, int index) {
  if (list == NULL || index < 0 || index >= list->length) {
    return NIL;
  }
  int cur = list->head;
  for (int i = 0; i < index; ++i) {
    cur = list->nodes[cur].next;
  }
  return cur;
}

/* ------------------------- 插入 ------------------------- */

/*
 * 在下标 index 插入 value。
 * index == 0 头插；index == length 尾插。
 */
int slist_insert(StaticList *list, int index, int value) {
  if (list == NULL || index < 0 || index > list->length) {
    return 0;
  }
  int node = slist_alloc(list);
  if (node == NIL) {
    return 0; /* 数组已满 */
  }
  list->nodes[node].data = value;

  if (index == 0) {
    list->nodes[node].next = list->head;
    list->head = node;
  } else {
    int prev = slist_node_at(list, index - 1);
    if (prev == NIL) {
      slist_free(list, node);
      return 0;
    }
    list->nodes[node].next = list->nodes[prev].next;
    list->nodes[prev].next = node;
  }
  list->length++;
  return 1;
}

int slist_push_front(StaticList *list, int value) {
  return slist_insert(list, 0, value);
}

int slist_push_back(StaticList *list, int value) {
  return list == NULL ? 0 : slist_insert(list, list->length, value);
}

/* ------------------------- 删除 ------------------------- */

/* 删除下标 index 的结点，值写入 out_value */
int slist_delete(StaticList *list, int index, int *out_value) {
  if (list == NULL || index < 0 || index >= list->length) {
    return 0;
  }
  int target;
  if (index == 0) {
    target = list->head;
    list->head = list->nodes[target].next;
  } else {
    int prev = slist_node_at(list, index - 1);
    target = list->nodes[prev].next;
    list->nodes[prev].next = list->nodes[target].next;
  }

  if (out_value != NULL) {
    *out_value = list->nodes[target].data;
  }
  slist_free(list, target);
  list->length--;
  return 1;
}

/* 删除第一个值为 value 的结点；返回原下标，找不到返回 -1 */
int slist_remove_value(StaticList *list, int value) {
  if (list == NULL || list->head == NIL) {
    return -1;
  }
  int prev = NIL;
  int cur = list->head;
  int index = 0;
  while (cur != NIL) {
    if (list->nodes[cur].data == value) {
      if (prev == NIL) {
        list->head = list->nodes[cur].next;
      } else {
        list->nodes[prev].next = list->nodes[cur].next;
      }
      slist_free(list, cur);
      list->length--;
      return index;
    }
    prev = cur;
    cur = list->nodes[cur].next;
    index++;
  }
  return -1;
}

/* ------------------------- 访问与查找 ------------------------- */

int slist_get(const StaticList *list, int index, int *out_value) {
  int node = slist_node_at(list, index);
  if (node == NIL || out_value == NULL) {
    return 0;
  }
  *out_value = list->nodes[node].data;
  return 1;
}

int slist_set(StaticList *list, int index, int value) {
  int node = slist_node_at(list, index);
  if (node == NIL) {
    return 0;
  }
  list->nodes[node].data = value;
  return 1;
}

int slist_find(const StaticList *list, int value) {
  if (list == NULL) {
    return -1;
  }
  int cur = list->head;
  int index = 0;
  while (cur != NIL) {
    if (list->nodes[cur].data == value) {
      return index;
    }
    cur = list->nodes[cur].next;
    index++;
  }
  return -1;
}

/* ------------------------- 清空与打印 ------------------------- */

void slist_clear(StaticList *list) {
  if (list == NULL) {
    return;
  }
  slist_init(list);
}

void slist_print(const StaticList *list, const char *name) {
  printf("%s：length=%d，head=", name, slist_size(list));
  if (list == NULL || list->head == NIL) {
    printf("NIL\n");
    return;
  }
  printf("%d\n", list->head);

  printf("  逻辑顺序：");
  int cur = list->head;
  while (cur != NIL) {
    printf("[%d]=%d -> ", cur, list->nodes[cur].data);
    cur = list->nodes[cur].next;
  }
  printf("NIL\n");

  printf("  物理数组：");
  for (int i = 0; i < MAX_NODES; ++i) {
    printf("(%d: data=%d, next=%d) ", i, list->nodes[i].data,
           list->nodes[i].next);
  }
  printf("\n");
}

/* ------------------------- 测试 ------------------------- */

int main(void) {
  StaticList list;
  slist_init(&list);

  printf("=== 1. 尾插 ===\n");
  for (int i = 1; i <= 4; ++i) {
    slist_push_back(&list, i * 10);
  }
  slist_print(&list, "尾插 10..40");

  printf("\n=== 2. 头插与中间插入 ===\n");
  slist_push_front(&list, 5);
  slist_insert(&list, 3, 35);
  slist_print(&list, "头插 5、下标 3 插入 35");

  printf("\n=== 3. 删除与按值删除 ===\n");
  int removed;
  slist_delete(&list, 2, &removed);
  printf("删除下标 2，值 = %d\n", removed);
  printf("删除值 35，原下标 = %d\n", slist_remove_value(&list, 35));
  slist_print(&list, "删除后");

  printf("\n=== 4. 访问、修改、查找 ===\n");
  int value;
  if (slist_get(&list, 2, &value)) {
    printf("下标 2 的值 = %d\n", value);
  }
  slist_set(&list, 2, 99);
  printf("把下标 2 改成 99，查找 99 的下标 = %d\n", slist_find(&list, 99));

  printf("\n=== 5. 固定容量边界 ===\n");
  int added = 0;
  while (slist_push_back(&list, 100 + added)) {
    added++;
  }
  printf("继续尾插，成功 %d 个后数组已满（length=%d）\n", added, list.length);

  printf("\n=== 6. 清空 ===\n");
  slist_clear(&list);
  slist_print(&list, "清空后");

  return 0;
}
