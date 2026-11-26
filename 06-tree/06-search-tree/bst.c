/*
 * 二叉排序树（BST）
 *
 * 性质：左子树所有结点 < 根 < 右子树所有结点。
 * 查找、插入平均 O(log n)，最坏（退化成链）O(n)。
 *
 * 删除分三种情况：
 *   1. 叶子：直接删除；
 *   2. 只有一个孩子：用孩子替代；
 *   3. 有两个孩子：用右子树最小值（中序后继）替代，再删除后继。
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct BSTNode {
  int key;
  struct BSTNode *left;
  struct BSTNode *right;
} BSTNode;

static BSTNode *new_node(int key) {
  BSTNode *node = (BSTNode *)malloc(sizeof(BSTNode));
  if (node != NULL) {
    node->key = key;
    node->left = node->right = NULL;
  }
  return node;
}

BSTNode *bst_insert(BSTNode *root, int key) {
  if (root == NULL) {
    return new_node(key);
  }
  if (key < root->key) {
    root->left = bst_insert(root->left, key);
  } else if (key > root->key) {
    root->right = bst_insert(root->right, key);
  }
  /* key 已存在时不重复插入 */
  return root;
}

BSTNode *bst_search(BSTNode *root, int key) {
  while (root != NULL) {
    if (key == root->key) {
      return root;
    }
    root = (key < root->key) ? root->left : root->right;
  }
  return NULL;
}

static BSTNode *min_node(BSTNode *root) {
  while (root != NULL && root->left != NULL) {
    root = root->left;
  }
  return root;
}

BSTNode *bst_delete(BSTNode *root, int key) {
  if (root == NULL) {
    return NULL;
  }
  if (key < root->key) {
    root->left = bst_delete(root->left, key);
  } else if (key > root->key) {
    root->right = bst_delete(root->right, key);
  } else {
    if (root->left == NULL) {
      BSTNode *right = root->right;
      free(root);
      return right;
    }
    if (root->right == NULL) {
      BSTNode *left = root->left;
      free(root);
      return left;
    }
    BSTNode *successor = min_node(root->right);
    root->key = successor->key;
    root->right = bst_delete(root->right, successor->key);
  }
  return root;
}

void bst_inorder(const BSTNode *root) {
  if (root == NULL) {
    return;
  }
  bst_inorder(root->left);
  printf("%d ", root->key);
  bst_inorder(root->right);
}

void bst_free(BSTNode *root) {
  if (root == NULL) {
    return;
  }
  bst_free(root->left);
  bst_free(root->right);
  free(root);
}

int main(void) {
  BSTNode *root = NULL;
  int values[] = {50, 30, 70, 20, 40, 60, 80};
  for (int i = 0; i < (int)(sizeof(values) / sizeof(values[0])); ++i) {
    root = bst_insert(root, values[i]);
  }

  printf("插入后中序：");
  bst_inorder(root);
  printf("\n");

  printf("查找 40：%s\n", bst_search(root, 40) != NULL ? "找到" : "未找到");
  printf("查找 55：%s\n", bst_search(root, 55) != NULL ? "找到" : "未找到");

  root = bst_delete(root, 20);
  root = bst_delete(root, 30);
  root = bst_delete(root, 50);

  printf("删除 20、30、50 后中序：");
  bst_inorder(root);
  printf("\n");

  bst_free(root);
  return 0;
}
