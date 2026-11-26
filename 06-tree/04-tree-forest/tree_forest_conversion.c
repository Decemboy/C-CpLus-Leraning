/*
 * 树、森林与二叉树的转换
 *
 * 使用“孩子兄弟”表示法：
 *   first_child（转换后的左孩子）
 *   next_sibling（转换后的右孩子）
 *
 * 转换规则：
 *   1. 树的每个结点，左指针指向第一个孩子；
 *   2. 右指针指向它在原树中的下一个兄弟；
 *   3. 森林把每棵树的根也看作兄弟，依次挂在右指针上。
 *
 * 示例树：
 *        A
 *      / | \
 *     B  C  D
 *    / \
 *   E   F
 *       |
 *       G
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct CSNode {
  char data;
  struct CSNode *first_child;
  struct CSNode *next_sibling;
} CSNode;

static CSNode *new_node(char data) {
  CSNode *node = (CSNode *)malloc(sizeof(CSNode));
  if (node != NULL) {
    node->data = data;
    node->first_child = node->next_sibling = NULL;
  }
  return node;
}

/* 转换后的二叉树先序遍历：先根，再左孩子，再右兄弟 */
void binary_preorder(const CSNode *root) {
  if (root == NULL) {
    return;
  }
  printf("%c ", root->data);
  binary_preorder(root->first_child);
  binary_preorder(root->next_sibling);
}

/* 转换后的二叉树中序遍历：左孩子，根，右兄弟 */
void binary_inorder(const CSNode *root) {
  if (root == NULL) {
    return;
  }
  binary_inorder(root->first_child);
  printf("%c ", root->data);
  binary_inorder(root->next_sibling);
}

/* 原树的先根遍历，与转换后二叉树的先序遍历一致 */
void tree_preorder(const CSNode *root) {
  if (root == NULL) {
    return;
  }
  printf("%c ", root->data);
  for (const CSNode *child = root->first_child; child != NULL;
       child = child->next_sibling) {
    tree_preorder(child);
  }
}

void free_tree(CSNode *root) {
  if (root == NULL) {
    return;
  }
  CSNode *child = root->first_child;
  while (child != NULL) {
    CSNode *next = child->next_sibling;
    free_tree(child);
    child = next;
  }
  free(root);
}

int main(void) {
  CSNode *A = new_node('A');
  CSNode *B = new_node('B');
  CSNode *C = new_node('C');
  CSNode *D = new_node('D');
  CSNode *E = new_node('E');
  CSNode *F = new_node('F');
  CSNode *G = new_node('G');

  A->first_child = B;
  B->next_sibling = C;
  C->next_sibling = D;

  B->first_child = E;
  E->next_sibling = F;
  F->first_child = G;

  printf("原树先根遍历：");
  tree_preorder(A);
  printf("\n");

  printf("转成二叉树后先序遍历：");
  binary_preorder(A);
  printf("\n");

  printf("转成二叉树后中序遍历：");
  binary_inorder(A);
  printf("\n");

  /* 森林示例：A 树和 H 树，根 A、H 互为兄弟 */
  CSNode *H = new_node('H');
  CSNode *I = new_node('I');
  H->first_child = I;
  A->next_sibling = H; /* 森林中第二棵树的根 */

  printf("\n森林（A、H）转二叉树后先序：");
  binary_preorder(A);
  printf("\n");

  A->next_sibling = NULL; /* 拆开森林，避免重复释放 */
  free_tree(A);
  free_tree(H);
  return 0;
}
