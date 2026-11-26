/*
 * 串的存储结构：定长顺序串 + 堆分配串
 * ------------------------------------------------------------
 * 串（String）是由零个或多个字符组成的有限序列。
 *
 * 1. 定长顺序存储
 *    - 用固定大小数组保存
 *    - 超出容量只能截断，适合长度已知且不变的场景
 *    - 插入/拼接可能失败（空间不够）
 *
 * 2. 堆分配存储
 *    - 用 malloc 在堆上申请连续空间
 *    - 长度和容量运行时决定，可扩容
 *    - 插入/删除需要移动元素
 *
 * 注意：
 *   这里用“length + 字符数组”表示串，逻辑长度和容量分开，
 *   不把 '\0' 当作唯一长度依据，和教材中的串 ADT 更接近。
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ============================================================
 * 一、定长顺序串
 * ============================================================ */

#define FIXED_CAPACITY 32

typedef struct {
  char data[FIXED_CAPACITY];
  int length;
} FixedString;

void fixed_init(FixedString *s) {
  if (s != NULL) {
    s->length = 0;
  }
}

/* 赋值：超长截断，返回实际长度 */
int fixed_assign(FixedString *s, const char *text) {
  if (s == NULL || text == NULL) {
    return 0;
  }
  int len = (int)strlen(text);
  if (len > FIXED_CAPACITY) {
    len = FIXED_CAPACITY;
  }
  for (int i = 0; i < len; ++i) {
    s->data[i] = text[i];
  }
  s->length = len;
  return len;
}

void fixed_print(const FixedString *s, const char *name) {
  printf("%s（length=%d）：", name, s->length);
  for (int i = 0; i < s->length; ++i) {
    putchar(s->data[i]);
  }
  putchar('\n');
}

/* 拼接：把 t 接到 s 后面，空间不足时截断 */
int fixed_concat(FixedString *s, const FixedString *t) {
  if (s == NULL || t == NULL) {
    return 0;
  }
  int room = FIXED_CAPACITY - s->length;
  int copy = t->length < room ? t->length : room;
  for (int i = 0; i < copy; ++i) {
    s->data[s->length + i] = t->data[i];
  }
  s->length += copy;
  return copy;
}

/* 取子串 [start, start + len)，返回实际拷贝长度 */
int fixed_substring(FixedString *dst, const FixedString *src, int start,
                    int len) {
  if (dst == NULL || src == NULL || start < 0 || start > src->length ||
      len < 0) {
    return 0;
  }
  int available = src->length - start;
  if (len > available) {
    len = available;
  }
  for (int i = 0; i < len; ++i) {
    dst->data[i] = src->data[start + i];
  }
  dst->length = len;
  return len;
}

/* 比较：按字典序，返回 <0、0、>0 */
int fixed_compare(const FixedString *a, const FixedString *b) {
  int min_len = a->length < b->length ? a->length : b->length;
  for (int i = 0; i < min_len; ++i) {
    if (a->data[i] != b->data[i]) {
      return a->data[i] - b->data[i];
    }
  }
  return a->length - b->length;
}

/* ============================================================
 * 二、堆分配串
 * ============================================================ */

typedef struct {
  char *data;
  int length;
  int capacity; /* 可容纳的字符数（不含额外结束符） */
} HeapString;

void heap_init(HeapString *s) {
  if (s != NULL) {
    s->data = NULL;
    s->length = 0;
    s->capacity = 0;
  }
}

/* 确保容量至少 need，成功返回 1 */
static int heap_reserve(HeapString *s, int need) {
  if (s == NULL || need < 0) {
    return 0;
  }
  if (need <= s->capacity) {
    return 1;
  }
  int new_cap = s->capacity > 0 ? s->capacity : 4;
  while (new_cap < need) {
    new_cap *= 2;
  }
  char *new_data = (char *)realloc(s->data, (size_t)new_cap * sizeof(char));
  if (new_data == NULL) {
    return 0;
  }
  s->data = new_data;
  s->capacity = new_cap;
  return 1;
}

int heap_assign(HeapString *s, const char *text) {
  if (s == NULL || text == NULL) {
    return 0;
  }
  int len = (int)strlen(text);
  if (!heap_reserve(s, len)) {
    return 0;
  }
  for (int i = 0; i < len; ++i) {
    s->data[i] = text[i];
  }
  s->length = len;
  return 1;
}

