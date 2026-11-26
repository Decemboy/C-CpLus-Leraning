/*
 * 循环队列 —— 完整操作版
 * ------------------------------------------------------------
 * 用 front、rear 在数组中循环移动，解决普通顺序队列的“假溢出”。
 *
 * 这里用 count 记录元素个数：
 *   空：count == 0
 *   满：count == capacity
 *
 * 下标移动公式：
 *   rear  = (rear  + 1) % capacity   // 入队后
 *   front = (front + 1) % capacity   // 出队后
 *
 * 如果不使用 count，也可以故意浪费一个空位：
 *   空：front == rear
 *   满：(rear + 1) % capacity == front
 * 本文件使用 count，容量可以全部利用。
 */

#include <stdio.h>

#define CQUEUE_CAPACITY 8

typedef struct {
  int data[CQUEUE_CAPACITY];
  int front; /* 队头下标 */
  int rear;  /* 队尾下一个空位下标 */
  int count;
} CircularQueue;

/* ------------------------- 初始化与状态 ------------------------- */

void cq_init(CircularQueue *queue) {
  if (queue != NULL) {
    queue->front = 0;
    queue->rear = 0;
    queue->count = 0;
  }
}

int cq_empty(const CircularQueue *queue) {
  return queue == NULL || queue->count == 0;
}

int cq_full(const CircularQueue *queue) {
  return queue != NULL && queue->count == CQUEUE_CAPACITY;
}

int cq_size(const CircularQueue *queue) { return queue == NULL ? 0 : queue->count; }

void cq_clear(CircularQueue *queue) {
  if (queue != NULL) {
    queue->front = 0;
    queue->rear = 0;
    queue->count = 0;
  }
}

/* ------------------------- 入队 / 出队 ------------------------- */

int cq_enqueue(CircularQueue *queue, int value) {
  if (queue == NULL || cq_full(queue)) {
    return 0;
  }
  queue->data[queue->rear] = value;
  queue->rear = (queue->rear + 1) % CQUEUE_CAPACITY;
  queue->count++;
  return 1;
}

int cq_dequeue(CircularQueue *queue, int *out_value) {
  if (queue == NULL || cq_empty(queue)) {
    return 0;
  }
  if (out_value != NULL) {
    *out_value = queue->data[queue->front];
  }
  queue->front = (queue->front + 1) % CQUEUE_CAPACITY;
  queue->count--;
  return 1;
}

int cq_peek(const CircularQueue *queue, int *out_value) {
  if (queue == NULL || cq_empty(queue) || out_value == NULL) {
    return 0;
  }
  *out_value = queue->data[queue->front];
  return 1;
}

/* ------------------------- 打印 ------------------------- */

void cq_print(const CircularQueue *queue, const char *name) {
  printf("%s：size=%d，front=%d，rear=%d\n", name, cq_size(queue),
         queue == NULL ? 0 : queue->front, queue == NULL ? 0 : queue->rear);
  printf("  逻辑队列：");
  if (queue != NULL) {
    int index = queue->front;
    for (int i = 0; i < queue->count; ++i) {
      printf("%d%s", queue->data[index],
             i + 1 == queue->count ? "" : " -> ");
      index = (index + 1) % CQUEUE_CAPACITY;
    }
  }
  printf("\n");
}

/* ------------------------- 测试 ------------------------- */

int main(void) {
  CircularQueue queue;
  cq_init(&queue);

  printf("=== 1. 入队 ===\n");
  for (int i = 1; i <= 6; ++i) {
    cq_enqueue(&queue, i * 10);
  }
  cq_print(&queue, "入队 10..60");

  printf("\n=== 2. 出队 3 次，front 后移 ===\n");
  int value;
  for (int i = 0; i < 3; ++i) {
    cq_dequeue(&queue, &value);
    printf("出队 = %d\n", value);
  }
  cq_print(&queue, "出队 3 次后");

  printf("\n=== 3. 继续入队，rear 绕回数组开头 ===\n");
  for (int i = 0; i < 5; ++i) {
    int new_value = 70 + i * 10;
    printf("入队 %d：%s\n", new_value,
           cq_enqueue(&queue, new_value) ? "成功" : "失败");
  }
  cq_print(&queue, "再入队 5 个后");

  printf("\n=== 4. 队满边界 ===\n");
  printf("当前 size=%d，capacity=%d\n", cq_size(&queue), CQUEUE_CAPACITY);
  printf("入队 999：%s\n", cq_enqueue(&queue, 999) ? "成功" : "失败（队满）");

  printf("\n=== 5. 全部出队 ===\n");
  while (!cq_empty(&queue)) {
    cq_dequeue(&queue, &value);
    printf("%d ", value);
  }
  printf("\n清空后空队：%s\n", cq_empty(&queue) ? "是" : "否");

  return 0;
}
