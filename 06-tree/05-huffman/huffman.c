/*
 * 哈夫曼树与哈夫曼编码
 *
 * 1. 用最小堆维护权值，每次取两个最小结点合并，直到只剩一个根。
 * 2. 带权路径长度 WPL = 所有叶子权值 * 叶子深度 之和。
 * 3. 从根到叶子的路径：左分支记 0，右分支记 1，得到哈夫曼编码。
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct HNode {
  int weight;
  char ch; /* 叶子保存字符，内部结点为 '\0' */
  struct HNode *left;
  struct HNode *right;
} HNode;

typedef struct {
  HNode *items[64];
  int size;
} MinHeap;

static void swap(HNode **a, HNode **b) {
  HNode *t = *a;
  *a = *b;
  *b = t;
}

static void heap_push(MinHeap *heap, HNode *node) {
  int i = heap->size++;
  heap->items[i] = node;
  while (i > 0) {
    int parent = (i - 1) / 2;
    if (heap->items[parent]->weight <= heap->items[i]->weight) {
      break;
    }
    swap(&heap->items[parent], &heap->items[i]);
    i = parent;
  }
}

static HNode *heap_pop(MinHeap *heap) {
  if (heap->size == 0) {
    return NULL;
  }
  HNode *result = heap->items[0];
  heap->items[0] = heap->items[--heap->size];
  int i = 0;
  while (1) {
    int left = i * 2 + 1;
    int right = left + 1;
    int smallest = i;
    if (left < heap->size &&
        heap->items[left]->weight < heap->items[smallest]->weight) {
      smallest = left;
    }
    if (right < heap->size &&
        heap->items[right]->weight < heap->items[smallest]->weight) {
      smallest = right;
    }
    if (smallest == i) {
      break;
    }
    swap(&heap->items[i], &heap->items[smallest]);
    i = smallest;
  }
  return result;
}

static HNode *new_node(int weight, char ch) {
  HNode *node = (HNode *)malloc(sizeof(HNode));
  if (node != NULL) {
    node->weight = weight;
    node->ch = ch;
    node->left = node->right = NULL;
  }
  return node;
}

HNode *build_huffman(const int *weights, const char *chars, int n) {
  MinHeap heap;
  heap.size = 0;
  for (int i = 0; i < n; ++i) {
    heap_push(&heap, new_node(weights[i], chars[i]));
  }

  while (heap.size > 1) {
    HNode *a = heap_pop(&heap);
    HNode *b = heap_pop(&heap);
    HNode *parent = new_node(a->weight + b->weight, '\0');
    parent->left = a;
    parent->right = b;
    heap_push(&heap, parent);
  }
  return heap_pop(&heap);
}

/* WPL：叶子权值 * 深度 */
int huffman_wpl(const HNode *root, int depth) {
  if (root == NULL) {
    return 0;
  }
  if (root->left == NULL && root->right == NULL) {
    return root->weight * depth;
  }
  return huffman_wpl(root->left, depth + 1) +
         huffman_wpl(root->right, depth + 1);
}

/* 递归输出每个叶子的编码 */
void huffman_codes(const HNode *root, char *code, int depth) {
  if (root == NULL) {
    return;
  }
  if (root->left == NULL && root->right == NULL) {
    code[depth] = '\0';
    printf("  '%c' 权重=%d 编码=%s\n", root->ch, root->weight,
           depth == 0 ? "(空)" : code);
    return;
  }
  if (root->left != NULL) {
    code[depth] = '0';
    huffman_codes(root->left, code, depth + 1);
  }
  if (root->right != NULL) {
    code[depth] = '1';
    huffman_codes(root->right, code, depth + 1);
  }
}

void free_huffman(HNode *root) {
  if (root == NULL) {
    return;
  }
  free_huffman(root->left);
  free_huffman(root->right);
  free(root);
}

int main(void) {
  int weights[] = {5, 9, 12, 13, 16, 45};
  char chars[] = {'A', 'B', 'C', 'D', 'E', 'F'};
  int n = (int)(sizeof(weights) / sizeof(weights[0]));

  HNode *root = build_huffman(weights, chars, n);
  printf("哈夫曼编码：\n");
  char code[64];
  huffman_codes(root, code, 0);
  printf("WPL = %d\n", huffman_wpl(root, 0));

  free_huffman(root);
  return 0;
}
