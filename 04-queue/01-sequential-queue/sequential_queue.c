/*
 * 普通顺序队列（存在“假溢出”问题）
 *
 * front 指向队头元素，rear 指向队尾元素的下一个位置。
 * 出队时 front 后移，前面的空间不会复用；当 rear 到达数组末尾时，
 * 即使前面还有空位，也不能再入队，这就是假溢出。
 * 解决方式见 02-circular-queue。
 */
#include <stdio.h>

#define QUEUE_SIZE 6

typedef struct {
  int data[QUEUE_SIZE];
  int front;
  int rear;
} SeqQueue;

void queue_init(SeqQueue *q) {
  q->front = 0;
  q->rear = 0;
}

int queue_empty(const SeqQueue *q) { return q->front == q->rear; }
int queue_full(const SeqQueue *q) { return q->rear == QUEUE_SIZE; }

int queue_push(SeqQueue *q, int value) {
  if (queue_full(q)) {
    return 0;
  }
  q->data[q->rear++] = value;
  return 1;
}

int queue_pop(SeqQueue *q, int *out_value) {
  if (queue_empty(q)) {
    return 0;
  }
  *out_value = q->data[q->front++];
  return 1;
}

void queue_print(const SeqQueue *q) {
  printf("front=%d rear=%d: ", q->front, q->rear);
  for (int i = q->front; i < q->rear; ++i) {
    printf("%d ", q->data[i]);
  }
  printf("\n");
}

int main(void) {
  SeqQueue q;
  queue_init(&q);

  for (int i = 1; i <= 4; ++i) {
    queue_push(&q, i * 10);
  }
  printf("入队 10..40：");
  queue_print(&q);

  int value;
  queue_pop(&q, &value);
  queue_pop(&q, &value);
  printf("出队两次（%d, %d）：", 10, 20);
  queue_print(&q);

  /* 再入队两个，rear 到达 6，触发“满”的判断 */
  queue_push(&q, 50);
  queue_push(&q, 60);
  printf("再入队 50、60：");
  queue_print(&q);

  printf("此时 front=%d，前面已有 2 个空位，但 rear=%d 无法再入队（假溢出）\n",
         q.front, q.rear);
  return 0;
}
