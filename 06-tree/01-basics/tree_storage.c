/*
 * 树的三种存储方式
 *
 * 1. 双亲表示法：每个结点保存 parent 下标，找父结点方便。
 * 2. 孩子表示法：每个结点保存第一个孩子和下一个兄弟，找孩子方便。
 * 3. 孩子兄弟表示法：left = 第一个孩子，right = 下一个兄弟，
 *    可以把任意树转换成二叉树。
 *
 * 示例树：
 *        A
 *      / | \
 *     B  C  D
 *    / \    |
 *   E   F   G
 */
#include <stdio.h>

#define N 7

typedef struct {
  char data;
  int parent;
} ParentNode;

typedef struct {
  char data;
  int first_child;
  int next_sibling;
} ChildSiblingNode;

int main(void) {
  /* 双亲表示法：下标 0..6 分别对应 A..G */
  ParentNode parent_tree[N] = {
      {'A', -1}, {'B', 0}, {'C', 0}, {'D', 0},
      {'E', 1},  {'F', 1}, {'G', 3},
  };

  printf("双亲表示法：\n");
  for (int i = 0; i < N; ++i) {
    printf("  %c parent=", parent_tree[i].data);
    if (parent_tree[i].parent == -1) {
      printf("无（根）\n");
    } else {
      printf("%c\n", parent_tree[parent_tree[i].parent].data);
    }
  }

  /* 孩子兄弟表示法：first_child 为第一个孩子，next_sibling 为右兄弟 */
  ChildSiblingNode cs_tree[N] = {
      {'A', 1, -1}, /* A 的第一个孩子 B，A 没有兄弟 */
      {'B', 4, 2},  /* B 的第一个孩子 E，B 的下一个兄弟 C */
      {'C', -1, 3}, /* C 没有孩子，C 的下一个兄弟 D */
      {'D', 6, -1}, /* D 的第一个孩子 G */
      {'E', -1, 5}, /* E 的下一个兄弟 F */
      {'F', -1, -1},
      {'G', -1, -1},
  };

  printf("\n孩子兄弟表示法（结点 -> 第一个孩子 / 下一个兄弟）：\n");
  for (int i = 0; i < N; ++i) {
    printf("  %c -> ", cs_tree[i].data);
    if (cs_tree[i].first_child == -1) {
      printf("无孩子");
    } else {
      printf("孩子 %c", cs_tree[cs_tree[i].first_child].data);
    }
    if (cs_tree[i].next_sibling != -1) {
      printf("，兄弟 %c", cs_tree[cs_tree[i].next_sibling].data);
    }
    printf("\n");
  }

  printf("\n把树转成二叉树后，按“左孩子/右兄弟”看：\n");
  for (int i = 0; i < N; ++i) {
    printf("  %c: left=", cs_tree[i].data);
    if (cs_tree[i].first_child == -1) {
      printf("NULL");
    } else {
      printf("%c", cs_tree[cs_tree[i].first_child].data);
    }
    printf(", right=");
    if (cs_tree[i].next_sibling == -1) {
      printf("NULL");
    } else {
      printf("%c", cs_tree[cs_tree[i].next_sibling].data);
    }
    printf("\n");
  }

  return 0;
}
