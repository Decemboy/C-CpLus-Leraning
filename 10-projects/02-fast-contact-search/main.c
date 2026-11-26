/*
 * 快速查找通讯录
 * ------------------------------------------------------------
 * 核心数据结构：
 *   - 动态数组保存全部联系人
 *   - 姓名哈希表 + 电话哈希表（链地址法）保存索引
 *
 * 查找复杂度：
 *   - 按姓名精确查找：平均 O(1)
 *   - 按电话精确查找：平均 O(1)
 *   - 前缀/关键字查找：O(n)，作为补充功能
 *
 * 其他功能：
 *   - 添加、删除、修改、列出、保存、加载
 *   - 20,000 条模拟数据下的哈希 vs 顺序查找性能演示
 */

#define _CRT_SECURE_NO_WARNINGS

#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
#include <direct.h>
#define make_dir(path) _mkdir(path)
#else
#include <sys/stat.h>
#define make_dir(path) mkdir(path, 0755)
#endif

#define MAX_NAME 32
#define MAX_PHONE 24
#define MAX_EMAIL 64
#define MAX_GROUP 32
#define MAX_KEY 64

#define DATA_DIR "data"
#define CONTACT_FILE DATA_DIR "/contacts.txt"
#define HASH_SIZE 211 /* 普通通讯录使用，质数可减少冲突 */

typedef struct {
    char name[MAX_NAME];
    char phone[MAX_PHONE];
    char email[MAX_EMAIL];
    char group[MAX_GROUP];
} Contact;

typedef struct {
    Contact *items;
    int count;
    int capacity;
} ContactArray;

typedef struct IndexNode {
    char key[MAX_KEY];
    int index;
    struct IndexNode *next;
} IndexNode;

typedef struct {
    IndexNode **buckets;
    int size;
} HashIndex;

/* ========================== 基础输入 ========================== */

static void trim(char *s) {
    char *p = s;
    while (*p && isspace((unsigned char)*p)) {
        p++;
    }
    if (p != s) {
        memmove(s, p, strlen(p) + 1);
    }
    size_t len = strlen(s);
    while (len > 0 && isspace((unsigned char)s[len - 1])) {
        s[--len] = '\0';
    }
}

static void read_line(const char *prompt, char *buf, size_t size) {
    printf("%s", prompt);
    fflush(stdout);
    if (fgets(buf, (int)size, stdin) == NULL) {
        printf("\n输入结束。\n");
        exit(EXIT_SUCCESS);
    }
    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
    } else {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {
            /* 丢弃超长行剩余字符 */
        }
    }
    trim(buf);
}

static void read_required(const char *prompt, char *buf, size_t size) {
    do {
        read_line(prompt, buf, size);
        if (buf[0] == '\0') {
            printf("该项不能为空，请重新输入。\n");
        }
    } while (buf[0] == '\0');
}

static void read_optional(const char *prompt, char *buf, size_t size) {
    read_line(prompt, buf, size);
}

static int read_int_in_range(const char *prompt, int min, int max) {
    char buf[64];
    for (;;) {
        read_line(prompt, buf, sizeof(buf));
        char *end = NULL;
        errno = 0;
        long value = strtol(buf, &end, 10);
        if (buf[0] != '\0' && end != NULL && *end == '\0' && errno == 0 &&
            value >= min && value <= max) {
            return (int)value;
        }
        printf("输入无效，请输入 %d 到 %d 之间的整数。\n", min, max);
    }
}

static int read_yes_no(const char *prompt) {
    char buf[16];
    read_line(prompt, buf, sizeof(buf));
    return buf[0] == 'y' || buf[0] == 'Y';
}

/* ========================== 字符串工具 ========================== */

static void copy_text(char *dst, size_t size, const char *src) {
    size_t j = 0;
    for (size_t i = 0; src[i] != '\0' && j + 1 < size; i++) {
        char c = src[i];
        if (c == '|' || c == '\n' || c == '\r') {
            c = ' ';
        }
        dst[j++] = c;
    }
    dst[j] = '\0';
    trim(dst);
}

