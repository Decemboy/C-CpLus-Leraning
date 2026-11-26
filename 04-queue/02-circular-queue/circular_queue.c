/*
 * 循环队列
 *
 * 用 front、rear 在数组中循环移动，解决普通顺序队列的假溢出。
 * 这里用 count 记录元素个数，因此数组容量可以全部用完：
 *   空：count == 0
 *   满：count == capacity
 */
#include <stdio.h>

#define CAPACITY 6

typedef struct {
  int data[CAPACITY];
  int front;
  int rear;
  int count;
} CircularQueue;

void queue_init(CircularQueue *q) {
  q->front = 0;
  q->rear = 0;
  q->count = 0;
}

int queue_empty(const CircularQueue *q) { return q->count == 0; }
int queue_full(const CircularQueue *q) { return q->count == CAPACITY; }

int queue_push(CircularQueue *q, int value) {
  if (queue_full(q)) {
    return 0;
  }
  q->data[q->rear] = value;
  q->rear = (q->rear + 1) % CAPACITY;
  q->count++;
  return 1;
}

int queue_pop(CircularQueue *q, int *out_value) {
  if (queue_empty(q)) {
    return 0;
  }
  *out_value = q->data[q->front];
  q->front = (q->front + 1) % CAPACITY;
  q->count--;
  return 1;
}

void queue_print(const CircularQueue *q) {
  printf("front=%d rear=%d count=%d: ", q->front, q->rear, q->count);
  for (int i = 0; i < q->count; ++i) {
    printf("%d ", q->data[(q->front + i) % CAPACITY]);
  }
  printf("\n");
}

int main(void) {
  CircularQueue q;
  queue_init(&q);

  for (int i = 1; i <= 5; ++i) {
    queue_push(&q, i * 10);
  }
  printf("入队 10..50：");
  queue_print(&q);

  int value;
  queue_pop(&q, &value);
  queue_pop(&q, &value);
  printf("出队两次（%d, %d）：", 10, 20);
  queue_print(&q);

  queue_push(&q, 60);
  queue_push(&q, 70);
  printf("再入队 60、70（rear 绕回数组头部）：");
  queue_print(&q);

  queue_push(&q, 80);
  printf("再入队 80：%s\n", queue_full(&q) ? "失败，队列已满" : "成功");
  queue_print(&q);

  return 0;
}
