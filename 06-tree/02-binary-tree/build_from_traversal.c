/*
 * 由遍历序列还原二叉树
 *
 * 1. 前序 + 中序：前序第一个是根，在中序中把左右子树分开。
 * 2. 后序 + 中序：后序最后一个是根，在中序中把左右子树分开。
 *
 * 注意：前序 + 后序不能唯一确定一棵二叉树。
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

static int find_index(const char *inorder, int start, int end, char target) {
  for (int i = start; i <= end; ++i) {
    if (inorder[i] == target) {
      return i;
    }
  }
  return -1;
}

/* pre[pre_start..pre_end] 与 in[in_start..in_end] 构造二叉树 */
TreeNode *build_pre_in(const char *pre, int pre_start, int pre_end,
                       const char *in, int in_start, int in_end) {
  if (pre_start > pre_end || in_start > in_end) {
    return NULL;
  }
  char root_data = pre[pre_start];
  TreeNode *root = new_node(root_data);
  int root_index = find_index(in, in_start, in_end, root_data);
  if (root_index == -1) {
    free(root);
    return NULL;
  }
  int left_size = root_index - in_start;
  root->left = build_pre_in(pre, pre_start + 1, pre_start + left_size, in,
                            in_start, root_index - 1);
  root->right = build_pre_in(pre, pre_start + left_size + 1, pre_end, in,
                             root_index + 1, in_end);
  return root;
}

TreeNode *build_post_in(const char *post, int post_start, int post_end,
                        const char *in, int in_start, int in_end) {
  if (post_start > post_end || in_start > in_end) {
    return NULL;
  }
  char root_data = post[post_end];
  TreeNode *root = new_node(root_data);
  int root_index = find_index(in, in_start, in_end, root_data);
  if (root_index == -1) {
    free(root);
    return NULL;
  }
  int left_size = root_index - in_start;
  root->left = build_post_in(post, post_start, post_start + left_size - 1, in,
                             in_start, root_index - 1);
  root->right = build_post_in(post, post_start + left_size, post_end - 1, in,
                              root_index + 1, in_end);
  return root;
}

void preorder(const TreeNode *root) {
  if (root == NULL) {
    return;
  }
  printf("%c ", root->data);
  preorder(root->left);
  preorder(root->right);
}

void inorder(const TreeNode *root) {
  if (root == NULL) {
    return;
  }
  inorder(root->left);
  printf("%c ", root->data);
  inorder(root->right);
}

void postorder(const TreeNode *root) {
  if (root == NULL) {
    return;
  }
  postorder(root->left);
  postorder(root->right);
  printf("%c ", root->data);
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
  const char *pre = "ABDECF";
  const char *in = "DBEAFC";
  const char *post = "DEBFCA";

  TreeNode *t1 = build_pre_in(pre, 0, (int)strlen(pre) - 1, in, 0,
                              (int)strlen(in) - 1);
  printf("前序 + 中序还原：\n");
  printf("  前序：");
  preorder(t1);
  printf("\n  中序：");
  inorder(t1);
  printf("\n");

  TreeNode *t2 = build_post_in(post, 0, (int)strlen(post) - 1, in, 0,
                               (int)strlen(in) - 1);
  printf("\n后序 + 中序还原：\n");
  printf("  后序：");
  postorder(t2);
  printf("\n  中序：");
  inorder(t2);
  printf("\n");

  free_tree(t1);
  free_tree(t2);
  return 0;
}
