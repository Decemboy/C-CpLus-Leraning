/*
 * B 树（4 阶）—— 插入、查找、删除完整版
 * ------------------------------------------------------------
 * 阶数 m = 4：
 *   每个结点最多 m-1 = 3 个关键字
 *   每个非根结点最少 ceil(m/2)-1 = 1 个关键字
 *   内部结点最多 m = 4 个孩子
 *
 * 插入：
 *   在叶子中找位置；结点满则分裂，中间关键字上移。
 *
 * 删除（比插入复杂）：
 *   1. 关键字在叶子：直接删
 *   2. 关键字在内部结点：
 *      - 左孩子至少 t 个关键字：用前驱替代，再删前驱
 *      - 右孩子至少 t 个关键字：用后继替代，再删后继
 *      - 都不够：合并左右孩子和分隔关键字，再递归删
 *   3. 关键字不在当前结点：
 *      向下走之前保证目标孩子至少有 t 个关键字，
 *      不够就向兄弟借或合并。
 *
 * 说明：t = ceil(m/2) = 2，所以“至少 t 个关键字”等价于 n >= 2。
 */

#include <stdio.h>
#include <stdlib.h>

#define M 3 /* 每个结点最多 M 个关键字（4 阶） */
#define T 2 /* 最小度数，最少 T-1 个关键字 */

typedef struct BTreeNode {
  int keys[M];
  struct BTreeNode *children[M + 1];
  int n;
  int leaf;
} BTreeNode;

/* ------------------------- 创建与分裂 ------------------------- */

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

/* 分裂 parent->children[i]（该孩子已满，n == M） */
static void split_child(BTreeNode *parent, int i) {
  BTreeNode *child = parent->children[i];
  BTreeNode *right = new_node(child->leaf);
  if (right == NULL) {
    return;
  }

  /* 满结点 3 个关键字：左 1、中间上移、右 1 */
  right->n = 1;
  right->keys[0] = child->keys[2];
  if (!child->leaf) {
    right->children[0] = child->children[2];
    right->children[1] = child->children[3];
    child->children[2] = child->children[3] = NULL;
  }
  child->n = 1;

  for (int j = parent->n; j > i; --j) {
    parent->keys[j] = parent->keys[j - 1];
    parent->children[j + 1] = parent->children[j];
  }
  parent->keys[i] = child->keys[1];
  parent->children[i + 1] = right;
  parent->n++;
}

/* ------------------------- 插入 ------------------------- */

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

/* ------------------------- 查找 ------------------------- */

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

/* ------------------------- 删除辅助 ------------------------- */

/* 返回第一个 >= key 的关键字下标 */
static int find_key_index(const BTreeNode *node, int key) {
  int idx = 0;
  while (idx < node->n && node->keys[idx] < key) {
    idx++;
  }
  return idx;
}

/* 删除叶子中下标 idx 的关键字 */
static void remove_from_leaf(BTreeNode *node, int idx) {
  for (int i = idx + 1; i < node->n; ++i) {
    node->keys[i - 1] = node->keys[i];
  }
  node->n--;
}

/* 取子树最大关键字（前驱） */
static int get_predecessor(BTreeNode *node) {
  while (!node->leaf) {
    node = node->children[node->n];
  }
  return node->keys[node->n - 1];
}

/* 取子树最小关键字（后继） */
static int get_successor(BTreeNode *node) {
  while (!node->leaf) {
    node = node->children[0];
  }
  return node->keys[0];
}

/* 从兄弟借一个关键字到左边（node->children[idx] 是缺关键字的结点） */
static void borrow_from_prev(BTreeNode *node, int idx) {
  BTreeNode *child = node->children[idx];
  BTreeNode *sibling = node->children[idx - 1];

  for (int i = child->n; i > 0; --i) {
    child->keys[i] = child->keys[i - 1];
  }
  child->keys[0] = node->keys[idx - 1];

  if (!child->leaf) {
    for (int i = child->n + 1; i > 0; --i) {
      child->children[i] = child->children[i - 1];
    }
    child->children[0] = sibling->children[sibling->n];
  }
  node->keys[idx - 1] = sibling->keys[sibling->n - 1];
  child->n++;
  sibling->n--;
}

/* 从右兄弟借一个关键字到右边 */
static void borrow_from_next(BTreeNode *node, int idx) {
  BTreeNode *child = node->children[idx];
  BTreeNode *sibling = node->children[idx + 1];

  child->keys[child->n] = node->keys[idx];
  if (!child->leaf) {
    child->children[child->n + 1] = sibling->children[0];
  }
  node->keys[idx] = sibling->keys[0];

  for (int i = 1; i < sibling->n; ++i) {
    sibling->keys[i - 1] = sibling->keys[i];
  }
  if (!sibling->leaf) {
    for (int i = 1; i <= sibling->n; ++i) {
      sibling->children[i - 1] = sibling->children[i];
    }
  }
  child->n++;
  sibling->n--;
}

