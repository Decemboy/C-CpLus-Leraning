/*
 * 红黑树（插入 + 合法性检查）
 *
 * 五条性质：
 *   1. 每个结点是红色或黑色；
 *   2. 根结点是黑色；
 *   3. 叶子（NULL）是黑色；
 *   4. 红色结点的两个孩子都是黑色（不能红红相连）；
 *   5. 从任一结点到其叶子的所有路径包含相同数目的黑色结点。
 *
 * 与 AVL 相比，红黑树不追求严格平衡，插入/删除时旋转次数更少，
 * 适合频繁插入删除的场景（如 std::map、Java TreeMap）。
 */
#include <stdio.h>
#include <stdlib.h>

typedef enum { RED = 0, BLACK = 1 } Color;

typedef struct RBNode {
  int key;
  Color color;
  struct RBNode *parent;
  struct RBNode *left;
  struct RBNode *right;
} RBNode;

static Color color_of(const RBNode *node) {
  return node == NULL ? BLACK : node->color;
}

static RBNode *new_node(int key) {
  RBNode *node = (RBNode *)malloc(sizeof(RBNode));
  if (node != NULL) {
    node->key = key;
    node->color = RED;
    node->parent = node->left = node->right = NULL;
  }
  return node;
}

static void rotate_left(RBNode **root, RBNode *x) {
  RBNode *y = x->right;
  x->right = y->left;
  if (y->left != NULL) {
    y->left->parent = x;
  }
  y->parent = x->parent;
  if (x->parent == NULL) {
    *root = y;
  } else if (x == x->parent->left) {
    x->parent->left = y;
  } else {
    x->parent->right = y;
  }
  y->left = x;
  x->parent = y;
}

static void rotate_right(RBNode **root, RBNode *x) {
  RBNode *y = x->left;
  x->left = y->right;
  if (y->right != NULL) {
    y->right->parent = x;
  }
  y->parent = x->parent;
  if (x->parent == NULL) {
    *root = y;
  } else if (x == x->parent->right) {
    x->parent->right = y;
  } else {
    x->parent->left = y;
  }
  y->right = x;
  x->parent = y;
}

static void insert_fixup(RBNode **root, RBNode *z) {
  while (z->parent != NULL && z->parent->color == RED) {
    RBNode *parent = z->parent;
    RBNode *grand = parent->parent;

    if (parent == grand->left) {
      RBNode *uncle = grand->right;
      if (color_of(uncle) == RED) {
        parent->color = BLACK;
        uncle->color = BLACK;
        grand->color = RED;
        z = grand;
      } else {
        if (z == parent->right) {
          z = parent;
          rotate_left(root, z);
        }
        parent->color = BLACK;
        grand->color = RED;
        rotate_right(root, grand);
      }
    } else {
      RBNode *uncle = grand->left;
      if (color_of(uncle) == RED) {
        parent->color = BLACK;
        uncle->color = BLACK;
        grand->color = RED;
        z = grand;
      } else {
        if (z == parent->left) {
          z = parent;
          rotate_right(root, z);
        }
        parent->color = BLACK;
        grand->color = RED;
        rotate_left(root, grand);
      }
    }
  }
  (*root)->color = BLACK;
}

void rb_insert(RBNode **root, int key) {
  RBNode *z = new_node(key);
  if (z == NULL) {
    return;
  }

  RBNode *y = NULL;
  RBNode *x = *root;
  while (x != NULL) {
    y = x;
    if (key < x->key) {
      x = x->left;
    } else if (key > x->key) {
      x = x->right;
    } else {
      free(z); /* 不插入重复关键字 */
      return;
    }
  }

  z->parent = y;
  if (y == NULL) {
    *root = z;
  } else if (key < y->key) {
    y->left = z;
  } else {
    y->right = z;
  }

  insert_fixup(root, z);
}

void rb_inorder(const RBNode *root) {
  if (root == NULL) {
    return;
  }
  rb_inorder(root->left);
  printf("%d(%s) ", root->key, root->color == RED ? "红" : "黑");
  rb_inorder(root->right);
}

/* 返回黑高；违反红黑性质时返回 -1 */
static int check_rb(const RBNode *node) {
  if (node == NULL) {
    return 1;
  }
  if (node->color == RED &&
      (color_of(node->left) == RED || color_of(node->right) == RED)) {
    return -1;
  }
  int left = check_rb(node->left);
  int right = check_rb(node->right);
  if (left < 0 || right < 0 || left != right) {
    return -1;
  }
  return left + (node->color == BLACK ? 1 : 0);
}

int rb_is_valid(const RBNode *root) {
  if (root == NULL) {
    return 1;
  }
  if (root->color != BLACK) {
    return 0;
  }
  return check_rb(root) > 0;
}

void rb_free(RBNode *root) {
  if (root == NULL) {
    return;
  }
  rb_free(root->left);
  rb_free(root->right);
  free(root);
}

int main(void) {
  RBNode *root = NULL;
  int values[] = {10, 20, 30, 15, 25, 5, 1, 35, 40};
  for (int i = 0; i < (int)(sizeof(values) / sizeof(values[0])); ++i) {
    rb_insert(&root, values[i]);
  }

  printf("红黑树中序：");
  rb_inorder(root);
  printf("\n根结点：%d (%s)\n", root->key, root->color == BLACK ? "黑" : "红");
  printf("红黑性质检查：%s\n", rb_is_valid(root) ? "通过" : "失败");

  rb_free(root);
  return 0;
}
