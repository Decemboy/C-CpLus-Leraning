/*
 * 普通顺序队列（会产生“假溢出”）—— 完整操作版
 * ------------------------------------------------------------
 * 约定：
 *   front 指向队头元素
 *   rear  指向队尾元素的下一个空位
 *   count 记录当前元素个数
 *
 * 为什么会有假溢出：
 *   出队只让 front 后移，前面的空间没有复用。
 *   当 rear 走到数组末尾时，即使 front 前面还有空位，也不能再入队。
 *
 * 普通队列适合理解 FIFO 和假溢出；实际工程一般用循环队列。
 */

#include <stdio.h>

#define QUEUE_CAPACITY 8

typedef struct {
  int data[QUEUE_CAPACITY];
  int front;
  int rear;
  int count;
} ArrayQueue;

/* ------------------------- 初始化与状态 ------------------------- */

void aq_init(ArrayQueue *queue) {
  if (queue != NULL) {
    queue->front = 0;
    queue->rear = 0;
    queue->count = 0;
  }
}

int aq_empty(const ArrayQueue *queue) {
  return queue == NULL || queue->count == 0;
}

/*
 * 注意：这里的 full 是“rear 到达数组末尾”，不是 count == capacity。
 * 这正是假溢出的来源：数组前面可能还有空位，但 rear 不能再往后走。
 */
int aq_full(const ArrayQueue *queue) {
  return queue != NULL && queue->rear == QUEUE_CAPACITY;
}

int aq_size(const ArrayQueue *queue) { return queue == NULL ? 0 : queue->count; }

void aq_clear(ArrayQueue *queue) {
  if (queue != NULL) {
    queue->front = 0;
    queue->rear = 0;
    queue->count = 0;
  }
}

/* ------------------------- 入队 / 出队 ------------------------- */

int aq_enqueue(ArrayQueue *queue, int value) {
  if (queue == NULL || aq_full(queue)) {
    return 0;
  }
  queue->data[queue->rear++] = value;
  queue->count++;
  return 1;
}

int aq_dequeue(ArrayQueue *queue, int *out_value) {
  if (queue == NULL || aq_empty(queue)) {
    return 0;
  }
  if (out_value != NULL) {
    *out_value = queue->data[queue->front];
  }
  queue->front++;
  queue->count--;
  return 1;
}

int aq_peek(const ArrayQueue *queue, int *out_value) {
  if (queue == NULL || aq_empty(queue) || out_value == NULL) {
    return 0;
  }
  *out_value = queue->data[queue->front];
  return 1;
}

void aq_print(const ArrayQueue *queue, const char *name) {
  printf("%s：size=%d，front=%d，rear=%d\n", name, aq_size(queue),
         queue == NULL ? 0 : queue->front, queue == NULL ? 0 : queue->rear);
  printf("  数组：");
  for (int i = 0; i < QUEUE_CAPACITY; ++i) {
    if (queue != NULL && i >= queue->front && i < queue->rear) {
      printf("[%d]=%d ", i, queue->data[i]);
    } else {
      printf("[%d]=空 ", i);
    }
  }
  printf("\n");
}

/* ------------------------- 测试 ------------------------- */

int main(void) {
  ArrayQueue queue;
  aq_init(&queue);

  printf("=== 1. 入队 ===\n");
  for (int i = 1; i <= 5; ++i) {
    aq_enqueue(&queue, i * 10);
  }
  aq_print(&queue, "入队 10..50");

  printf("\n=== 2. 出队 ===\n");
  int value;
  for (int i = 0; i < 3; ++i) {
    if (aq_dequeue(&queue, &value)) {
      printf("出队 = %d\n", value);
    }
  }
  aq_print(&queue, "出队 3 次后");

  printf("\n=== 3. 继续入队，观察假溢出 ===\n");
  for (int i = 0; i < 3; ++i) {
    printf("入队 %d：%s\n", 60 + i * 10,
           aq_enqueue(&queue, 60 + i * 10) ? "成功" : "失败");
  }
  printf("入队 90：%s\n", aq_enqueue(&queue, 90) ? "成功" : "失败（假溢出）");
  aq_print(&queue, "再入队后");
  printf("当前 size=%d，capacity=%d\n", aq_size(&queue), QUEUE_CAPACITY);
  printf("说明：数组前面还有 %d 个空位，但 rear 已到末尾，无法继续入队。\n",
         queue.front);

  printf("\n=== 4. 清空与边界 ===\n");
  aq_clear(&queue);
  printf("清空后为空：%s\n", aq_empty(&queue) ? "是" : "否");
  printf("空队出队：%s\n", aq_dequeue(&queue, &value) ? "成功" : "失败");
  printf("空队取队头：%s\n", aq_peek(&queue, &value) ? "成功" : "失败");

  return 0;
}