static int starts_with_nocase(const char *text, const char *prefix) {
    while (*prefix != '\0') {
        if (*text == '\0' ||
            tolower((unsigned char)*text) != tolower((unsigned char)*prefix)) {
            return 0;
        }
        text++;
        prefix++;
    }
    return 1;
}

static int contains_nocase(const char *haystack, const char *needle) {
    if (needle[0] == '\0') {
        return 1;
    }
    for (; *haystack != '\0'; haystack++) {
        const char *h = haystack;
        const char *n = needle;
        while (*h != '\0' && *n != '\0' &&
               tolower((unsigned char)*h) == tolower((unsigned char)*n)) {
            h++;
            n++;
        }
        if (*n == '\0') {
            return 1;
        }
    }
    return 0;
}

/* ========================== 动态联系人数组 ========================== */

static void array_init(ContactArray *arr) {
    arr->items = NULL;
    arr->count = 0;
    arr->capacity = 0;
}

static void array_free(ContactArray *arr) {
    free(arr->items);
    arr->items = NULL;
    arr->count = 0;
    arr->capacity = 0;
}

static int array_reserve(ContactArray *arr, int need) {
    if (arr->capacity >= need) {
        return 1;
    }
    int new_capacity = arr->capacity > 0 ? arr->capacity : 8;
    while (new_capacity < need) {
        new_capacity *= 2;
    }
    Contact *items =
        (Contact *)realloc(arr->items, (size_t)new_capacity * sizeof(Contact));
    if (items == NULL) {
        printf("内存分配失败。\n");
        return 0;
    }
    arr->items = items;
    arr->capacity = new_capacity;
    return 1;
}

static int array_push(ContactArray *arr, const Contact *contact) {
    if (!array_reserve(arr, arr->count + 1)) {
        return 0;
    }
    arr->items[arr->count++] = *contact;
    return 1;
}

static void array_remove_at(ContactArray *arr, int pos) {
    for (int i = pos; i < arr->count - 1; i++) {
        arr->items[i] = arr->items[i + 1];
    }
    arr->count--;
}

/* ========================== 哈希索引 ========================== */

static unsigned long hash_string(const char *s) {
    unsigned long hash = 5381;
    for (; *s != '\0'; s++) {
        hash = ((hash << 5) + hash) + (unsigned char)*s; /* djb2 */
    }
    return hash;
}

static void hash_index_init(HashIndex *idx, int size) {
    idx->size = size;
    idx->buckets = (IndexNode **)calloc((size_t)size, sizeof(IndexNode *));
    if (idx->buckets == NULL) {
        printf("哈希表内存分配失败。\n");
        exit(EXIT_FAILURE);
    }
}

static void hash_index_clear(HashIndex *idx) {
    for (int i = 0; i < idx->size; i++) {
        IndexNode *node = idx->buckets[i];
        while (node != NULL) {
            IndexNode *next = node->next;
            free(node);
            node = next;
        }
        idx->buckets[i] = NULL;
    }
}

static void hash_index_free(HashIndex *idx) {
    hash_index_clear(idx);
    free(idx->buckets);
    idx->buckets = NULL;
    idx->size = 0;
}

static void hash_index_insert(HashIndex *idx, const char *key, int index) {
    IndexNode *node = (IndexNode *)malloc(sizeof(IndexNode));
    if (node == NULL) {
        printf("哈希结点分配失败。\n");
        exit(EXIT_FAILURE);
    }
    snprintf(node->key, sizeof(node->key), "%s", key);
    node->index = index;
    unsigned long h = hash_string(key) % (unsigned long)idx->size;
    node->next = idx->buckets[h];
    idx->buckets[h] = node;
}

