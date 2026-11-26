/*
 * 二叉排序树（BST）—— 完整操作版
 * ------------------------------------------------------------
 * 性质：
 *   左子树所有结点 < 根 < 右子树所有结点
 *   中序遍历得到递增序列
 *
 * 平均复杂度：
 *   查找/插入/删除 O(log n)
 * 最坏复杂度：
 *   O(n)（插入顺序单调时退化成单链表）
 *
 * 删除的三种情况：
 *   1. 叶子：直接删除
 *   2. 只有一个孩子：用孩子替代
 *   3. 有两个孩子：用中序后继（右子树最小值）替代，再删除后继
 *
 * 本文件包含：
 *   插入、查找、最小/最大、前驱/后继、第 k 小、范围输出、
 *   高度、结点数、合法性检查、三种遍历、删除
 */

#include <stdio.h>
#include <stdlib.h>

typedef struct BSTNode {
  int key;
  struct BSTNode *left;
  struct BSTNode *right;
} BSTNode;

/* ------------------------- 基础 ------------------------- */

static BSTNode *bst_new_node(int key) {
  BSTNode *node = (BSTNode *)malloc(sizeof(BSTNode));
  if (node == NULL) {
    return NULL;
  }
  node->key = key;
  node->left = node->right = NULL;
  return node;
}

/* 插入：重复 key 不插入，返回根 */
BSTNode *bst_insert(BSTNode *root, int key) {
  if (root == NULL) {
    return bst_new_node(key);
  }
  if (key < root->key) {
    root->left = bst_insert(root->left, key);
  } else if (key > root->key) {
    root->right = bst_insert(root->right, key);
  }
  return root;
}

/* 查找：迭代写法，利用 BST 有序性剪枝 */
BSTNode *bst_search(BSTNode *root, int key) {
  while (root != NULL) {
    if (key == root->key) {
      return root;
    }
    root = (key < root->key) ? root->left : root->right;
  }
  return NULL;
}

BSTNode *bst_min(BSTNode *root) {
  while (root != NULL && root->left != NULL) {
    root = root->left;
  }
  return root;
}

BSTNode *bst_max(BSTNode *root) {
  while (root != NULL && root->right != NULL) {
    root = root->right;
  }
  return root;
}

/* ------------------------- 删除 ------------------------- */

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
    BSTNode *successor = bst_min(root->right);
    root->key = successor->key;
    root->right = bst_delete(root->right, successor->key);
  }
  return root;
}

/* ------------------------- 前驱 / 后继 ------------------------- */

/* 中序前驱：小于 key 的最大结点 */
BSTNode *bst_predecessor(BSTNode *root, int key) {
  BSTNode *pred = NULL;
  while (root != NULL) {
    if (key < root->key) {
      root = root->left;
    } else if (key > root->key) {
      pred = root;
      root = root->right;
    } else {
      if (root->left != NULL) {
        BSTNode *p = root->left;
        while (p->right != NULL) p = p->right;
        return p;
      }
      return pred;
    }
  }
  return pred;
}

/* 中序后继：大于 key 的最小结点 */
BSTNode *bst_successor(BSTNode *root, int key) {
  BSTNode *succ = NULL;
  while (root != NULL) {
    if (key < root->key) {
      succ = root;
      root = root->left;
    } else if (key > root->key) {
      root = root->right;
    } else {
      if (root->right != NULL) {
        BSTNode *p = root->right;
        while (p->left != NULL) p = p->left;
        return p;
      }
      return succ;
    }
  }
  return succ;
}

/* ------------------------- 统计与校验 ------------------------- */

int bst_height(const BSTNode *root) {
  if (root == NULL) {
    return 0;
  }
  int left = bst_height(root->left);
  int right = bst_height(root->right);
  return (left > right ? left : right) + 1;
}

int bst_count(const BSTNode *root) {
  return root == NULL ? 0 : 1 + bst_count(root->left) + bst_count(root->right);
}

/* 用 long long 上下界检查，避免 int 边界问题 */
static int bst_is_valid_range(const BSTNode *root, long long min,
                              long long max) {
  if (root == NULL) {
    return 1;
  }
  if (root->key <= min || root->key >= max) {
    return 0;
  }
  return bst_is_valid_range(root->left, min, root->key) &&
         bst_is_valid_range(root->right, root->key, max);
}

int bst_is_valid(const BSTNode *root) {
  return bst_is_valid_range(root, -1000000000000LL, 1000000000000LL);
}

