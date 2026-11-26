/*
 * 广义表的基本概念与存储
 *
 * 采用“孩子兄弟”式表示：
 *   tag == ATOM：value.atom 保存原子
 *   tag == LIST：value.child 指向子表的第一个元素
 *   next：指向同一个列表中的下一个元素
 *
 * 例如 (a,(b,(c,d)),e)：
 *   顶层表的孩子依次是 a、子表 (b,(c,d))、e。
 *
 * 本文件包含：递归解析、打印、求深度、统计原子个数、销毁。
 */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

typedef enum { ATOM, LIST } ElemTag;

typedef struct GLNode {
  ElemTag tag;
  union {
    char atom;
    struct GLNode *child;
  } value;
  struct GLNode *next;
} GLNode;

static GLNode *new_atom(char ch) {
  GLNode *node = (GLNode *)malloc(sizeof(GLNode));
  if (node != NULL) {
    node->tag = ATOM;
    node->value.atom = ch;
    node->next = NULL;
  }
  return node;
}

static GLNode *new_list(void) {
  GLNode *node = (GLNode *)malloc(sizeof(GLNode));
  if (node != NULL) {
    node->tag = LIST;
    node->value.child = NULL;
    node->next = NULL;
  }
  return node;
}

static GLNode *parse_list(const char **p);

static GLNode *parse_element(const char **p) {
  while (isspace((unsigned char)**p)) {
    (*p)++;
  }
  if (**p == '(') {
    return parse_list(p);
  }
  if (**p == '\0' || **p == ')' || **p == ',') {
    return NULL;
  }
  return new_atom(*(*p)++);
}

static GLNode *parse_list(const char **p) {
  if (**p != '(') {
    return NULL;
  }
  (*p)++; /* 跳过 '(' */
  GLNode *list = new_list();
  if (list == NULL) {
    return NULL;
  }

  while (isspace((unsigned char)**p)) {
    (*p)++;
  }
  if (**p == ')') {
    (*p)++;
    return list;
  }

  GLNode *tail = NULL;
  while (**p != '\0' && **p != ')') {
    GLNode *elem = parse_element(p);
    if (elem == NULL) {
      break;
    }
    if (list->value.child == NULL) {
      list->value.child = elem;
    } else {
      tail->next = elem;
    }
    tail = elem;

    while (isspace((unsigned char)**p)) {
      (*p)++;
    }
    if (**p == ',') {
      (*p)++;
    } else {
      break;
    }
  }

  if (**p == ')') {
    (*p)++;
  }
  return list;
}

void glist_print(const GLNode *list) {
  if (list == NULL || list->tag != LIST) {
    return;
  }
  printf("(");
  for (GLNode *p = list->value.child; p != NULL; p = p->next) {
    if (p->tag == ATOM) {
      printf("%c", p->value.atom);
    } else {
      glist_print(p);
    }
    if (p->next != NULL) {
      printf(",");
    }
  }
  printf(")");
}

/* 原子深度为 0，空表深度为 1，表深度 = 1 + 子元素最大深度 */
int glist_depth(const GLNode *list) {
  if (list == NULL || list->tag != LIST) {
    return 0;
  }
  int max_depth = 0;
  for (const GLNode *p = list->value.child; p != NULL; p = p->next) {
    int d = (p->tag == ATOM) ? 0 : glist_depth(p);
    if (d > max_depth) {
      max_depth = d;
    }
  }
  return max_depth + 1;
}

int glist_atom_count(const GLNode *list) {
  if (list == NULL || list->tag != LIST) {
    return 0;
  }
  int count = 0;
  for (const GLNode *p = list->value.child; p != NULL; p = p->next) {
    if (p->tag == ATOM) {
      count++;
    } else {
      count += glist_atom_count(p);
    }
  }
  return count;
}

void glist_destroy(GLNode *list) {
  if (list == NULL) {
    return;
  }
  if (list->tag == LIST) {
    GLNode *p = list->value.child;
    while (p != NULL) {
      GLNode *next = p->next;
      glist_destroy(p);
      p = next;
    }
  }
  free(list);
}

int main(void) {
  const char *text = "(a,(b,(c,d)),e)";
  const char *p = text;
  GLNode *list = parse_list(&p);

  if (list == NULL) {
    printf("解析失败\n");
    return 1;
  }

  printf("广义表：");
  glist_print(list);
  printf("\n深度：%d\n", glist_depth(list));
  printf("原子个数：%d\n", glist_atom_count(list));

  glist_destroy(list);
  return 0;
}