static int hash_index_find(const HashIndex *idx, const char *key) {
    unsigned long h = hash_string(key) % (unsigned long)idx->size;
    for (const IndexNode *node = idx->buckets[h]; node != NULL;
         node = node->next) {
        if (strcmp(node->key, key) == 0) {
            return node->index;
        }
    }
    return -1;
}

static void rebuild_indexes(ContactArray *arr, HashIndex *name_index,
                            HashIndex *phone_index) {
    hash_index_clear(name_index);
    hash_index_clear(phone_index);
    for (int i = 0; i < arr->count; i++) {
        hash_index_insert(name_index, arr->items[i].name, i);
        hash_index_insert(phone_index, arr->items[i].phone, i);
    }
}

/* ========================== 文件读写 ========================== */

static void ensure_data_dir(void) {
    make_dir(DATA_DIR);
}

static int split_fields(char *line, char *fields[], int max_fields) {
    int count = 0;
    char *p = line;
    while (count < max_fields) {
        fields[count++] = p;
        char *bar = strchr(p, '|');
        if (bar == NULL) {
            break;
        }
        *bar = '\0';
        p = bar + 1;
    }
    return count;
}

static void load_contacts(ContactArray *arr) {
    FILE *fp = fopen(CONTACT_FILE, "r");
    if (fp == NULL) {
        printf("[提示] 未找到 %s，通讯录从空数据开始。\n", CONTACT_FILE);
        return;
    }

    arr->count = 0;
    char line[512];
    int line_no = 0;
    while (fgets(line, sizeof(line), fp) != NULL) {
        line_no++;
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0') {
            continue;
        }

        char *fields[4] = {0};
        int n = split_fields(line, fields, 4);
        if (n < 4) {
            printf("[警告] %s 第 %d 行字段不足，已跳过。\n", CONTACT_FILE, line_no);
            continue;
        }

        Contact contact;
        memset(&contact, 0, sizeof(contact));
        copy_text(contact.name, sizeof(contact.name), fields[0]);
        copy_text(contact.phone, sizeof(contact.phone), fields[1]);
        copy_text(contact.email, sizeof(contact.email), fields[2]);
        copy_text(contact.group, sizeof(contact.group), fields[3]);

        if (contact.name[0] == '\0' || contact.phone[0] == '\0') {
            printf("[警告] %s 第 %d 行缺少姓名或电话，已跳过。\n", CONTACT_FILE, line_no);
            continue;
        }
        if (!array_push(arr, &contact)) {
            break;
        }
    }
    fclose(fp);
    printf("已加载 %d 条联系人。\n", arr->count);
}

static int save_contacts(const ContactArray *arr) {
    ensure_data_dir();
    FILE *fp = fopen(CONTACT_FILE, "w");
    if (fp == NULL) {
        printf("[错误] 无法写入 %s。\n", CONTACT_FILE);
        return 0;
    }
    for (int i = 0; i < arr->count; i++) {
        const Contact *c = &arr->items[i];
        fprintf(fp, "%s|%s|%s|%s\n", c->name, c->phone, c->email, c->group);
    }
    fclose(fp);
    printf("已保存 %d 条联系人到 %s。\n", arr->count, CONTACT_FILE);
    return 1;
}

/* ========================== 显示 ========================== */

static void print_contact(const Contact *c) {
    printf("%s | %s | %s | %s\n", c->name, c->phone, c->email, c->group);
}

static void list_contacts(const ContactArray *arr) {
    printf("\n--- 通讯录（共 %d 人）---\n", arr->count);
    if (arr->count == 0) {
        printf("暂无联系人。\n");
        return;
    }
    printf("姓名 | 电话 | 邮箱 | 分组\n");
    for (int i = 0; i < arr->count; i++) {
        printf("%d. ", i + 1);
        print_contact(&arr->items[i]);
    }
}

/* ========================== 增删改查 ========================== */

