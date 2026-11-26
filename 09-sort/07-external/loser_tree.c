/*
 * 败者树（Loser Tree）
 *
 * 败者树是多路归并的常用数据结构：
 *   叶子是各个归并段的当前元素；
 *   内部结点记录“败者”（较大的元素），胜者继续向上比较；
 *   ls[0] 最终保存冠军（当前最小元素）。
 *
 * 每次输出冠军后，只需把对应叶子换成该段的下一个元素，
 * 沿一条路径调整，时间复杂度 O(log k)。
 */
#include <stdio.h>

#define K 4
#define INF 1000000

static int runs[K][4] = {
    {1, 9, 17, 25},
    {2, 10, 18, 26},
    {3, 11, 19, 27},
    {4, 12, 20, 28},
};
static int index_[K];
static int b[K];   /* 各归并段当前元素 */
static int ls[K];  /* 败者树内部结点，ls[0] 为冠军 */

static void adjust(int s) {
  int t = (s + K) / 2;
  while (t > 0) {
    if (b[s] > b[ls[t]]) {
      int temp = s;
      s = ls[t];
      ls[t] = temp;
    }
    t /= 2;
  }
  ls[0] = s;
}

static void init_loser_tree(void) {
  for (int i = 0; i < K; ++i) {
    index_[i] = 0;
    b[i] = runs[i][0];
    ls[i] = 0;
  }
  for (int i = K - 1; i >= 0; --i) {
    adjust(i);
  }
}

int main(void) {
  init_loser_tree();

  printf("败者树多路归并结果：");
  while (b[ls[0]] < INF) {
    int winner = ls[0];
    printf("%d ", b[winner]);
    index_[winner]++;
    if (index_[winner] < 4) {
      b[winner] = runs[winner][index_[winner]];
    } else {
      b[winner] = INF;
    }
    adjust(winner);
  }
  printf("\n");
  return 0;
}
