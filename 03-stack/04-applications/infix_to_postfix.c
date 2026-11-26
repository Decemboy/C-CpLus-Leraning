/*
 * 栈的应用：中缀表达式转后缀表达式，并计算后缀表达式
 *
 * 支持：
 *   非负整数、+ - * /、小括号
 *   中缀转后缀使用调度场算法（shunting-yard）
 *   后缀求值使用一个操作数栈
 *
 * 示例：3 + 4 * 2 - (1 + 1)  ->  3 4 2 * + 1 1 + -
 */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPR 200

typedef struct {
  char data[MAX_EXPR];
  int top;
} CharStack;

void cs_init(CharStack *s) { s->top = 0; }
int cs_empty(const CharStack *s) { return s->top == 0; }

int cs_push(CharStack *s, char ch) {
  if (s->top >= MAX_EXPR) {
    return 0;
  }
  s->data[s->top++] = ch;
  return 1;
}

int cs_pop(CharStack *s, char *out) {
  if (s->top == 0) {
    return 0;
  }
  *out = s->data[--s->top];
  return 1;
}

int cs_top(const CharStack *s, char *out) {
  if (s->top == 0) {
    return 0;
  }
  *out = s->data[s->top - 1];
  return 1;
}

int precedence(char op) {
  if (op == '+' || op == '-') {
    return 1;
  }
  if (op == '*' || op == '/') {
    return 2;
  }
  return 0;
}

int infix_to_postfix(const char *infix, char *postfix, int capacity) {
  CharStack ops;
  cs_init(&ops);
  int out = 0;

  for (int i = 0; infix[i] != '\0'; ++i) {
    char ch = infix[i];
    if (isspace((unsigned char)ch)) {
      continue;
    }

    if (isdigit((unsigned char)ch)) {
      while (isdigit((unsigned char)infix[i])) {
        if (out + 1 >= capacity) {
          return 0;
        }
        postfix[out++] = infix[i++];
      }
      postfix[out++] = ' ';
      i--;
    } else if (ch == '(') {
      cs_push(&ops, ch);
    } else if (ch == ')') {
      char op;
      while (cs_pop(&ops, &op) && op != '(') {
        if (out + 2 >= capacity) {
          return 0;
        }
        postfix[out++] = op;
        postfix[out++] = ' ';
      }
    } else if (ch == '+' || ch == '-' || ch == '*' || ch == '/') {
      char op;
      while (cs_top(&ops, &op) && op != '(' &&
             precedence(op) >= precedence(ch)) {
        cs_pop(&ops, &op);
        if (out + 2 >= capacity) {
          return 0;
        }
        postfix[out++] = op;
        postfix[out++] = ' ';
      }
      cs_push(&ops, ch);
    } else {
      printf("不支持的字符：%c\n", ch);
      return 0;
    }
  }

  char op;
  while (cs_pop(&ops, &op)) {
    if (op == '(') {
      return 0;
    }
    if (out + 2 >= capacity) {
      return 0;
    }
    postfix[out++] = op;
    postfix[out++] = ' ';
  }
  postfix[out] = '\0';
  return 1;
}

typedef struct {
  double data[MAX_EXPR];
  int top;
} NumStack;

void ns_init(NumStack *s) { s->top = 0; }

int ns_push(NumStack *s, double value) {
  if (s->top >= MAX_EXPR) {
    return 0;
  }
  s->data[s->top++] = value;
  return 1;
}

int ns_pop(NumStack *s, double *out) {
  if (s->top == 0) {
    return 0;
  }
  *out = s->data[--s->top];
  return 1;
}

double eval_postfix(const char *postfix, int *ok) {
  NumStack s;
  ns_init(&s);
  *ok = 1;

  for (int i = 0; postfix[i] != '\0'; ++i) {
    char ch = postfix[i];
    if (isspace((unsigned char)ch)) {
      continue;
    }
    if (isdigit((unsigned char)ch)) {
      int value = 0;
      while (isdigit((unsigned char)postfix[i])) {
        value = value * 10 + (postfix[i] - '0');
        i++;
      }
      i--;
      ns_push(&s, (double)value);
    } else {
      double right, left;
      if (!ns_pop(&s, &right) || !ns_pop(&s, &left)) {
        *ok = 0;
        return 0;
      }
      switch (ch) {
        case '+':
          ns_push(&s, left + right);
          break;
        case '-':
          ns_push(&s, left - right);
          break;
        case '*':
          ns_push(&s, left * right);
          break;
        case '/':
          if (right == 0) {
            *ok = 0;
            return 0;
          }
          ns_push(&s, left / right);
          break;
        default:
          *ok = 0;
          return 0;
      }
    }
  }

  double result;
  if (!ns_pop(&s, &result) || s.top != 0) {
    *ok = 0;
    return 0;
  }
  return result;
}

int main(void) {
  const char *infix = "3 + 4 * 2 - (1 + 1)";
  char postfix[MAX_EXPR];

  printf("中缀：%s\n", infix);
  if (!infix_to_postfix(infix, postfix, MAX_EXPR)) {
    printf("转换失败\n");
    return 1;
  }
  printf("后缀：%s\n", postfix);

  int ok;
  double result = eval_postfix(postfix, &ok);
  if (!ok) {
    printf("求值失败\n");
    return 1;
  }
  printf("结果：%.2f\n", result);

  return 0;
}
