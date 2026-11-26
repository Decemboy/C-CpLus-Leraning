/*
 * 平衡二叉树（AVL）
 *
 * 平衡因子 BF = 左子树高度 - 右子树高度，取值只能是 -1、0、1。
 * 插入导致失衡时，根据“失衡结点”和“插入位置”做四种旋转：
 *   LL：右旋
 *   RR：左旋
 *   LR：先左旋左孩子，再右旋失衡结点
 *   RL：先右旋右孩子，再左旋失衡结点
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct AVLNode {
  int key;
  int height;
  struct AVLNode *left;
  struct AVLNode *right;
} AVLNode;

static int height(const AVLNode *node) { return node == NULL ? 0 : node->height; }

static int max_int(int a, int b) { return a > b ? a : b; }

static void update_height(AVLNode *node) {
  if (node != NULL) {
    node->height = 1 + max_int(height(node->left), height(node->right));
  }
}

static int balance_factor(const AVLNode *node) {
  return node == NULL ? 0 : height(node->left) - height(node->right);
}

static AVLNode *new_node(int key) {
  AVLNode *node = (AVLNode *)malloc(sizeof(AVLNode));
  if (node != NULL) {
    node->key = key;
    node->height = 1;
    node->left = node->right = NULL;
  }
  return node;
}

static AVLNode *rotate_left(AVLNode *x) {
  AVLNode *y = x->right;
  AVLNode *t2 = y->left;
  y->left = x;
  x->right = t2;
  update_height(x);
  update_height(y);
  return y;
}

static AVLNode *rotate_right(AVLNode *x) {
  AVLNode *y = x->left;
  AVLNode *t2 = y->right;
  y->right = x;
  x->left = t2;
  update_height(x);
  update_height(y);
  return y;
}

static AVLNode *rebalance(AVLNode *node) {
  update_height(node);
  int bf = balance_factor(node);

  if (bf > 1) { /* 左重 */
    if (balance_factor(node->left) < 0) { /* LR */
      node->left = rotate_left(node->left);
    }
    return rotate_right(node); /* LL 或 LR 的最后一步 */
  }
  if (bf < -1) { /* 右重 */
    if (balance_factor(node->right) > 0) { /* RL */
      node->right = rotate_right(node->right);
    }
    return rotate_left(node); /* RR 或 RL 的最后一步 */
  }
  return node;
}

AVLNode *avl_insert(AVLNode *root, int key) {
  if (root == NULL) {
    return new_node(key);
  }
  if (key < root->key) {
    root->left = avl_insert(root->left, key);
  } else if (key > root->key) {
    root->right = avl_insert(root->right, key);
  } else {
    return root;
  }
  return rebalance(root);
}

void avl_inorder(const AVLNode *root) {
  if (root == NULL) {
    return;
  }
  avl_inorder(root->left);
  printf("%d ", root->key);
  avl_inorder(root->right);
}

void avl_print_tree(const AVLNode *root, int depth) {
  if (root == NULL) {
    return;
  }
  avl_print_tree(root->right, depth + 1);
  for (int i = 0; i < depth; ++i) {
    printf("    ");
  }
  printf("%d(h=%d,bf=%d)\n", root->key, root->height, balance_factor(root));
  avl_print_tree(root->left, depth + 1);
}

void avl_free(AVLNode *root) {
  if (root == NULL) {
    return;
  }
  avl_free(root->left);
  avl_free(root->right);
  free(root);
}

int main(void) {
  AVLNode *root = NULL;
  int values[] = {30, 20, 10, 40, 50, 45, 5, 35};
  for (int i = 0; i < (int)(sizeof(values) / sizeof(values[0])); ++i) {
    root = avl_insert(root, values[i]);
  }

  printf("AVL 中序：");
  avl_inorder(root);
  printf("\n树高：%d\n", height(root));

  printf("树形（右 -> 根 -> 左）：\n");
  avl_print_tree(root, 0);

  avl_free(root);
  return 0;
}
