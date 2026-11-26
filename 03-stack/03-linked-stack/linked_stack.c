/*
 * 链栈 —— 用单链表实现栈
 * ------------------------------------------------------------
 * 约定：
 *   top 指向栈顶结点（链表头）
 *   入栈 = 头插，出栈 = 删除头结点
 *
 * 优点：
 *   - 不需要预估容量
 *   - 入栈/出栈严格 O(1)
 *   - 不会出现顺序栈的“扩容搬迁”
 *
 * 缺点：
 *   - 每个结点多一个指针，空间开销大
 *   - 结点分散，缓存局部性差
 *
 * 易错点：
 *   - 出栈要保存 next，再 free
 *   - 空栈时 top == NULL
 *   - clear 要逐个释放，不能只把 top 置空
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

/* ------------------------- 初始化与销毁 ------------------------- */

void lstack_init(LinkedStack *stack) {
  if (stack != NULL) {
    stack->top = NULL;
    stack->size = 0;
  }
}

void lstack_destroy(LinkedStack *stack) {
  if (stack == NULL) {
    return;
  }
  StackNode *cur = stack->top;
  while (cur != NULL) {
    StackNode *next = cur->next;
    free(cur);
    cur = next;
  }
  stack->top = NULL;
  stack->size = 0;
}

void lstack_clear(LinkedStack *stack) { lstack_destroy(stack); }

int lstack_empty(const LinkedStack *stack) {
  return stack == NULL || stack->top == NULL;
}

int lstack_size(const LinkedStack *stack) { return stack == NULL ? 0 : stack->size; }

/* ------------------------- 入栈 / 出栈 ------------------------- */

int lstack_push(LinkedStack *stack, int value) {
  if (stack == NULL) {
    return 0;
  }
  StackNode *node = (StackNode *)malloc(sizeof(StackNode));
  if (node == NULL) {
    return 0;
  }
  node->data = value;
  node->next = stack->top;
  stack->top = node;
  stack->size++;
  return 1;
}

int lstack_pop(LinkedStack *stack, int *out_value) {
  if (stack == NULL || stack->top == NULL) {
    return 0;
  }
  StackNode *target = stack->top;
  if (out_value != NULL) {
    *out_value = target->data;
  }
  stack->top = target->next;
  free(target);
  stack->size--;
  return 1;
}

int lstack_peek(const LinkedStack *stack, int *out_value) {
  if (stack == NULL || stack->top == NULL || out_value == NULL) {
    return 0;
  }
  *out_value = stack->top->data;
  return 1;
}

/* ------------------------- 打印 ------------------------- */

void lstack_print(const LinkedStack *stack, const char *name) {
  printf("%s：size=%d，top -> ", name, lstack_size(stack));
  if (stack != NULL) {
    for (StackNode *cur = stack->top; cur != NULL; cur = cur->next) {
      printf("%d -> ", cur->data);
    }
  }
  printf("NULL\n");
}

/* ------------------------- 测试 ------------------------- */

int main(void) {
  LinkedStack stack;
  lstack_init(&stack);

  printf("=== 1. 入栈 ===\n");
  for (int i = 1; i <= 5; ++i) {
    lstack_push(&stack, i * 10);
  }
  lstack_print(&stack, "入栈 10..50");

  printf("\n=== 2. 栈顶与出栈 ===\n");
  int value;
  if (lstack_peek(&stack, &value)) {
    printf("当前栈顶 = %d\n", value);
  }
  while (!lstack_empty(&stack)) {
    lstack_pop(&stack, &value);
    printf("出栈 = %d\n", value);
  }
  lstack_print(&stack, "全部出栈后");

  printf("\n=== 3. 空栈边界 ===\n");
  printf("空栈出栈：%s\n", lstack_pop(&stack, &value) ? "成功" : "失败");
  printf("空栈取栈顶：%s\n", lstack_peek(&stack, &value) ? "成功" : "失败");

  printf("\n=== 4. 链栈不受固定容量限制 ===\n");
  for (int i = 0; i < 1000; ++i) {
    lstack_push(&stack, i);
  }
  printf("连续入栈 1000 个后，size = %d，栈顶 = ", lstack_size(&stack));
  lstack_peek(&stack, &value);
  printf("%d\n", value);

  lstack_destroy(&stack);
  return 0;
}