static void add_contact(ContactArray *arr, HashIndex *name_index,
                        HashIndex *phone_index) {
    printf("\n--- 添加联系人 ---\n");
    Contact contact;
    memset(&contact, 0, sizeof(contact));

    read_required("姓名: ", contact.name, sizeof(contact.name));
    read_required("电话: ", contact.phone, sizeof(contact.phone));
    if (hash_index_find(phone_index, contact.phone) >= 0) {
        printf("该电话已存在，添加失败。\n");
        return;
    }
    read_optional("邮箱（可空）: ", contact.email, sizeof(contact.email));
    read_optional("分组（可空，如同学/同事/家人）: ", contact.group,
                  sizeof(contact.group));

    if (!array_push(arr, &contact)) {
        return;
    }
    int index = arr->count - 1;
    hash_index_insert(name_index, contact.name, index);
    hash_index_insert(phone_index, contact.phone, index);
    printf("添加成功，当前共 %d 人。\n", arr->count);
}

static void delete_contact(ContactArray *arr, HashIndex *name_index,
                           HashIndex *phone_index) {
    printf("\n--- 删除联系人 ---\n");
    char phone[MAX_PHONE];
    read_required("要删除的电话: ", phone, sizeof(phone));
    int pos = hash_index_find(phone_index, phone);
    if (pos < 0) {
        printf("未找到电话为 %s 的联系人。\n", phone);
        return;
    }

    printf("将删除：\n");
    print_contact(&arr->items[pos]);
    if (!read_yes_no("确认删除？(y/N): ")) {
        printf("已取消。\n");
        return;
    }

    array_remove_at(arr, pos);
    rebuild_indexes(arr, name_index, phone_index);
    printf("删除成功，当前共 %d 人。\n", arr->count);
}

static void modify_contact(ContactArray *arr, HashIndex *name_index,
                           HashIndex *phone_index) {
    printf("\n--- 修改联系人 ---\n");
    char phone[MAX_PHONE];
    read_required("要修改的电话: ", phone, sizeof(phone));
    int pos = hash_index_find(phone_index, phone);
    if (pos < 0) {
        printf("未找到电话为 %s 的联系人。\n", phone);
        return;
    }

    for (;;) {
        printf("\n当前联系人：\n");
        print_contact(&arr->items[pos]);
        printf("1. 姓名   2. 电话   3. 邮箱   4. 分组   0. 返回\n");
        int choice = read_int_in_range("选择要修改的字段: ", 0, 4);
        if (choice == 0) {
            break;
        }

        char buf[128];
        int changed = 0;
        switch (choice) {
        case 1:
            read_optional("新姓名（回车保留）: ", buf, sizeof(buf));
            if (buf[0] != '\0') {
                copy_text(arr->items[pos].name, MAX_NAME, buf);
                changed = 1;
            }
            break;
        case 2: {
            read_optional("新电话（回车保留）: ", buf, sizeof(buf));
            if (buf[0] != '\0') {
                int other = hash_index_find(phone_index, buf);
                if (other >= 0 && other != pos) {
                    printf("该电话已被其他联系人使用，修改失败。\n");
                    break;
                }
                copy_text(arr->items[pos].phone, MAX_PHONE, buf);
                changed = 1;
            }
            break;
        }
        case 3:
            read_optional("新邮箱（回车保留）: ", buf, sizeof(buf));
            if (buf[0] != '\0') {
                copy_text(arr->items[pos].email, MAX_EMAIL, buf);
                changed = 1;
            }
            break;
        case 4:
            read_optional("新分组（回车保留）: ", buf, sizeof(buf));
            if (buf[0] != '\0') {
                copy_text(arr->items[pos].group, MAX_GROUP, buf);
                changed = 1;
            }
            break;
        default:
            break;
        }
        if (changed) {
            rebuild_indexes(arr, name_index, phone_index);
            printf("已更新。\n");
        }
    }
}

