/*
 * B 树（4 阶，每个结点最多 3 个关键字、4 个孩子）
 *
 * 这是简化版 B 树，重点演示：
 *   1. 结点分裂：满结点（3 个关键字）从中间关键字处分裂；
 *   2. 根分裂：根满时长高一层；
 *   3. 查找：在结点内顺序查找，再沿孩子指针向下。
 *
 * 数据库索引中的 B 树/B+ 树会把阶数设得很大（如 100 以上），
 * 目的就是降低树高，减少磁盘 I/O。
 */
#include <stdio.h>
#include <stdlib.h>

#define M 3 /* 每个结点最多 M 个关键字 */

typedef struct BTreeNode {
  int keys[M];
  struct BTreeNode *children[M + 1];
  int n;
  int leaf;
} BTreeNode;

static BTreeNode *new_node(int leaf) {
  BTreeNode *node = (BTreeNode *)malloc(sizeof(BTreeNode));
  if (node != NULL) {
    node->n = 0;
    node->leaf = leaf;
    for (int i = 0; i <= M; ++i) {
      node->children[i] = NULL;
    }
  }
  return node;
}

/* 分裂 parent->children[i]（该孩子已满） */
static void split_child(BTreeNode *parent, int i) {
  BTreeNode *child = parent->children[i];
  BTreeNode *right = new_node(child->leaf);
  if (right == NULL) {
    return;
  }

  /* 4 阶 B 树：满结点有 3 个关键字，分裂后左右各 1 个，中间 1 个上移 */
  right->n = 1;
  right->keys[0] = child->keys[2];

  if (!child->leaf) {
    right->children[0] = child->children[2];
    right->children[1] = child->children[3];
    child->children[2] = child->children[3] = NULL;
  }
  child->n = 1;

  /* 父结点腾出位置 */
  for (int j = parent->n; j > i; --j) {
    parent->keys[j] = parent->keys[j - 1];
    parent->children[j + 1] = parent->children[j];
  }
  parent->keys[i] = child->keys[1];
  parent->children[i + 1] = right;
  parent->n++;
}

static void insert_nonfull(BTreeNode *node, int key) {
  int i = node->n - 1;
  if (node->leaf) {
    while (i >= 0 && key < node->keys[i]) {
      node->keys[i + 1] = node->keys[i];
      i--;
    }
    node->keys[i + 1] = key;
    node->n++;
    return;
  }

  while (i >= 0 && key < node->keys[i]) {
    i--;
  }
  i++;
  if (node->children[i]->n == M) {
    split_child(node, i);
    if (key > node->keys[i]) {
      i++;
    }
  }
  insert_nonfull(node->children[i], key);
}

BTreeNode *btree_insert(BTreeNode *root, int key) {
  if (root == NULL) {
    root = new_node(1);
    root->keys[0] = key;
    root->n = 1;
    return root;
  }

  if (root->n == M) {
    BTreeNode *new_root = new_node(0);
    if (new_root == NULL) {
      return root;
    }
    new_root->children[0] = root;
    split_child(new_root, 0);
    insert_nonfull(new_root, key);
    return new_root;
  }

  insert_nonfull(root, key);
  return root;
}

BTreeNode *btree_search(BTreeNode *root, int key) {
  if (root == NULL) {
    return NULL;
  }
  int i = 0;
  while (i < root->n && key > root->keys[i]) {
    i++;
  }
  if (i < root->n && key == root->keys[i]) {
    return root;
  }
  if (root->leaf) {
    return NULL;
  }
  return btree_search(root->children[i], key);
}

void btree_print(const BTreeNode *root, int depth) {
  if (root == NULL) {
    return;
  }
  for (int i = 0; i < root->n; ++i) {
    if (!root->leaf) {
      btree_print(root->children[i], depth + 1);
    }
    for (int k = 0; k < depth; ++k) {
      printf("    ");
    }
    printf("%d\n", root->keys[i]);
  }
  if (!root->leaf) {
    btree_print(root->children[root->n], depth + 1);
  }
}

void btree_free(BTreeNode *root) {
  if (root == NULL) {
    return;
  }
  if (!root->leaf) {
    for (int i = 0; i <= root->n; ++i) {
      btree_free(root->children[i]);
    }
  }
  free(root);
}

int main(void) {
  BTreeNode *root = NULL;
  int values[] = {10, 20, 30, 40, 50, 60, 70, 80, 90};
  for (int i = 0; i < (int)(sizeof(values) / sizeof(values[0])); ++i) {
    root = btree_insert(root, values[i]);
  }

  printf("B 树中序输出（缩进表示层级）：\n");
  btree_print(root, 0);

  printf("\n查找 60：%s\n", btree_search(root, 60) != NULL ? "找到" : "未找到");
  printf("查找 65：%s\n", btree_search(root, 65) != NULL ? "找到" : "未找到");

  btree_free(root);
  return 0;
}
