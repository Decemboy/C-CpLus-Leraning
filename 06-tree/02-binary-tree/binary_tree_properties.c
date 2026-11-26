/*
 * 二叉树的基本性质与顺序存储
 *
 * 本文件：
 *   1. 用二叉链表建一棵树，统计结点数、叶子数、深度、度为 1/2 的结点数
 *   2. 用顺序存储（数组下标从 1 开始）表示完全二叉树
 *      ｜ 结点 i 的左孩子是 2i，右孩子是 2i+1，父结点是 i/2
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct TreeNode {
  char data;
  struct TreeNode *left;
  struct TreeNode *right;
} TreeNode;

static TreeNode *new_node(char data) {
  TreeNode *node = (TreeNode *)malloc(sizeof(TreeNode));
  if (node != NULL) {
    node->data = data;
    node->left = node->right = NULL;
  }
  return node;
}

int count_nodes(const TreeNode *root) {
  if (root == NULL) {
    return 0;
  }
  return 1 + count_nodes(root->left) + count_nodes(root->right);
}

int count_leaves(const TreeNode *root) {
  if (root == NULL) {
    return 0;
  }
  if (root->left == NULL && root->right == NULL) {
    return 1;
  }
  return count_leaves(root->left) + count_leaves(root->right);
}

int tree_depth(const TreeNode *root) {
  if (root == NULL) {
    return 0;
  }
  int left = tree_depth(root->left);
  int right = tree_depth(root->right);
  return 1 + (left > right ? left : right);
}

int count_degree_one(const TreeNode *root) {
  if (root == NULL) {
    return 0;
  }
  int self = ((root->left == NULL) != (root->right == NULL)) ? 1 : 0;
  return self + count_degree_one(root->left) + count_degree_one(root->right);
}

int count_degree_two(const TreeNode *root) {
  if (root == NULL) {
    return 0;
  }
  int self = (root->left != NULL && root->right != NULL) ? 1 : 0;
  return self + count_degree_two(root->left) + count_degree_two(root->right);
}

void free_tree(TreeNode *root) {
  if (root == NULL) {
    return;
  }
  free_tree(root->left);
  free_tree(root->right);
  free(root);
}

int main(void) {
  /*
   *        A
   *      /   \
   *     B     C
   *    / \   /
   *   D   E F
   *  /
   * G
   */
  TreeNode *root = new_node('A');
  root->left = new_node('B');
  root->right = new_node('C');
  root->left->left = new_node('D');
  root->left->right = new_node('E');
  root->right->left = new_node('F');
  root->left->left->left = new_node('G');

  int nodes = count_nodes(root);
  printf("结点数：%d\n", nodes);
  printf("叶子数：%d\n", count_leaves(root));
  printf("深度：%d\n", tree_depth(root));
  printf("度为 1 的结点数：%d\n", count_degree_one(root));
  printf("度为 2 的结点数：%d\n", count_degree_two(root));
  printf("度为 0 的结点数：%d\n", count_leaves(root));

  /* 顺序存储：下标 0 不用，从 1 开始 */
  printf("\n顺序存储的完全二叉树：\n");
  char seq[8] = {0, 'A', 'B', 'C', 'D', 'E', 'F', 'G'};
  for (int i = 1; i <= 7; ++i) {
    printf("i=%d data=%c", i, seq[i]);
    if (2 * i <= 7) {
      printf(" left=%c", seq[2 * i]);
    }
    if (2 * i + 1 <= 7) {
      printf(" right=%c", seq[2 * i + 1]);
    }
    if (i / 2 >= 1) {
      printf(" parent=%c", seq[i / 2]);
    }
    printf("\n");
  }

  free_tree(root);
  return 0;
}
