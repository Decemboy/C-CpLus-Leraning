/*
 * 动态顺序栈 —— 完整操作版
 * ------------------------------------------------------------
 * 与固定容量栈的区别：
 *   - 容量不够时自动扩容（通常翻倍）
 *   - 元素很少时自动缩容，避免长期占用大数组
 *
 * 关键指标：
 *   top       = 元素个数，也是下一个入栈位置
 *   capacity  = 当前数组容量
 *   扩容均摊 O(1)：每次翻倍，n 次入栈总搬迁量是 O(n)
 *
 * 易错点：
 *   - realloc 失败不能丢掉原指针
 *   - 缩容后容量不能小于初始容量
 *   - 出栈前判空，入栈前确保容量
 */

#include <stdio.h>
#include <stdlib.h>

#define INIT_CAPACITY 4
#define MIN_CAPACITY 4

typedef struct {
  int *data;
  int top;
  int capacity;
} DynamicStack;

/* ------------------------- 初始化与销毁 ------------------------- */

int dstack_init(DynamicStack *stack, int capacity) {
  if (stack == NULL) {
    return 0;
  }
  if (capacity < MIN_CAPACITY) {
    capacity = INIT_CAPACITY;
  }
  stack->data = (int *)malloc((size_t)capacity * sizeof(int));
  if (stack->data == NULL) {
    stack->top = 0;
    stack->capacity = 0;
    return 0;
  }
  stack->top = 0;
  stack->capacity = capacity;
  return 1;
}

void dstack_destroy(DynamicStack *stack) {
  if (stack == NULL) {
    return;
  }
  free(stack->data);
  stack->data = NULL;
  stack->top = 0;
  stack->capacity = 0;
}

void dstack_clear(DynamicStack *stack) {
  if (stack != NULL) {
    stack->top = 0;
  }
}

int dstack_empty(const DynamicStack *stack) {
  return stack == NULL || stack->top == 0;
}

int dstack_size(const DynamicStack *stack) { return stack == NULL ? 0 : stack->top; }

/* ------------------------- 扩容 / 缩容 ------------------------- */

static int dstack_resize(DynamicStack *stack, int new_capacity) {
  if (stack == NULL || new_capacity < MIN_CAPACITY) {
    return 0;
  }
  int *new_data =
      (int *)realloc(stack->data, (size_t)new_capacity * sizeof(int));
  if (new_data == NULL) {
    return 0; /* 原数组仍有效 */
  }
  stack->data = new_data;
  stack->capacity = new_capacity;
  return 1;
}

/* ------------------------- 入栈 / 出栈 ------------------------- */

int dstack_push(DynamicStack *stack, int value) {
  if (stack == NULL) {
    return 0;
  }
  if (stack->top == stack->capacity) {
    if (!dstack_resize(stack, stack->capacity * 2)) {
      return 0;
    }
  }
  stack->data[stack->top++] = value;
  return 1;
}

int dstack_pop(DynamicStack *stack, int *out_value) {
  if (stack == NULL || stack->top == 0) {
    return 0;
  }
  stack->top--;
  if (out_value != NULL) {
    *out_value = stack->data[stack->top];
  }
  /* 元素少于容量的 1/4 时缩容，避免空间浪费 */
  if (stack->capacity > MIN_CAPACITY && stack->top < stack->capacity / 4) {
    int new_capacity = stack->capacity / 2;
    if (new_capacity < MIN_CAPACITY) {
      new_capacity = MIN_CAPACITY;
    }
    dstack_resize(stack, new_capacity);
  }
  return 1;
}

int dstack_peek(const DynamicStack *stack, int *out_value) {
  if (stack == NULL || stack->top == 0 || out_value == NULL) {
    return 0;
  }
  *out_value = stack->data[stack->top - 1];
  return 1;
}

/* ------------------------- 打印 ------------------------- */

void dstack_print(const DynamicStack *stack, const char *name) {
  printf("%s：size=%d，capacity=%d，top -> [", name, dstack_size(stack),
         stack == NULL ? 0 : stack->capacity);
  if (stack != NULL) {
    for (int i = stack->top - 1; i >= 0; --i) {
      printf("%d%s", stack->data[i], i == 0 ? "" : ", ");
    }
  }
  printf("]\n");
}

/* ------------------------- 测试 ------------------------- */

int main(void) {
  DynamicStack stack;
  if (!dstack_init(&stack, 2)) {
    printf("动态栈初始化失败\n");
    return 1;
  }

  printf("=== 1. 连续入栈（观察扩容） ===\n");
  for (int i = 1; i <= 10; ++i) {
    dstack_push(&stack, i * 10);
    printf("push %3d 后：size=%2d，capacity=%2d\n", i * 10, stack.top,
           stack.capacity);
  }
  dstack_print(&stack, "入栈 10..100");

  printf("\n=== 2. 连续出栈（观察缩容） ===\n");
  for (int i = 0; i < 8; ++i) {
    int value;
    dstack_pop(&stack, &value);
    printf("pop  %3d 后：size=%2d，capacity=%2d\n", value, stack.top,
           stack.capacity);
  }
  dstack_print(&stack, "出栈 8 次后");

  printf("\n=== 3. 栈顶与边界 ===\n");
  int value;
  if (dstack_peek(&stack, &value)) {
    printf("栈顶 = %d\n", value);
  }
  dstack_clear(&stack);
  printf("清空后空栈：%s\n", dstack_empty(&stack) ? "是" : "否");
  printf("空栈出栈：%s\n", dstack_pop(&stack, &value) ? "成功" : "失败");

  printf("\n=== 4. 大量入栈的均摊复杂度 ===\n");
  for (int i = 0; i < 1000; ++i) {
    dstack_push(&stack, i);
  }
  printf("1000 次入栈后：size=%d，capacity=%d\n", stack.top, stack.capacity);

  dstack_destroy(&stack);
  return 0;
}