/* 合并 children[idx] + keys[idx] + children[idx+1] */
static void merge_children(BTreeNode *node, int idx) {
  BTreeNode *left = node->children[idx];
  BTreeNode *right = node->children[idx + 1];

  left->keys[left->n] = node->keys[idx];
  for (int i = 0; i < right->n; ++i) {
    left->keys[left->n + 1 + i] = right->keys[i];
  }
  if (!left->leaf) {
    for (int i = 0; i <= right->n; ++i) {
      left->children[left->n + 1 + i] = right->children[i];
    }
  }
  left->n += right->n + 1;

  for (int i = idx + 1; i < node->n; ++i) {
    node->keys[i - 1] = node->keys[i];
    node->children[i] = node->children[i + 1];
  }
  node->n--;
  free(right);
}

/* 保证 node->children[idx] 至少有 T 个关键字（不够则借/合并） */
static void fill_child(BTreeNode *node, int idx) {
  if (idx > 0 && node->children[idx - 1]->n >= T) {
    borrow_from_prev(node, idx);
  } else if (idx < node->n && node->children[idx + 1]->n >= T) {
    borrow_from_next(node, idx);
  } else {
    if (idx == node->n) {
      idx--;
    }
    merge_children(node, idx);
  }
}

static void btree_remove(BTreeNode *node, int key);

/* 关键字在内部结点：用前驱/后继替代，或合并 */
static void remove_from_internal(BTreeNode *node, int idx) {
  int key = node->keys[idx];

  if (node->children[idx]->n >= T) {
    int pred = get_predecessor(node->children[idx]);
    node->keys[idx] = pred;
    btree_remove(node->children[idx], pred);
  } else if (node->children[idx + 1]->n >= T) {
    int succ = get_successor(node->children[idx + 1]);
    node->keys[idx] = succ;
    btree_remove(node->children[idx + 1], succ);
  } else {
    merge_children(node, idx);
    btree_remove(node->children[idx], key);
  }
}

/* 从以 node 为根的子树删除 key；调用者保证 key 存在 */
static void btree_remove(BTreeNode *node, int key) {
  int idx = find_key_index(node, key);

  if (idx < node->n && node->keys[idx] == key) {
    if (node->leaf) {
      remove_from_leaf(node, idx);
    } else {
      remove_from_internal(node, idx);
    }
    return;
  }

  if (node->leaf) {
    return; /* 不存在 */
  }

  int child_idx = idx;
  if (node->children[child_idx]->n < T) {
    fill_child(node, child_idx);
    if (child_idx > node->n) {
      child_idx = node->n; /* 合并后下标可能变化 */
    }
  }
  btree_remove(node->children[child_idx], key);
}

/* 对外删除：处理根结点变空的情况 */
BTreeNode *btree_delete(BTreeNode *root, int key) {
  if (root == NULL) {
    return NULL;
  }
  btree_remove(root, key);
  if (root->n == 0 && !root->leaf) {
    BTreeNode *new_root = root->children[0];
    free(root);
    return new_root;
  }
  return root;
}

/* ------------------------- 输出与释放 ------------------------- */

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

/* 检查每个结点关键字个数、关键字有序、叶子深度一致 */
static int btree_check(const BTreeNode *root, int depth, int *leaf_depth,
                       int *first_leaf) {
  if (root == NULL) {
    return 1;
  }
  if (root->n > M || (depth > 0 && root->n < T - 1)) {
    return 0;
  }
  for (int i = 1; i < root->n; ++i) {
    if (root->keys[i - 1] >= root->keys[i]) {
      return 0;
    }
  }
  if (root->leaf) {
    if (!*first_leaf) {
      *first_leaf = 1;
      *leaf_depth = depth;
    }
    return depth == *leaf_depth;
  }
  for (int i = 0; i <= root->n; ++i) {
    if (!btree_check(root->children[i], depth + 1, leaf_depth, first_leaf)) {
      return 0;
    }
  }
  return 1;
}

int btree_is_valid(const BTreeNode *root) {
  int first_leaf = 0;
  int leaf_depth = 0;
  return btree_check(root, 0, &leaf_depth, &first_leaf);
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

/* ------------------------- 测试 ------------------------- */

int main(void) {
  BTreeNode *root = NULL;
  int values[] = {10, 20, 30, 40, 50, 60, 70, 80, 90};
  int n = (int)(sizeof(values) / sizeof(values[0]));
  for (int i = 0; i < n; ++i) {
    root = btree_insert(root, values[i]);
  }

  printf("=== 1. 插入后的 B 树 ===\n");
  btree_print(root, 0);
  printf("查找 60：%s\n", btree_search(root, 60) != NULL ? "找到" : "未找到");
  printf("查找 65：%s\n", btree_search(root, 65) != NULL ? "找到" : "未找到");
  printf("合法性：%s\n", btree_is_valid(root) ? "通过" : "失败");

  printf("\n=== 2. 删除叶子/内部结点 ===\n");
  int deletes[] = {10, 20, 30, 40, 50, 60, 70, 80, 90};
  for (int i = 0; i < n; ++i) {
    root = btree_delete(root, deletes[i]);
    printf("删除 %d 后，合法性：%s，剩余关键字：", deletes[i],
           btree_is_valid(root) ? "通过" : "失败");
    /* 用中序方式统计剩余关键字，简单起见直接打印树 */
    printf("\n");
    btree_print(root, 0);
  }

  btree_free(root);
  return 0;
}
