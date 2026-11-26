/*
 * 队列的应用：BFS 求网格最短路
 *
 * 0 表示可走，1 表示墙。从左上角 (0,0) 到右下角 (4,4)，
 * 用队列保证“先访问到的路径最短”，并用 prev 数组记录路径。
 */
#include <stdio.h>

#define ROWS 5
#define COLS 5

typedef struct {
  int r;
  int c;
} Point;

typedef struct {
  Point data[ROWS * COLS];
  int front;
  int rear;
} PointQueue;

void queue_init(PointQueue *q) {
  q->front = q->rear = 0;
}

int queue_empty(const PointQueue *q) { return q->front == q->rear; }

int queue_push(PointQueue *q, Point p) {
  if (q->rear >= ROWS * COLS) {
    return 0;
  }
  q->data[q->rear++] = p;
  return 1;
}

int queue_pop(PointQueue *q, Point *out) {
  if (queue_empty(q)) {
    return 0;
  }
  *out = q->data[q->front++];
  return 1;
}

int main(void) {
  int grid[ROWS][COLS] = {
      {0, 0, 0, 0, 0},
      {0, 1, 0, 1, 0},
      {0, 0, 0, 1, 0},
      {1, 1, 0, 0, 0},
      {0, 0, 0, 1, 0},
  };

  int dist[ROWS][COLS];
  int prev[ROWS][COLS];
  for (int r = 0; r < ROWS; ++r) {
    for (int c = 0; c < COLS; ++c) {
      dist[r][c] = -1;
      prev[r][c] = -2;
    }
  }

  PointQueue q;
  queue_init(&q);
  dist[0][0] = 0;
  prev[0][0] = -1;
  queue_push(&q, (Point){0, 0});

  const int dr[4] = {-1, 1, 0, 0};
  const int dc[4] = {0, 0, -1, 1};

  while (!queue_empty(&q)) {
    Point cur;
    queue_pop(&q, &cur);

    if (cur.r == ROWS - 1 && cur.c == COLS - 1) {
      break;
    }

    for (int k = 0; k < 4; ++k) {
      int nr = cur.r + dr[k];
      int nc = cur.c + dc[k];
      if (nr < 0 || nr >= ROWS || nc < 0 || nc >= COLS) {
        continue;
      }
      if (grid[nr][nc] == 1 || dist[nr][nc] != -1) {
        continue;
      }
      dist[nr][nc] = dist[cur.r][cur.c] + 1;
      prev[nr][nc] = cur.r * COLS + cur.c;
      queue_push(&q, (Point){nr, nc});
    }
  }

  if (dist[ROWS - 1][COLS - 1] == -1) {
    printf("无法到达终点\n");
    return 0;
  }

  printf("最短距离：%d\n", dist[ROWS - 1][COLS - 1]);

  /* 从终点沿 prev 回溯，再倒序输出 */
  Point path[ROWS * COLS];
  int count = 0;
  int r = ROWS - 1, c = COLS - 1;
  while (r != -1 && c != -1) {
    path[count++] = (Point){r, c};
    int p = prev[r][c];
    if (p == -1) {
      break;
    }
    r = p / COLS;
    c = p % COLS;
  }

  printf("路径（终点到起点）：");
  for (int i = 0; i < count; ++i) {
    printf("(%d,%d)", path[i].r, path[i].c);
    if (i + 1 < count) {
      printf(" <- ");
    }
  }
  printf("\n");

  return 0;
}
