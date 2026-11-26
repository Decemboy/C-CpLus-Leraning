/*
 * 双端队列（Deque，double-ended queue）
 *
 * 用循环数组实现，两端都可以入队和出队：
 *   push_front / push_back
 *   pop_front  / pop_back
 */
#include <stdio.h>

#define CAPACITY 8

typedef struct {
  int data[CAPACITY];
  int front;
  int count;
} Deque;

void deque_init(Deque *d) {
  d->front = 0;
  d->count = 0;
}

int deque_empty(const Deque *d) { return d->count == 0; }
int deque_full(const Deque *d) { return d->count == CAPACITY; }

static int back_index(const Deque *d) {
  return (d->front + d->count - 1 + CAPACITY) % CAPACITY;
}

int deque_push_back(Deque *d, int value) {
  if (deque_full(d)) {
    return 0;
  }
  d->data[(d->front + d->count) % CAPACITY] = value;
  d->count++;
  return 1;
}

int deque_push_front(Deque *d, int value) {
  if (deque_full(d)) {
    return 0;
  }
  d->front = (d->front - 1 + CAPACITY) % CAPACITY;
  d->data[d->front] = value;
  d->count++;
  return 1;
}

int deque_pop_front(Deque *d, int *out_value) {
  if (deque_empty(d)) {
    return 0;
  }
  *out_value = d->data[d->front];
  d->front = (d->front + 1) % CAPACITY;
  d->count--;
  return 1;
}

int deque_pop_back(Deque *d, int *out_value) {
  if (deque_empty(d)) {
    return 0;
  }
  *out_value = d->data[back_index(d)];
  d->count--;
  return 1;
}

void deque_print(const Deque *d) {
  printf("front=%d count=%d: ", d->front, d->count);
  for (int i = 0; i < d->count; ++i) {
    printf("%d ", d->data[(d->front + i) % CAPACITY]);
  }
  printf("\n");
}

int main(void) {
  Deque d;
  deque_init(&d);

  deque_push_back(&d, 10);
  deque_push_back(&d, 20);
  deque_push_front(&d, 5);
  deque_push_front(&d, 1);
  printf("两端入队后：");
  deque_print(&d);

  int value;
  deque_pop_front(&d, &value);
  printf("pop_front = %d：", value);
  deque_print(&d);

  deque_pop_back(&d, &value);
  printf("pop_back  = %d：", value);
  deque_print(&d);

  deque_push_back(&d, 30);
  deque_push_front(&d, 0);
  printf("再两端入队：");
  deque_print(&d);

  return 0;
}
