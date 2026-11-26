/*
 * 优先队列（用大顶堆实现）
 *
 * 普通队列按入队顺序出队；优先队列每次出队当前优先级最高的元素。
 * 这里用大顶堆：父结点 >= 子结点，堆顶就是最大值。
 * 插入和删除堆顶的时间复杂度都是 O(log n)。
 */
#include <stdio.h>

#define CAPACITY 20

typedef struct {
  int data[CAPACITY];
  int size;
} PriorityQueue;

void pq_init(PriorityQueue *q) { q->size = 0; }
int pq_empty(const PriorityQueue *q) { return q->size == 0; }

static void swap(int *a, int *b) {
  int t = *a;
  *a = *b;
  *b = t;
}

/* 上浮：新元素从末尾向上调整 */
static void sift_up(PriorityQueue *q, int index) {
  while (index > 0) {
    int parent = (index - 1) / 2;
    if (q->data[parent] >= q->data[index]) {
      break;
    }
    swap(&q->data[parent], &q->data[index]);
    index = parent;
  }
}

int pq_push(PriorityQueue *q, int value) {
  if (q->size >= CAPACITY) {
    return 0;
  }
  q->data[q->size] = value;
  sift_up(q, q->size);
  q->size++;
  return 1;
}

/* 下沉：堆顶元素向下调整 */
static void sift_down(PriorityQueue *q, int index) {
  while (1) {
    int left = index * 2 + 1;
    int right = left + 1;
    int largest = index;
    if (left < q->size && q->data[left] > q->data[largest]) {
      largest = left;
    }
    if (right < q->size && q->data[right] > q->data[largest]) {
      largest = right;
    }
    if (largest == index) {
      break;
    }
    swap(&q->data[index], &q->data[largest]);
    index = largest;
  }
}

int pq_pop(PriorityQueue *q, int *out_value) {
  if (q->size == 0) {
    return 0;
  }
  *out_value = q->data[0];
  q->data[0] = q->data[q->size - 1];
  q->size--;
  sift_down(q, 0);
  return 1;
}

void pq_print(const PriorityQueue *q) {
  printf("size=%d, heap: ", q->size);
  for (int i = 0; i < q->size; ++i) {
    printf("%d ", q->data[i]);
  }
  printf("\n");
}

int main(void) {
  PriorityQueue q;
  pq_init(&q);

  int values[] = {35, 10, 50, 20, 70, 15, 60};
  for (int i = 0; i < (int)(sizeof(values) / sizeof(values[0])); ++i) {
    pq_push(&q, values[i]);
  }
  printf("插入后：");
  pq_print(&q);

  printf("依次出队（从大到小）：");
  int value;
  while (pq_pop(&q, &value)) {
    printf("%d ", value);
  }
  printf("\n");
  return 0;
}