void heap_print(const HeapString *s, const char *name) {
  printf("%s（length=%d, capacity=%d）：", name, s->length, s->capacity);
  for (int i = 0; i < s->length; ++i) {
    putchar(s->data[i]);
  }
  putchar('\n');
}

/* 拼接：s = s + t */
int heap_concat(HeapString *s, const HeapString *t) {
  if (s == NULL || t == NULL) {
    return 0;
  }
  int need = s->length + t->length;
  if (!heap_reserve(s, need)) {
    return 0;
  }
  for (int i = 0; i < t->length; ++i) {
    s->data[s->length + i] = t->data[i];
  }
  s->length = need;
  return 1;
}

/* 取子串：dst = src[start, start+len) */
int heap_substring(HeapString *dst, const HeapString *src, int start,
                   int len) {
  if (dst == NULL || src == NULL || start < 0 || start > src->length ||
      len < 0) {
    return 0;
  }
  int available = src->length - start;
  if (len > available) {
    len = available;
  }
  if (!heap_reserve(dst, len)) {
    return 0;
  }
  for (int i = 0; i < len; ++i) {
    dst->data[i] = src->data[start + i];
  }
  dst->length = len;
  return 1;
}

/* 插入：在 pos 前插入 t，pos 可为 length（尾部追加） */
int heap_insert(HeapString *s, int pos, const HeapString *t) {
  if (s == NULL || t == NULL || pos < 0 || pos > s->length) {
    return 0;
  }
  int need = s->length + t->length;
  if (!heap_reserve(s, need)) {
    return 0;
  }
  /* 从后往前腾位置，避免覆盖 */
  for (int i = s->length - 1; i >= pos; --i) {
    s->data[i + t->length] = s->data[i];
  }
  for (int i = 0; i < t->length; ++i) {
    s->data[pos + i] = t->data[i];
  }
  s->length = need;
  return 1;
}

/* 删除 [pos, pos+len) */
int heap_erase(HeapString *s, int pos, int len) {
  if (s == NULL || pos < 0 || pos >= s->length || len <= 0) {
    return 0;
  }
  if (pos + len > s->length) {
    len = s->length - pos;
  }
  for (int i = pos + len; i < s->length; ++i) {
    s->data[i - len] = s->data[i];
  }
  s->length -= len;
  return 1;
}

int heap_compare(const HeapString *a, const HeapString *b) {
  int min_len = a->length < b->length ? a->length : b->length;
  for (int i = 0; i < min_len; ++i) {
    if (a->data[i] != b->data[i]) {
      return a->data[i] - b->data[i];
    }
  }
  return a->length - b->length;
}

void heap_destroy(HeapString *s) {
  if (s != NULL) {
    free(s->data);
    s->data = NULL;
    s->length = s->capacity = 0;
  }
}

/* ============================================================
 * 三、测试
 * ============================================================ */

int main(void) {
  printf("=== 1. 定长顺序串 ===\n");
  FixedString a, b, sub;
  fixed_init(&a);
  fixed_init(&b);
  fixed_assign(&a, "Hello");
  fixed_assign(&b, ", Data Structure!");
  fixed_print(&a, "a");
  fixed_print(&b, "b");
  printf("拼接返回实际拷贝字符数：%d\n", fixed_concat(&a, &b));
  fixed_print(&a, "a+b");
  fixed_substring(&sub, &a, 7, 4);
  fixed_print(&sub, "a[7..10]");
  printf("比较 a 与 b：%d\n", fixed_compare(&a, &b));

  printf("\n=== 2. 堆分配串 ===\n");
  HeapString h, t, dst;
  heap_init(&h);
  heap_init(&t);
  heap_init(&dst);
  heap_assign(&h, "Data");
  heap_assign(&t, " Structure");
  heap_print(&h, "h");
  heap_concat(&h, &t);
  heap_print(&h, "h+t");
  heap_insert(&h, 4, &t);
  heap_print(&h, "在 h 的第 4 个字符前插入 t");
  heap_erase(&h, 0, 4);
  heap_print(&h, "删除前 4 个字符");
  heap_substring(&dst, &h, 1, 5);
  heap_print(&dst, "h[1..5]");

  printf("\n=== 3. 长度与容量 ===\n");
  printf("h：length=%d，capacity=%d\n", h.length, h.capacity);
  printf("字符串内容：");
  for (int i = 0; i < h.length; ++i) putchar(h.data[i]);
  printf("\n");

  heap_destroy(&h);
  heap_destroy(&t);
  heap_destroy(&dst);
  return 0;
}
