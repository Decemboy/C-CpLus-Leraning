/*
 * 分块查找（索引顺序查找）
 *
 * 把有序表分成若干块，块内可以无序，但块间必须有序：
 *   第 i 块的最大关键字 < 第 i+1 块的最小关键字。
 *
 * 先查索引表（顺序或折半），确定关键字所在块，再在块内顺序查找。
 * 平均查找长度 = 索引查找 ASL + 块内查找 ASL。
 */
#include <stdio.h>

#define N 12
#define BLOCK_SIZE 3
#define BLOCK_COUNT (N / BLOCK_SIZE)

typedef struct {
  int max_key;
  int start;
  int length;
} Block;

void build_index(const int *a, Block *blocks) {
  for (int b = 0; b < BLOCK_COUNT; ++b) {
    blocks[b].start = b * BLOCK_SIZE;
    blocks[b].length = BLOCK_SIZE;
    int max_key = a[blocks[b].start];
    for (int i = 1; i < BLOCK_SIZE; ++i) {
      int value = a[blocks[b].start + i];
      if (value > max_key) {
        max_key = value;
      }
    }
    blocks[b].max_key = max_key;
  }
}

int block_search(const int *a, const Block *blocks, int key, int *comparisons) {
  *comparisons = 0;
  int b = 0;
  while (b < BLOCK_COUNT) {
    (*comparisons)++;
    if (key <= blocks[b].max_key) {
      break;
    }
    b++;
  }
  if (b == BLOCK_COUNT) {
    return -1;
  }

  for (int i = 0; i < blocks[b].length; ++i) {
    (*comparisons)++;
    if (a[blocks[b].start + i] == key) {
      return blocks[b].start + i;
    }
  }
  return -1;
}

int main(void) {
  /* 块间有序：每块的最大值递增；块内可以无序 */
  int a[N] = {8, 3, 5, 14, 10, 12, 20, 16, 18, 30, 25, 28};
  Block blocks[BLOCK_COUNT];
  build_index(a, blocks);

  printf("索引表：\n");
  for (int b = 0; b < BLOCK_COUNT; ++b) {
    printf("  块%d max=%d start=%d len=%d\n", b, blocks[b].max_key,
           blocks[b].start, blocks[b].length);
  }

  int comparisons;
  int index = block_search(a, blocks, 18, &comparisons);
  printf("\n查找 18：下标 %d，比较 %d 次\n", index, comparisons);

  index = block_search(a, blocks, 26, &comparisons);
  printf("查找 26：下标 %d（-1 表示未找到），比较 %d 次\n", index,
         comparisons);

  return 0;
}
