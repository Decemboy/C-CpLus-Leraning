/*
 * 顺序栈（固定容量）—— 完整操作版
 * ------------------------------------------------------------
 * 约定：
 *   top 表示“栈中元素个数”，也正好是下一个入栈位置的下标。
 *   空栈：top == 0
 *   栈满：top == capacity
 *   栈顶元素：data[top - 1]
 *
 * 为什么这样设计：
 *   - 入栈：data[top++] = x
 *   - 出栈：x = data[--top]
 *   - 空栈和满栈判断都直接和 0/capacity 比较
 *
 * 易错点：
 *   - 出栈前必须判空
 *   - 入栈前必须判满
 *   - 出栈只是逻辑删除，不清理数组内容也可以
 *   - 固定容量栈不适合动态规模，扩容版见 stack_plus.c
 */

#include <stdio.h>

#define STACK_CAPACITY 8

typedef struct {
  int data[STACK_CAPACITY];
  int top;
} SeqStack;

/* ------------------------- 初始化与状态 ------------------------- */

void stack_init(SeqStack *stack) {
  if (stack != NULL) {
    stack->top = 0;
  }
}

int stack_empty(const SeqStack *stack) {
  return stack == NULL || stack->top == 0;
}

int stack_full(const SeqStack *stack) {
  return stack != NULL && stack->top == STACK_CAPACITY;
}

int stack_size(const SeqStack *stack) { return stack == NULL ? 0 : stack->top; }

void stack_clear(SeqStack *stack) {
  if (stack != NULL) {
    stack->top = 0;
  }
}

/* ------------------------- 入栈 / 出栈 ------------------------- */

int stack_push(SeqStack *stack, int value) {
  if (stack == NULL || stack_full(stack)) {
    return 0;
  }
  stack->data[stack->top++] = value;
  return 1;
}

int stack_pop(SeqStack *stack, int *out_value) {
  if (stack == NULL || stack_empty(stack)) {
    return 0;
  }
  stack->top--;
  if (out_value != NULL) {
    *out_value = stack->data[stack->top];
  }
  return 1;
}

/* 只读栈顶，不出栈 */
int stack_peek(const SeqStack *stack, int *out_value) {
  if (stack == NULL || stack_empty(stack) || out_value == NULL) {
    return 0;
  }
  *out_value = stack->data[stack->top - 1];
  return 1;
}

/* ------------------------- 打印 ------------------------- */

void stack_print(const SeqStack *stack, const char *name) {
  printf("%s：size=%d，bottom [", name, stack_size(stack));
  if (stack != NULL) {
    for (int i = 0; i < stack->top; ++i) {
      printf("%d%s", stack->data[i], i + 1 == stack->top ? "" : ", ");
    }
  }
  printf("] top\n");
}

/* ------------------------- 测试 ------------------------- */

int main(void) {
  SeqStack stack;
  stack_init(&stack);

  printf("=== 1. 入栈 ===\n");
  for (int i = 1; i <= 5; ++i) {
    if (!stack_push(&stack, i * 10)) {
      printf("入栈 %d 失败\n", i * 10);
    }
  }
  stack_print(&stack, "入栈 10..50");

  printf("\n=== 2. 栈顶与出栈 ===\n");
  int top;
  if (stack_peek(&stack, &top)) {
    printf("当前栈顶 = %d\n", top);
  }
  int value;
  if (stack_pop(&stack, &value)) {
    printf("出栈 = %d\n", value);
  }
  if (stack_pop(&stack, &value)) {
    printf("再出栈 = %d\n", value);
  }
  stack_print(&stack, "两次出栈后");

  printf("\n=== 3. 空栈边界 ===\n");
  stack_clear(&stack);
  printf("清空后为空：%s\n", stack_empty(&stack) ? "是" : "否");
  printf("空栈出栈：%s\n", stack_pop(&stack, &value) ? "成功" : "失败");
  printf("空栈取栈顶：%s\n", stack_peek(&stack, &value) ? "成功" : "失败");

  printf("\n=== 4. 满栈边界 ===\n");
  for (int i = 0; i < STACK_CAPACITY; ++i) {
    stack_push(&stack, i + 1);
  }
  stack_print(&stack, "压满");
  printf("再入栈 99：%s\n", stack_push(&stack, 99) ? "成功" : "失败（栈满）");

  printf("\n=== 5. 逆序输出应用 ===\n");
  printf("从栈顶到栈底：");
  while (!stack_empty(&stack)) {
    stack_pop(&stack, &value);
    printf("%d ", value);
  }
  printf("\n");

  return 0;
}
