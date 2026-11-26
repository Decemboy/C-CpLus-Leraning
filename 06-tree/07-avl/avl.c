/*
 * 平衡二叉树（AVL）—— 插入 + 删除完整版
 * ------------------------------------------------------------
 * 平衡因子：
 *   BF = 左子树高度 - 右子树高度
 *   AVL 要求每个结点 BF ∈ {-1, 0, 1}
 *
 * 四种旋转：
 *   LL：在左孩子的左子树插入/删除导致左重 -> 右旋
 *   RR：在右孩子的右子树插入/删除导致右重 -> 左旋
 *   LR：先对左孩子左旋，再对失衡结点右旋
 *   RL：先对右孩子右旋，再对失衡结点左旋
 *
 * 删除：
 *   先按 BST 规则删除，再沿递归返回路径重新计算高度并 rebalance。
 *   删除可能让祖先结点失衡，所以每次回溯都要检查。
 *
 * 复杂度：
 *   查找/插入/删除 O(log n)
 *   空间 O(n)
 */

#include <stdio.h>
#include <stdlib.h>

typedef struct AVLNode {
  int key;
  int height;
  struct AVLNode *left;
  struct AVLNode *right;
} AVLNode;

/* ------------------------- 基础工具 ------------------------- */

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

/* ------------------------- 旋转 ------------------------- */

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
  if (node == NULL) {
    return NULL;
  }
  update_height(node);
  int bf = balance_factor(node);

  if (bf > 1) { /* 左重 */
    if (balance_factor(node->left) < 0) { /* LR */
      node->left = rotate_left(node->left);
    }
    return rotate_right(node); /* LL 或 LR 最后一步 */
  }
  if (bf < -1) { /* 右重 */
    if (balance_factor(node->right) > 0) { /* RL */
      node->right = rotate_right(node->right);
    }
    return rotate_left(node); /* RR 或 RL 最后一步 */
  }
  return node;
}

/* ------------------------- 插入 ------------------------- */

AVLNode *avl_insert(AVLNode *root, int key) {
  if (root == NULL) {
    return new_node(key);
  }
  if (key < root->key) {
    root->left = avl_insert(root->left, key);
  } else if (key > root->key) {
    root->right = avl_insert(root->right, key);
  } else {
    return root; /* 不重复插入 */
  }
  return rebalance(root);
}

/* ------------------------- 查找 ------------------------- */

AVLNode *avl_search(AVLNode *root, int key) {
  while (root != NULL) {
    if (key == root->key) {
      return root;
    }
    root = key < root->key ? root->left : root->right;
  }
  return NULL;
}

static AVLNode *avl_min(AVLNode *root) {
  while (root != NULL && root->left != NULL) {
    root = root->left;
  }
  return root;
}

/* ------------------------- 删除 ------------------------- */

AVLNode *avl_delete(AVLNode *root, int key) {
  if (root == NULL) {
    return NULL;
  }
  if (key < root->key) {
    root->left = avl_delete(root->left, key);
  } else if (key > root->key) {
    root->right = avl_delete(root->right, key);
  } else {
    if (root->left == NULL) {
      AVLNode *right = root->right;
      free(root);
      return right;
    }
    if (root->right == NULL) {
      AVLNode *left = root->left;
      free(root);
      return left;
    }
    /* 两个孩子：用右子树最小值替代，再删除后继 */
    AVLNode *successor = avl_min(root->right);
    root->key = successor->key;
    root->right = avl_delete(root->right, successor->key);
  }
  return rebalance(root);
}

/* ------------------------- 校验与统计 ------------------------- */

int avl_size(const AVLNode *root) {
  return root == NULL ? 0 : 1 + avl_size(root->left) + avl_size(root->right);
}

/* 检查 BST 性质 + 平衡因子是否合法 */
static int avl_check(const AVLNode *root, long long min, long long max) {
  if (root == NULL) {
    return 1;
  }
  if (root->key <= min || root->key >= max) {
    return 0;
  }
  int bf = balance_factor(root);
  if (bf < -1 || bf > 1) {
    return 0;
  }
  return avl_check(root->left, min, root->key) &&
         avl_check(root->right, root->key, max);
}

int avl_is_valid(const AVLNode *root) {
  return avl_check(root, -1000000000000LL, 1000000000000LL);
}

/* ------------------------- 输出 ------------------------- */

void avl_inorder(const AVLNode *root) {
  if (root == NULL) return;
  avl_inorder(root->left);
  printf("%d ", root->key);
  avl_inorder(root->right);
}

/* 逆时针旋转 90 度打印：右子树在上，左子树在下 */
void avl_print_tree(const AVLNode *root, int depth) {
  if (root == NULL) return;
  avl_print_tree(root->right, depth + 1);
  for (int i = 0; i < depth; ++i) {
    printf("    ");
  }
  printf("%d(h=%d,bf=%d)\n", root->key, root->height, balance_factor(root));
  avl_print_tree(root->left, depth + 1);
}

void avl_free(AVLNode *root) {
  if (root == NULL) return;
  avl_free(root->left);
  avl_free(root->right);
  free(root);
}

/* ------------------------- 测试 ------------------------- */

int main(void) {
  AVLNode *root = NULL;
  int values[] = {30, 20, 10, 40, 50, 45, 5, 35, 60, 70};
  int n = (int)(sizeof(values) / sizeof(values[0]));

  printf("=== 1. 插入并自动旋转 ===\n");
  for (int i = 0; i < n; ++i) {
    root = avl_insert(root, values[i]);
  }
  printf("中序：");
  avl_inorder(root);
  printf("\n树高：%d，结点数：%d，是 AVL：%s\n", height(root), avl_size(root),
         avl_is_valid(root) ? "是" : "否");
  printf("树形（右 -> 根 -> 左）：\n");
  avl_print_tree(root, 0);

  printf("\n=== 2. 查找 ===\n");
  printf("查找 45：%s\n", avl_search(root, 45) != NULL ? "找到" : "未找到");
  printf("查找 55：%s\n", avl_search(root, 55) != NULL ? "找到" : "未找到");

  printf("\n=== 3. 删除叶子 5 ===\n");
  root = avl_delete(root, 5);
  printf("中序：");
  avl_inorder(root);
  printf("\n树高=%d，是 AVL：%s\n", height(root), avl_is_valid(root) ? "是" : "否");

  printf("\n=== 4. 删除只有一个孩子的 70 ===\n");
  root = avl_delete(root, 70);
  printf("中序：");
  avl_inorder(root);
  printf("\n树高=%d，是 AVL：%s\n", height(root), avl_is_valid(root) ? "是" : "否");

  printf("\n=== 5. 删除有两个孩子的 30 ===\n");
  root = avl_delete(root, 30);
  printf("中序：");
  avl_inorder(root);
  printf("\n树高=%d，结点数=%d，是 AVL：%s\n", height(root), avl_size(root),
         avl_is_valid(root) ? "是" : "否");

  printf("\n=== 6. 删除后树形 ===\n");
  avl_print_tree(root, 0);

  avl_free(root);
  return 0;
}
