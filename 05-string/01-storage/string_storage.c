/*
 * 串的存储结构
 *
 * 1. 定长顺序存储：用一个固定大小的字符数组保存，空间在编译期确定。
 * 2. 堆分配存储：用 malloc 申请连续空间，长度和容量运行时决定。
 *
 * 这里用“长度 + 字符数组”的方式表示串，不依赖 '\0' 结束符。
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FIXED_CAPACITY 20

typedef struct {
  char data[FIXED_CAPACITY];
  int length;
} FixedString;

void fixed_assign(FixedString *s, const char *text) {
  int len = (int)strlen(text);
  if (len > FIXED_CAPACITY) {
    len = FIXED_CAPACITY;
  }
  for (int i = 0; i < len; ++i) {
    s->data[i] = text[i];
  }
  s->length = len;
}

void fixed_print(const FixedString *s) {
  printf("定长串(length=%d): ", s->length);
  for (int i = 0; i < s->length; ++i) {
    printf("%c", s->data[i]);
  }
  printf("\n");
}

typedef struct {
  char *data;
  int length;
  int capacity;
} HeapString;

int heap_assign(HeapString *s, const char *text) {
  int len = (int)strlen(text);
  s->data = (char *)malloc((size_t)(len + 1) * sizeof(char));
  if (s->data == NULL) {
    return 0;
  }
  for (int i = 0; i < len; ++i) {
    s->data[i] = text[i];
  }
  s->data[len] = '\0';
  s->length = len;
  s->capacity = len + 1;
  return 1;
}

void heap_print(const HeapString *s) {
  printf("堆串(length=%d, capacity=%d): ", s->length, s->capacity);
  for (int i = 0; i < s->length; ++i) {
    printf("%c", s->data[i]);
  }
  printf("\n");
}

void heap_destroy(HeapString *s) {
  free(s->data);
  s->data = NULL;
  s->length = s->capacity = 0;
}

int main(void) {
  FixedString fs;
  fixed_assign(&fs, "Hello, C string!");
  fixed_print(&fs);

  HeapString hs;
  if (!heap_assign(&hs, "Hello, heap string!")) {
    printf("堆串分配失败\n");
    return 1;
  }
  heap_print(&hs);

  printf("堆串第 7 个字符：%c\n", hs.data[7]);
  heap_destroy(&hs);
  return 0;
}