static void search_by_name(const ContactArray *arr, const HashIndex *name_index) {
    printf("\n--- 按姓名精确查找 ---\n");
    char name[MAX_NAME];
    read_required("姓名: ", name, sizeof(name));
    unsigned long h = hash_string(name) % (unsigned long)name_index->size;
    int found = 0;
    for (const IndexNode *node = name_index->buckets[h]; node != NULL;
         node = node->next) {
        if (strcmp(node->key, name) == 0) {
            if (found == 0) {
                printf("查找结果：\n");
            }
            print_contact(&arr->items[node->index]);
            found++;
        }
    }
    printf("共找到 %d 条。\n", found);
}

static void search_by_phone(const ContactArray *arr, const HashIndex *phone_index) {
    printf("\n--- 按电话精确查找 ---\n");
    char phone[MAX_PHONE];
    read_required("电话: ", phone, sizeof(phone));
    int pos = hash_index_find(phone_index, phone);
    if (pos < 0) {
        printf("未找到。\n");
    } else {
        printf("找到 1 条：\n");
        print_contact(&arr->items[pos]);
    }
}

static void search_by_prefix(const ContactArray *arr) {
    printf("\n--- 按姓名前缀查找 ---\n");
    char prefix[MAX_NAME];
    read_required("姓名前缀: ", prefix, sizeof(prefix));
    int found = 0;
    for (int i = 0; i < arr->count; i++) {
        if (starts_with_nocase(arr->items[i].name, prefix)) {
            if (found == 0) {
                printf("查找结果：\n");
            }
            print_contact(&arr->items[i]);
            found++;
        }
    }
    printf("共找到 %d 条。\n", found);
}

static void search_by_keyword(const ContactArray *arr) {
    printf("\n--- 关键字模糊查找 ---\n");
    char keyword[128];
    read_required("关键字（姓名/电话/邮箱/分组）: ", keyword, sizeof(keyword));
    int found = 0;
    for (int i = 0; i < arr->count; i++) {
        const Contact *c = &arr->items[i];
        if (contains_nocase(c->name, keyword) ||
            contains_nocase(c->phone, keyword) ||
            contains_nocase(c->email, keyword) ||
            contains_nocase(c->group, keyword)) {
            if (found == 0) {
                printf("查找结果：\n");
            }
            print_contact(c);
            found++;
        }
    }
    printf("共找到 %d 条。\n", found);
}

/* ========================== 排序与统计 ========================== */

static int cmp_name(const void *a, const void *b) {
    const Contact *ca = (const Contact *)a;
    const Contact *cb = (const Contact *)b;
    return strcmp(ca->name, cb->name);
}

static void sort_contacts(ContactArray *arr, HashIndex *name_index,
                          HashIndex *phone_index) {
    qsort(arr->items, (size_t)arr->count, sizeof(Contact), cmp_name);
    rebuild_indexes(arr, name_index, phone_index);
    printf("已按姓名排序。\n");
    list_contacts(arr);
}

static void show_statistics(const ContactArray *arr) {
    printf("\n--- 通讯录统计 ---\n");
    printf("联系人总数：%d\n", arr->count);
    if (arr->count == 0) {
        return;
    }

    char groups[16][MAX_GROUP];
    int counts[16] = {0};
    int group_count = 0;
    for (int i = 0; i < arr->count; i++) {
        const char *group = arr->items[i].group;
        if (group[0] == '\0') {
            group = "未分组";
        }
        int pos = -1;
        for (int j = 0; j < group_count; j++) {
            if (strcmp(groups[j], group) == 0) {
                pos = j;
                break;
            }
        }
        if (pos < 0 && group_count < 16) {
            pos = group_count++;
            copy_text(groups[pos], MAX_GROUP, group);
        }
        if (pos >= 0) {
            counts[pos]++;
        }
    }
    printf("分组分布：\n");
    for (int i = 0; i < group_count; i++) {
        printf("  %s：%d 人\n", groups[i], counts[i]);
    }
}

/* ========================== 性能演示 ========================== */

