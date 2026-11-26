/*
 * 哈希查找：开放定址法 —— 详细版
 * ------------------------------------------------------------
 * 哈希函数：h(key) = key % M（除留余数法）。
 *
 * 冲突处理：
 *   线性探测：h, h+1, h+2, ...（容易产生“堆积”）
 *   二次探测：h, h+1^2, h+2^2, ...（减少堆积，但不保证覆盖全表）
 *
 * 删除：
 *   开放定址法不能直接把位置置空，否则会截断后面的探测链。
 *   正确做法是设置“墓碑”（DELETED），查找时遇到墓碑继续往后找，
 *   插入时可以复用墓碑位置。
 *
 * 装填因子 α = 已存元素数 / 表长。
 *   α 越大，冲突越多，平均查找长度越长。
 *   一般建议 α 控制在 0.7 以下。
 *
 * 易错点：
 *   - 删除置空导致后续元素查不到
 *   - 查找时遇到 EMPTY 才能停止
 *   - 插入时要先判断 key 是否已存在
 *   - 表满时不能再插入
 */

#include <stdio.h>

#define M 13

typedef enum {
  SLOT_EMPTY = 0,
  SLOT_USED = 1,
  SLOT_DELETED = 2
} SlotState;

typedef struct {
  int key;
  SlotState state;
} Entry;

typedef struct {
  Entry table[M];
  int count; /* 有效元素个数，不包括墓碑 */
} HashTable;

/* ------------------------- 初始化与哈希函数 ------------------------- */

void hash_init(HashTable *h) {
  for (int i = 0; i < M; ++i) {
    h->table[i].key = 0;
    h->table[i].state = SLOT_EMPTY;
  }
  h->count = 0;
}

int hash_func(int key) { return ((key % M) + M) % M; }

double hash_load_factor(const HashTable *h) {
  return (double)h->count / M;
}

/* ------------------------- 线性探测 ------------------------- */

/*
 * 返回值：
 *   1 插入成功
 *   2 key 已存在
 *   0 表满，插入失败
 */
int hash_insert_linear(HashTable *h, int key) {
  if (h == NULL || h->count >= M) {
    return 0;
  }
  int start = hash_func(key);
  for (int i = 0; i < M; ++i) {
    int pos = (start + i) % M;
    if (h->table[pos].state == SLOT_USED && h->table[pos].key == key) {
      return 2; /* 不重复插入 */
    }
    if (h->table[pos].state != SLOT_USED) {
      h->table[pos].key = key;
      h->table[pos].state = SLOT_USED;
      h->count++;
      return 1;
    }
  }
  return 0;
}

/* 查找 key，返回下标；找不到返回 -1。comparisons 记录比较次数 */
int hash_search_linear(const HashTable *h, int key, int *comparisons) {
  if (h == NULL || comparisons == NULL) {
    return -1;
  }
  int start = hash_func(key);
  *comparisons = 0;
  for (int i = 0; i < M; ++i) {
    int pos = (start + i) % M;
    if (h->table[pos].state == SLOT_EMPTY) {
      return -1; /* 遇到真正的空位，说明后面没有 key */
    }
    if (h->table[pos].state == SLOT_DELETED) {
      continue; /* 墓碑：继续往后找 */
    }
    (*comparisons)++;
    if (h->table[pos].key == key) {
      return pos;
    }
  }
  return -1;
}

/* 删除 key：找到后打墓碑，不能直接置 EMPTY */
int hash_delete_linear(HashTable *h, int key) {
  int comparisons = 0;
  int pos = hash_search_linear(h, key, &comparisons);
  if (pos < 0) {
    return 0;
  }
  h->table[pos].state = SLOT_DELETED;
  h->count--;
  return 1;
}

/* ------------------------- 二次探测 ------------------------- */

/*
 * 二次探测：pos = (start + i*i) % M。
 * 优点：减少连续堆积；缺点：不一定能遍历所有位置。
 * 本演示只做插入/查找，不做删除（删除会让探测链更复杂）。
 */
