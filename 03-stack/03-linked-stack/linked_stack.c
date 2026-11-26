/*
 * 链栈（用单链表实现栈）
 *
 * 栈顶放在链表头部：入栈 = 头插，出栈 = 删除头结点。
 * 时间复杂度均为 O(1)，不需要预先分配固定容量。
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct StackNode {
  int data;
  struct StackNode *next;
} StackNode;

typedef struct {
  StackNode *top;
  int size;
} LinkedStack;

void stack_init(LinkedStack *s) {
  s->top = NULL;
  s->size = 0;
}

int stack_empty(const LinkedStack *s) { return s->top == NULL; }

int stack_push(LinkedStack *s, int value) {
  StackNode *node = (StackNode *)malloc(sizeof(StackNode));
  if (node == NULL) {
    return 0;
  }
  node->data = value;
  node->next = s->top;
  s->top = node;
  s->size++;
  return 1;
}

int stack_pop(LinkedStack *s, int *out_value) {
  if (s->top == NULL) {
    return 0;
  }
  StackNode *node = s->top;
  s->top = node->next;
  if (out_value != NULL) {
    *out_value = node->data;
  }
  free(node);
  s->size--;
  return 1;
}

int stack_top(const LinkedStack *s, int *out_value) {
  if (s->top == NULL) {
    return 0;
  }
  *out_value = s->top->data;
  return 1;
}

void stack_print(const LinkedStack *s) {
  printf("size=%d, top -> ", s->size);
  for (const StackNode *p = s->top; p != NULL; p = p->next) {
    printf("%d", p->data);
    if (p->next != NULL) {
      printf(" -> ");
    }
  }
  printf("\n");
}

void stack_destroy(LinkedStack *s) {
  while (s->top != NULL) {
    StackNode *next = s->top->next;
    free(s->top);
    s->top = next;
  }
  s->size = 0;
}

int main(void) {
  LinkedStack s;
  stack_init(&s);

  for (int i = 1; i <= 5; ++i) {
    stack_push(&s, i * 10);
  }
  printf("入栈 10..50：");
  stack_print(&s);

  int value;
  stack_top(&s, &value);
  printf("栈顶：%d\n", value);

  stack_pop(&s, &value);
  stack_pop(&s, &value);
  printf("出栈两次（%d, %d）：", 50, 40);
  stack_print(&s);

  stack_push(&s, 60);
  printf("再入栈 60：");
  stack_print(&s);

  stack_destroy(&s);
  return 0;
}