/* 第 k 小（k 从 1 开始），利用中序顺序 */
static void bst_kth_helper(const BSTNode *root, int k, int *count,
                           BSTNode **result) {
  if (root == NULL || *result != NULL) {
    return;
  }
  bst_kth_helper(root->left, k, count, result);
  (*count)++;
  if (*count == k) {
    *result = (BSTNode *)root;
    return;
  }
  bst_kth_helper(root->right, k, count, result);
}

BSTNode *bst_kth_smallest(BSTNode *root, int k) {
  if (k <= 0) {
    return NULL;
  }
  int count = 0;
  BSTNode *result = NULL;
  bst_kth_helper(root, k, &count, &result);
  return result;
}

/* 输出 [low, high] 范围内的 key，中序有序 */
void bst_range_print(const BSTNode *root, int low, int high) {
  if (root == NULL) {
    return;
  }
  if (low < root->key) {
    bst_range_print(root->left, low, high);
  }
  if (root->key >= low && root->key <= high) {
    printf("%d ", root->key);
  }
  if (root->key < high) {
    bst_range_print(root->right, low, high);
  }
}

/* ------------------------- 遍历 ------------------------- */

void bst_inorder(const BSTNode *root) {
  if (root == NULL) return;
  bst_inorder(root->left);
  printf("%d ", root->key);
  bst_inorder(root->right);
}

void bst_preorder(const BSTNode *root) {
  if (root == NULL) return;
  printf("%d ", root->key);
  bst_preorder(root->left);
  bst_preorder(root->right);
}

void bst_postorder(const BSTNode *root) {
  if (root == NULL) return;
  bst_postorder(root->left);
  bst_postorder(root->right);
  printf("%d ", root->key);
}

void bst_free(BSTNode *root) {
  if (root == NULL) return;
  bst_free(root->left);
  bst_free(root->right);
  free(root);
}

/* ------------------------- 测试 ------------------------- */

int main(void) {
  BSTNode *root = NULL;
  int values[] = {50, 30, 70, 20, 40, 60, 80, 35, 45, 65};
  int n = (int)(sizeof(values) / sizeof(values[0]));
  for (int i = 0; i < n; ++i) {
    root = bst_insert(root, values[i]);
  }

  printf("=== 1. 三种遍历 ===\n");
  printf("前序：");
  bst_preorder(root);
  printf("\n中序：");
  bst_inorder(root);
  printf("\n后序：");
  bst_postorder(root);
  printf("\n");

  printf("\n=== 2. 查找与极值 ===\n");
  printf("查找 40：%s\n", bst_search(root, 40) != NULL ? "找到" : "未找到");
  printf("查找 55：%s\n", bst_search(root, 55) != NULL ? "找到" : "未找到");
  printf("最小值：%d，最大值：%d\n", bst_min(root)->key, bst_max(root)->key);

  printf("\n=== 3. 前驱与后继 ===\n");
  BSTNode *pred = bst_predecessor(root, 40);
  BSTNode *succ = bst_successor(root, 40);
  printf("40 的前驱：%d，后继：%d\n", pred != NULL ? pred->key : -1,
         succ != NULL ? succ->key : -1);
  pred = bst_predecessor(root, 20);
  succ = bst_successor(root, 80);
  printf("20 的前驱：%s，80 的后继：%s\n",
         pred == NULL ? "无" : "有", succ == NULL ? "无" : "有");

  printf("\n=== 4. 第 k 小与范围查询 ===\n");
  for (int k = 1; k <= 5; ++k) {
    BSTNode *node = bst_kth_smallest(root, k);
    printf("第 %d 小：%d\n", k, node != NULL ? node->key : -1);
  }
  printf("范围 [35, 65]：");
  bst_range_print(root, 35, 65);
  printf("\n");

  printf("\n=== 5. 高度、结点数、合法性 ===\n");
  printf("高度=%d，结点数=%d，是 BST：%s\n", bst_height(root),
         bst_count(root), bst_is_valid(root) ? "是" : "否");

  printf("\n=== 6. 删除 ===\n");
  printf("删除 20（叶子）、30（一个孩子）、50（两个孩子）\n");
  root = bst_delete(root, 20);
  root = bst_delete(root, 30);
  root = bst_delete(root, 50);
  printf("删除后中序：");
  bst_inorder(root);
  printf("\n删除后高度=%d，结点数=%d，是 BST：%s\n", bst_height(root),
         bst_count(root), bst_is_valid(root) ? "是" : "否");

  bst_free(root);
  return 0;
}
