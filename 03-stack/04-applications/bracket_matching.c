/*
 * 栈的应用：括号匹配
 *
 * 遇到左括号入栈；遇到右括号时，栈顶必须是同类型的左括号。
 * 扫描结束后栈必须为空，否则说明有未闭合的左括号。
 */
#include <stdio.h>
#include <string.h>

#define MAX_LEN 100

typedef struct {
  char data[MAX_LEN];
  int top;
} CharStack;

void stack_init(CharStack *s) { s->top = 0; }
int stack_empty(const CharStack *s) { return s->top == 0; }

int stack_push(CharStack *s, char ch) {
  if (s->top >= MAX_LEN) {
    return 0;
  }
  s->data[s->top++] = ch;
  return 1;
}

int stack_pop(CharStack *s, char *out_ch) {
  if (s->top == 0) {
    return 0;
  }
  *out_ch = s->data[--s->top];
  return 1;
}

int bracket_match(const char *text) {
  CharStack s;
  stack_init(&s);

  for (int i = 0; text[i] != '\0'; ++i) {
    char ch = text[i];
    if (ch == '(' || ch == '[' || ch == '{') {
      if (!stack_push(&s, ch)) {
        return 0;
      }
    } else if (ch == ')' || ch == ']' || ch == '}') {
      char left;
      if (!stack_pop(&s, &left)) {
        printf("位置 %d 的 '%c' 没有匹配的左括号\n", i, ch);
        return 0;
      }
      if ((ch == ')' && left != '(') || (ch == ']' && left != '[') ||
          (ch == '}' && left != '{')) {
        printf("位置 %d 的 '%c' 与 '%c' 不匹配\n", i, ch, left);
        return 0;
      }
    }
  }

  if (!stack_empty(&s)) {
    printf("还有 %d 个左括号没有闭合\n", s.top);
    return 0;
  }
  return 1;
}

int main(void) {
  const char *tests[] = {
      "{[()]}",
      "int main() { return (1 + 2); }",
      "([)]",
      "((())",
      "())",
  };

  for (int i = 0; i < (int)(sizeof(tests) / sizeof(tests[0])); ++i) {
    printf("检查：%s\n", tests[i]);
    printf("结果：%s\n\n", bracket_match(tests[i]) ? "匹配" : "不匹配");
  }
  return 0;
}