int hash_insert_quadratic(HashTable *h, int key) {
  if (h == NULL || h->count >= M) {
    return 0;
  }
  int start = hash_func(key);
  for (int i = 0; i < M; ++i) {
    int pos = (start + i * i) % M;
    if (h->table[pos].state == SLOT_USED && h->table[pos].key == key) {
      return 2;
    }
    if (h->table[pos].state != SLOT_USED) {
      h->table[pos].key = key;
      h->table[pos].state = SLOT_USED;
      h->count++;
      return 1;
    }
  }
  return 0;
}

int hash_search_quadratic(const HashTable *h, int key, int *comparisons) {
  if (h == NULL || comparisons == NULL) {
    return -1;
  }
  int start = hash_func(key);
  *comparisons = 0;
  for (int i = 0; i < M; ++i) {
    int pos = (start + i * i) % M;
    if (h->table[pos].state == SLOT_EMPTY) {
      return -1;
    }
    if (h->table[pos].state == SLOT_DELETED) {
      continue;
    }
    (*comparisons)++;
    if (h->table[pos].key == key) {
      return pos;
    }
  }
  return -1;
}

/* ------------------------- 打印 ------------------------- */

void hash_print(const HashTable *h, const char *name) {
  printf("%s（count=%d，装填因子 %.2f）：\n", name, h->count,
         hash_load_factor(h));
  for (int i = 0; i < M; ++i) {
    printf("  [%2d] ", i);
    if (h->table[i].state == SLOT_USED) {
      printf("%d\n", h->table[i].key);
    } else if (h->table[i].state == SLOT_DELETED) {
      printf("<已删除>\n");
    } else {
      printf("空\n");
    }
  }
}

/* ------------------------- 测试 ------------------------- */

int main(void) {
  int keys[] = {23, 34, 45, 56, 67, 78, 89, 90};
  int n = (int)(sizeof(keys) / sizeof(keys[0]));

  printf("=== 1. 线性探测：插入 ===\n");
  HashTable linear;
  hash_init(&linear);
  for (int i = 0; i < n; ++i) {
    int result = hash_insert_linear(&linear, keys[i]);
    printf("insert %d：%s\n", keys[i],
           result == 1 ? "成功" : (result == 2 ? "已存在" : "表满"));
  }
  hash_print(&linear, "线性探测表");

  printf("\n=== 2. 查找 ===\n");
  int comparisons = 0;
  int pos = hash_search_linear(&linear, 78, &comparisons);
  printf("查找 78：位置=%d，比较=%d 次\n", pos, comparisons);
  pos = hash_search_linear(&linear, 99, &comparisons);
  printf("查找 99：位置=%d，比较=%d 次\n", pos, comparisons);

  printf("\n=== 3. 删除与墓碑 ===\n");
  printf("删除 56：%s\n", hash_delete_linear(&linear, 56) ? "成功" : "未找到");
  hash_print(&linear, "删除 56 后");
  pos = hash_search_linear(&linear, 78, &comparisons);
  printf("删除 56 后查找 78：位置=%d，比较=%d 次（墓碑没有截断探测链）\n",
         pos, comparisons);
  printf("再查 56：位置=%d\n", hash_search_linear(&linear, 56, &comparisons));

  printf("\n=== 4. 复用墓碑位置 ===\n");
  int result = hash_insert_linear(&linear, 100);
  printf("插入 100：%s\n", result == 1 ? "成功（复用了墓碑）" : "失败");
  hash_print(&linear, "插入 100 后");

  printf("\n=== 5. 二次探测 ===\n");
  HashTable quadratic;
  hash_init(&quadratic);
  for (int i = 0; i < n; ++i) {
    int result = hash_insert_quadratic(&quadratic, keys[i]);
    printf("insert %d：%s\n", keys[i],
           result == 1 ? "成功" :
           (result == 2 ? "已存在" : "失败（探测序列没有空位）"));
  }
  hash_print(&quadratic, "二次探测表");
  pos = hash_search_quadratic(&quadratic, 78, &comparisons);
  printf("查找 78：位置=%d，比较=%d 次\n", pos, comparisons);

  printf("\n=== 6. 装填因子 ===\n");
  printf("线性表 α=%.2f，二次表 α=%.2f\n", hash_load_factor(&linear),
         hash_load_factor(&quadratic));

  return 0;
}
