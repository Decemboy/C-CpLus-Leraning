/*
 * B+ 树（4 阶简化版）
 *
 * 与 B 树的区别：
 *   1. 所有关键字都出现在叶子结点，内部结点只保存索引（分隔键）；
 *   2. 叶子结点按大小用 next 指针串成链表，适合范围查询；
 *   3. 查找最终一定落到叶子。
 *
 * 这里实现插入、查找、范围查询和叶子链表遍历。
 * 为了突出结构，阶数取 4：每个结点最多 3 个关键字、4 个孩子。
 */
#include <stdio.h>
#include <stdlib.h>

#define BP_MAX_KEYS 3
#define BP_MAX_CHILDREN 4

typedef struct BPNode {
  /* 多留一个位置，便于插入后临时保存溢出的关键字/孩子 */
  int keys[BP_MAX_KEYS + 1];
  struct BPNode *children[BP_MAX_CHILDREN + 1];
  struct BPNode *next; /* 仅叶子使用：指向下一个叶子 */
  int n;
  int leaf;
} BPNode;

typedef struct {
  int has_split;
  int key;
  BPNode *right;
} SplitResult;

static BPNode *new_node(int leaf) {
  BPNode *node = (BPNode *)malloc(sizeof(BPNode));
  if (node != NULL) {
    node->n = 0;
    node->leaf = leaf;
    node->next = NULL;
    for (int i = 0; i <= BP_MAX_CHILDREN; ++i) {
      node->children[i] = NULL;
    }
  }
  return node;
}

/* 在叶子中插入，返回是否发生分裂 */
static SplitResult insert_leaf(BPNode *leaf, int key) {
  SplitResult result = {0, 0, NULL};

  int pos = leaf->n - 1;
  while (pos >= 0 && key < leaf->keys[pos]) {
    leaf->keys[pos + 1] = leaf->keys[pos];
    pos--;
  }
  leaf->keys[pos + 1] = key;
  leaf->n++;

  if (leaf->n <= BP_MAX_KEYS) {
    return result;
  }

  /* 叶子溢出：4 个关键字分成左右各 2 个，右叶第一个关键字上移 */
  BPNode *right = new_node(1);
  if (right == NULL) {
    return result;
  }
  right->n = 2;
  right->keys[0] = leaf->keys[2];
  right->keys[1] = leaf->keys[3];
  leaf->n = 2;

  right->next = leaf->next;
  leaf->next = right;

  result.has_split = 1;
  result.key = right->keys[0];
  result.right = right;
  return result;
}

static SplitResult insert_rec(BPNode *node, int key) {
  SplitResult result = {0, 0, NULL};

  if (node->leaf) {
    return insert_leaf(node, key);
  }

  int i = 0;
  while (i < node->n && key >= node->keys[i]) {
    i++;
  }

  SplitResult child_split = insert_rec(node->children[i], key);
  if (!child_split.has_split) {
    return result;
  }

  /* 把子结点分裂出来的分隔键和右孩子插入当前结点 */
  int pos = i;
  for (int j = node->n; j > pos; --j) {
    node->keys[j] = node->keys[j - 1];
    node->children[j + 1] = node->children[j];
  }
  node->keys[pos] = child_split.key;
  node->children[pos + 1] = child_split.right;
  node->n++;

  if (node->n <= BP_MAX_KEYS) {
    return result;
  }

  /* 内部结点溢出：4 个关键字、5 个孩子 -> 左 2 键、右 1 键，k2 上移 */
  BPNode *right = new_node(0);
  if (right == NULL) {
    return result;
  }
  right->n = 1;
  right->keys[0] = node->keys[3];
  right->children[0] = node->children[3];
  right->children[1] = node->children[4];

  result.has_split = 1;
  result.key = node->keys[2];
  result.right = right;

  node->n = 2;
  for (int j = 3; j <= BP_MAX_CHILDREN; ++j) {
    node->children[j] = NULL;
  }
  return result;
}

BPNode *bp_insert(BPNode *root, int key) {
  if (root == NULL) {
    root = new_node(1);
    root->keys[0] = key;
    root->n = 1;
    return root;
  }

  SplitResult split = insert_rec(root, key);
  if (split.has_split) {
    BPNode *new_root = new_node(0);
    if (new_root != NULL) {
      new_root->n = 1;
      new_root->keys[0] = split.key;
      new_root->children[0] = root;
      new_root->children[1] = split.right;
      return new_root;
    }
  }
  return root;
}

BPNode *bp_search(BPNode *root, int key) {
  if (root == NULL) {
    return NULL;
  }
  BPNode *node = root;
  while (node != NULL && !node->leaf) {
    int i = 0;
    while (i < node->n && key >= node->keys[i]) {
      i++;
    }
    node = node->children[i];
  }
  if (node == NULL) {
    return NULL;
  }
  for (int i = 0; i < node->n; ++i) {
    if (node->keys[i] == key) {
      return node;
    }
  }
  return NULL;
}

static BPNode *leftmost_leaf(BPNode *root) {
  while (root != NULL && !root->leaf) {
    root = root->children[0];
  }
  return root;
}

void bp_print_leaves(BPNode *root) {
  printf("叶子链表：");
  for (BPNode *leaf = leftmost_leaf(root); leaf != NULL; leaf = leaf->next) {
    printf("[");
    for (int i = 0; i < leaf->n; ++i) {
      printf("%d", leaf->keys[i]);
      if (i + 1 < leaf->n) {
        printf(" ");
      }
    }
    printf("]");
    if (leaf->next != NULL) {
      printf(" -> ");
    }
  }
  printf("\n");
}

void bp_range_query(BPNode *root, int low, int high) {
  BPNode *leaf = root;
  while (leaf != NULL && !leaf->leaf) {
    int i = 0;
    while (i < leaf->n && low >= leaf->keys[i]) {
      i++;
    }
    leaf = leaf->children[i];
  }

  printf("范围 [%d, %d]：", low, high);
  int found = 0;
  for (; leaf != NULL; leaf = leaf->next) {
    for (int i = 0; i < leaf->n; ++i) {
      if (leaf->keys[i] >= low && leaf->keys[i] <= high) {
        printf("%d ", leaf->keys[i]);
        found = 1;
      }
      if (leaf->keys[i] > high) {
        printf("\n");
        if (!found) {
          printf("（无）\n");
        }
        return;
      }
    }
  }
  printf("\n");
}

void bp_free(BPNode *root) {
  if (root == NULL) {
    return;
  }
  if (!root->leaf) {
    for (int i = 0; i <= root->n; ++i) {
      bp_free(root->children[i]);
    }
  }
  free(root);
}

int main(void) {
  BPNode *root = NULL;
  int values[] = {10, 20, 30, 40, 50, 60, 70, 80, 90, 95, 100};
  for (int i = 0; i < (int)(sizeof(values) / sizeof(values[0])); ++i) {
    root = bp_insert(root, values[i]);
  }

  bp_print_leaves(root);
  printf("查找 60：%s\n", bp_search(root, 60) != NULL ? "找到" : "未找到");
  printf("查找 65：%s\n", bp_search(root, 65) != NULL ? "找到" : "未找到");
  bp_range_query(root, 25, 75);

  bp_free(root);
  return 0;
}
