/*
 * 栈的应用：递归调用栈与回溯
 *
 * 1. factorial：展示递归的“递推—回归”过程
 * 2. hanoi：经典递归，移动 n 个盘子
 * 3. N 皇后：回溯法，4 皇后求所有解并打印第一组解
 */
#include <stdio.h>

long long factorial(int n) {
  if (n <= 1) {
    return 1;
  }
  return (long long)n * factorial(n - 1);
}

void hanoi(int n, char from, char to, char via) {
  if (n == 0) {
    return;
  }
  hanoi(n - 1, from, via, to);
  printf("  移动盘子 %d：%c -> %c\n", n, from, to);
  hanoi(n - 1, via, to, from);
}

#define N 4

static int queens[N]; /* queens[row] = col */
static int solution_count = 0;
static int first_solution[N];

static int conflict(int row, int col) {
  for (int r = 0; r < row; ++r) {
    int c = queens[r];
    if (c == col || (r - row == c - col) || (r - row == col - c)) {
      return 1;
    }
  }
  return 0;
}

static void print_board(const int *board) {
  for (int r = 0; r < N; ++r) {
    for (int c = 0; c < N; ++c) {
      printf(board[r] == c ? " Q " : " . ");
    }
    printf("\n");
  }
}

static void solve_queens(int row) {
  if (row == N) {
    solution_count++;
    if (solution_count == 1) {
      for (int r = 0; r < N; ++r) {
        first_solution[r] = queens[r];
      }
    }
    return;
  }
  for (int col = 0; col < N; ++col) {
    if (!conflict(row, col)) {
      queens[row] = col;
      solve_queens(row + 1);
      queens[row] = -1; /* 回溯：撤销选择 */
    }
  }
}

int main(void) {
  printf("5! = %lld\n\n", factorial(5));

  printf("3 层汉诺塔：\n");
  hanoi(3, 'A', 'C', 'B');

  printf("\n%d 皇后：\n", N);
  for (int i = 0; i < N; ++i) {
    queens[i] = -1;
  }
  solve_queens(0);
  printf("解的个数：%d\n", solution_count);
  printf("第一组解：\n");
  print_board(first_solution);

  return 0;
}
