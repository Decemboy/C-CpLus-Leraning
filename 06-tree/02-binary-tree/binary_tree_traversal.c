/*
 * 二叉树的四种遍历
 *
 * 递归：前序、中序、后序
 * 非递归：前序、中序、后序（显式栈）
 * 层序：队列
 *
 *        A
 *      /   \
 *     B     C
 *    / \   /
 *   D   E F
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

void preorder_recursive(const TreeNode *root) {
  if (root == NULL) {
    return;
  }
  printf("%c ", root->data);
  preorder_recursive(root->left);
  preorder_recursive(root->right);
}

void inorder_recursive(const TreeNode *root) {
  if (root == NULL) {
    return;
  }
  inorder_recursive(root->left);
  printf("%c ", root->data);
  inorder_recursive(root->right);
}

void postorder_recursive(const TreeNode *root) {
  if (root == NULL) {
    return;
  }
  postorder_recursive(root->left);
  postorder_recursive(root->right);
  printf("%c ", root->data);
}

/* 非递归前序：访问后先压右孩子，再压左孩子 */
void preorder_iterative(const TreeNode *root) {
  const TreeNode *stack[32];
  int top = 0;
  if (root != NULL) {
    stack[top++] = root;
  }
  while (top > 0) {
    const TreeNode *cur = stack[--top];
    printf("%c ", cur->data);
    if (cur->right != NULL) {
      stack[top++] = cur->right;
    }
    if (cur->left != NULL) {
      stack[top++] = cur->left;
    }
  }
}

/* 非递归中序：一路向左压栈，弹出访问后再转向右子树 */
void inorder_iterative(const TreeNode *root) {
  const TreeNode *stack[32];
  int top = 0;
  const TreeNode *cur = root;
  while (cur != NULL || top > 0) {
    while (cur != NULL) {
      stack[top++] = cur;
      cur = cur->left;
    }
    cur = stack[--top];
    printf("%c ", cur->data);
    cur = cur->right;
  }
}

/* 非递归后序：记录上一个访问的结点，判断右子树是否已处理 */
void postorder_iterative(const TreeNode *root) {
  const TreeNode *stack[32];
  int top = 0;
  const TreeNode *cur = root;
  const TreeNode *last_visited = NULL;

  while (cur != NULL || top > 0) {
    while (cur != NULL) {
      stack[top++] = cur;
      cur = cur->left;
    }
    const TreeNode *peek = stack[top - 1];
    if (peek->right != NULL && peek->right != last_visited) {
      cur = peek->right;
    } else {
      printf("%c ", peek->data);
      last_visited = peek;
      top--;
    }
  }
}

/* 层序：队列 */
void level_order(const TreeNode *root) {
  const TreeNode *queue[32];
  int front = 0, rear = 0;
  if (root != NULL) {
    queue[rear++] = root;
  }
  while (front < rear) {
    const TreeNode *cur = queue[front++];
    printf("%c ", cur->data);
    if (cur->left != NULL) {
      queue[rear++] = cur->left;
    }
    if (cur->right != NULL) {
      queue[rear++] = cur->right;
    }
  }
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
  TreeNode *root = new_node('A');
  root->left = new_node('B');
  root->right = new_node('C');
  root->left->left = new_node('D');
  root->left->right = new_node('E');
  root->right->left = new_node('F');

  printf("递归前序：");
  preorder_recursive(root);
  printf("\n递归中序：");
  inorder_recursive(root);
  printf("\n递归后序：");
  postorder_recursive(root);

  printf("\n\n非递归前序：");
  preorder_iterative(root);
  printf("\n非递归中序：");
  inorder_iterative(root);
  printf("\n非递归后序：");
  postorder_iterative(root);
  printf("\n层序：");
  level_order(root);
  printf("\n");

  free_tree(root);
  return 0;
}