static void benchmark(void) {
    const int N = 20000;
    Contact *items = (Contact *)calloc((size_t)N, sizeof(Contact));
    if (items == NULL) {
        printf("性能演示内存分配失败。\n");
        return;
    }
    HashIndex index;
    hash_index_init(&index, 4096);

    for (int i = 0; i < N; i++) {
        snprintf(items[i].name, sizeof(items[i].name), "User%05d", i);
        snprintf(items[i].phone, sizeof(items[i].phone), "138%08d", i);
        hash_index_insert(&index, items[i].name, i);
    }

    const char *target = "User19999";
    volatile long sink = 0;

    clock_t start = clock();
    for (int i = 0; i < 100000; i++) {
        sink += hash_index_find(&index, target);
    }
    clock_t end = clock();

    clock_t start_linear = clock();
    for (int round = 0; round < 100; round++) {
        for (int i = 0; i < N; i++) {
            if (strcmp(items[i].name, target) == 0) {
                sink += i;
                break;
            }
        }
    }
    clock_t end_linear = clock();

    double hash_ms = (double)(end - start) * 1000.0 / CLOCKS_PER_SEC;
    double linear_ms = (double)(end_linear - start_linear) * 1000.0 / CLOCKS_PER_SEC;

    printf("\n--- 性能演示（%d 条模拟联系人）---\n", N);
    printf("哈希表：100000 次精确查找，用时 %.3f ms\n", hash_ms);
    printf("顺序表：100 次精确查找，用时 %.3f ms\n", linear_ms);
    printf("说明：哈希查找平均 O(1)，顺序查找 O(n)，数据越多差距越明显。\n");
    printf("校验值：%ld\n", sink);

    hash_index_free(&index);
    free(items);
}

/* ========================== 主菜单 ========================== */

static void print_menu(const ContactArray *arr) {
    printf("\n========================================\n");
    printf("          快速查找通讯录\n");
    printf("          当前联系人：%d 人\n", arr->count);
    printf("========================================\n");
    printf(" 1. 添加联系人          2. 删除联系人\n");
    printf(" 3. 修改联系人          4. 按姓名精确查找\n");
    printf(" 5. 按电话精确查找      6. 按姓名前缀查找\n");
    printf(" 7. 关键字模糊查找      8. 显示全部\n");
    printf(" 9. 保存                10. 性能演示\n");
    printf(" 11. 按姓名排序         12. 统计\n");
    printf(" 0. 退出并保存\n");    printf("----------------------------------------\n");
}

int main(void) {
    ensure_data_dir();

    ContactArray contacts;
    array_init(&contacts);
    load_contacts(&contacts);

    HashIndex name_index;
    HashIndex phone_index;
    hash_index_init(&name_index, HASH_SIZE);
    hash_index_init(&phone_index, HASH_SIZE);
    rebuild_indexes(&contacts, &name_index, &phone_index);

    int running = 1;
    while (running) {
        print_menu(&contacts);
        int choice = read_int_in_range("请选择: ", 0, 12);
        switch (choice) {
        case 0:
            running = 0;
            break;
        case 1:
            add_contact(&contacts, &name_index, &phone_index);
            break;
        case 2:
            delete_contact(&contacts, &name_index, &phone_index);
            break;
        case 3:
            modify_contact(&contacts, &name_index, &phone_index);
            break;
        case 4:
            search_by_name(&contacts, &name_index);
            break;
        case 5:
            search_by_phone(&contacts, &phone_index);
            break;
        case 6:
            search_by_prefix(&contacts);
            break;
        case 7:
            search_by_keyword(&contacts);
            break;
        case 8:
            list_contacts(&contacts);
            break;
        case 9:
            save_contacts(&contacts);
            break;
        case 10:
            benchmark();
            break;
        case 11:
            sort_contacts(&contacts, &name_index, &phone_index);
            break;
        case 12:
            show_statistics(&contacts);
            break;
        default:
            break;
        }
    }

    save_contacts(&contacts);
    hash_index_free(&name_index);
    hash_index_free(&phone_index);
    array_free(&contacts);
    printf("再见。\n");
    return 0;
}
