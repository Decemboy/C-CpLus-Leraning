/*
 * 队列的应用：简单任务调度（时间片轮转）
 *
 * 每个任务有编号和剩余执行时间。CPU 每次给队首任务一个时间片：
 *   - 没执行完：剩余时间减少后重新入队
 *   - 执行完：输出完成时间
 * 这就是操作系统轮转调度（Round Robin）的简化模型。
 */
#include <stdio.h>

#define QUANTUM 3
#define MAX_TASKS 10

typedef struct {
  int id;
  int remaining;
} Task;

typedef struct {
  Task data[MAX_TASKS * 100];
  int front;
  int rear;
} TaskQueue;

void queue_init(TaskQueue *q) {
  q->front = q->rear = 0;
}

int queue_empty(const TaskQueue *q) { return q->front == q->rear; }

int queue_push(TaskQueue *q, Task t) {
  if (q->rear >= (int)(sizeof(q->data) / sizeof(q->data[0]))) {
    return 0;
  }
  q->data[q->rear++] = t;
  return 1;
}

int queue_pop(TaskQueue *q, Task *out) {
  if (queue_empty(q)) {
    return 0;
  }
  *out = q->data[q->front++];
  return 1;
}

int main(void) {
  Task tasks[] = {
      {1, 7}, {2, 4}, {3, 1}, {4, 5}, {5, 2},
  };
  int n = (int)(sizeof(tasks) / sizeof(tasks[0]));

  TaskQueue q;
  queue_init(&q);
  for (int i = 0; i < n; ++i) {
    queue_push(&q, tasks[i]);
  }

  int time = 0;
  printf("时间片 = %d\n", QUANTUM);
  printf("开始调度：\n");

  while (!queue_empty(&q)) {
    Task cur;
    queue_pop(&q, &cur);

    int run = cur.remaining < QUANTUM ? cur.remaining : QUANTUM;
    time += run;
    cur.remaining -= run;

    printf("  t=%2d  任务%d 运行 %d，剩余 %d\n", time, cur.id, run,
           cur.remaining);

    if (cur.remaining > 0) {
      queue_push(&q, cur);
    } else {
      printf("        任务%d 完成，完成时间 %d\n", cur.id, time);
    }
  }

  return 0;
}
