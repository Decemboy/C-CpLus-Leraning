/*
 * 中序线索二叉树
 *
 * 结点增加两个标志位：
 *   ltag == 1：left 指向前驱线索；ltag == 0：left 指向左孩子
 *   rtag == 1：right 指向后继线索；rtag == 0：right 指向右孩子
 *
 * 线索化后，中序遍历不需要栈，也不需要递归：
 *   找最左结点 -> 沿后继线索一路访问。
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct ThreadNode {
  char data;
  struct ThreadNode *left;
  struct ThreadNode *right;
  int ltag; /* 0 = 孩子，1 = 前驱线索 */
  int rtag; /* 0 = 孩子，1 = 后继线索 */
} ThreadNode;

static ThreadNode *prev = NULL;

static ThreadNode *new_node(char data) {
  ThreadNode *node = (ThreadNode *)malloc(sizeof(ThreadNode));
  if (node != NULL) {
    node->data = data;
    node->left = node->right = NULL;
    node->ltag = node->rtag = 0;
  }
  return node;
}

/* 中序线索化：递归过程中用 prev 记录上一个访问的结点 */
void inorder_thread(ThreadNode *root) {
  if (root == NULL) {
    return;
  }

  inorder_thread(root->left);

  if (root->left == NULL) {
    root->left = prev;
    root->ltag = 1;
  }
  if (prev != NULL && prev->right == NULL) {
    prev->right = root;
    prev->rtag = 1;
  }
  prev = root;

  inorder_thread(root->right);
}

static ThreadNode *first_node(ThreadNode *node) {
  while (node != NULL && node->ltag == 0) {
    node = node->left;
  }
  return node;
}

static ThreadNode *next_node(ThreadNode *node) {
  if (node == NULL) {
    return NULL;
  }
  if (node->rtag == 1) {
    return node->right;
  }
  return first_node(node->right);
}

/* 沿线索中序遍历 */
void inorder_traverse(ThreadNode *root) {
  ThreadNode *p = first_node(root);
  while (p != NULL) {
    printf("%c ", p->data);
    p = next_node(p);
  }
}

void free_tree(ThreadNode *root) {
  if (root == NULL) {
    return;
  }
  if (root->ltag == 0) {
    free_tree(root->left);
  }
  if (root->rtag == 0) {
    free_tree(root->right);
  }
  free(root);
}

int main(void) {
  /*
   *        A
   *      /   \
   *     B     C
   *    / \   /
   *   D   E F
   */
  ThreadNode *root = new_node('A');
  root->left = new_node('B');
  root->right = new_node('C');
  root->left->left = new_node('D');
  root->left->right = new_node('E');
  root->right->left = new_node('F');

  prev = NULL;
  inorder_thread(root);

  printf("中序线索二叉树遍历：");
  inorder_traverse(root);
  printf("\n");

  free_tree(root);
  return 0;
}
