/*
 * 学生 / 职工信息管理系统
 * ------------------------------------------------------------
 * 功能：
 *   1. 学生、职工两类记录分开管理
 *   2. 新增、删除、修改、按编号/姓名/电话查询
 *   3. 按编号、姓名、年龄、成绩/月薪排序
 *   4. 人数、平均年龄、平均成绩/月薪、性别、院系统计
 *   5. 文本文件保存与加载，退出自动保存
 *
 * 说明：
 *   - 单文件实现，方便直接 Ctrl+Shift+B 编译
 *   - 数据文件在程序所在目录的 data/ 下
 *   - 字段之间用 | 分隔，避免中文逗号等问题
 */

#define _CRT_SECURE_NO_WARNINGS

#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <direct.h>
#define make_dir(path) _mkdir(path)
#else
#include <sys/stat.h>
#define make_dir(path) mkdir(path, 0755)
#endif

#define MAX_ID 32
#define MAX_NAME 32
#define MAX_GENDER 12
#define MAX_DEPT 48
#define MAX_CLASS 48
#define MAX_PHONE 24
#define MAX_EMAIL 64

#define DATA_DIR "data"
#define STUDENT_FILE DATA_DIR "/students.txt"
#define STAFF_FILE DATA_DIR "/staff.txt"

#define MAX_DEPT_STATS 32

typedef struct {
    char id[MAX_ID];
    char name[MAX_NAME];
    char gender[MAX_GENDER];
    int age;
    char department[MAX_DEPT];
    char class_name[MAX_CLASS]; /* 学生：班级；职工：职位 */
    char phone[MAX_PHONE];
    char email[MAX_EMAIL];
    double score; /* 学生：成绩；职工：月薪 */
} Record;

typedef struct {
    Record *items;
    int count;
    int capacity;
    const char *kind; /* "学生" 或 "职工" */
    const char *file;
} RecordList;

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

static double read_double_in_range(const char *prompt, double min, double max) {
    char buf[64];
    for (;;) {
        read_line(prompt, buf, sizeof(buf));
        char *end = NULL;
        errno = 0;
        double value = strtod(buf, &end);
        if (buf[0] != '\0' && end != NULL && *end == '\0' && errno == 0 &&
            value >= min && value <= max) {
            return value;
        }
        printf("输入无效，请输入 %.2f 到 %.2f 之间的数。\n", min, max);
    }
}

static int read_int_optional(const char *prompt, int min, int max, int *out) {
    char buf[64];
    for (;;) {
        read_line(prompt, buf, sizeof(buf));
        if (buf[0] == '\0') {
            return 0;
        }
        char *end = NULL;
        errno = 0;
        long value = strtol(buf, &end, 10);
        if (end != NULL && *end == '\0' && errno == 0 && value >= min &&
            value <= max) {
            *out = (int)value;
            return 1;
        }
        printf("输入无效，请输入 %d 到 %d 之间的整数。\n", min, max);
    }
}

static int read_double_optional(const char *prompt, double min, double max,
                                double *out) {
    char buf[64];
    for (;;) {
        read_line(prompt, buf, sizeof(buf));
        if (buf[0] == '\0') {
            return 0;
        }
        char *end = NULL;
        errno = 0;
        double value = strtod(buf, &end);
        if (end != NULL && *end == '\0' && errno == 0 && value >= min &&
            value <= max) {
            *out = value;
            return 1;
        }
        printf("输入无效，请输入 %.2f 到 %.2f 之间的数。\n", min, max);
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

/* ========================== 顺序表 ========================== */

static void list_init(RecordList *list, const char *kind, const char *file) {
    list->items = NULL;
    list->count = 0;
    list->capacity = 0;
    list->kind = kind;
    list->file = file;
}

static void list_free(RecordList *list) {
    free(list->items);
    list->items = NULL;
    list->count = 0;
    list->capacity = 0;
}

static int list_reserve(RecordList *list, int need) {
    if (list->capacity >= need) {
        return 1;
    }
    int new_capacity = list->capacity > 0 ? list->capacity : 8;
    while (new_capacity < need) {
        new_capacity *= 2;
    }
    Record *items = (Record *)realloc(list->items, (size_t)new_capacity * sizeof(Record));
    if (items == NULL) {
        printf("内存分配失败。\n");
        return 0;
    }
    list->items = items;
    list->capacity = new_capacity;
    return 1;
}

static int list_push(RecordList *list, const Record *record) {
    if (!list_reserve(list, list->count + 1)) {
        return 0;
    }
    list->items[list->count++] = *record;
    return 1;
}

static int find_by_id(const RecordList *list, const char *id) {
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->items[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

static int find_by_phone(const RecordList *list, const char *phone) {
    if (phone[0] == '\0') {
        return -1;
    }
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->items[i].phone, phone) == 0) {
            return i;
        }
    }
    return -1;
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

static void load_list(RecordList *list) {
    FILE *fp = fopen(list->file, "r");
    if (fp == NULL) {
        printf("[提示] 未找到 %s，%s列表从空数据开始。\n", list->file, list->kind);
        return;
    }

    list->count = 0;
    char line[512];
    int line_no = 0;
    while (fgets(line, sizeof(line), fp) != NULL) {
        line_no++;
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0') {
            continue;
        }

        char *fields[9] = {0};
        int n = split_fields(line, fields, 9);
        if (n < 9) {
            printf("[警告] %s 第 %d 行字段不足，已跳过。\n", list->file, line_no);
            continue;
        }

        Record record;
        memset(&record, 0, sizeof(record));
        copy_text(record.id, sizeof(record.id), fields[0]);
        copy_text(record.name, sizeof(record.name), fields[1]);
        copy_text(record.gender, sizeof(record.gender), fields[2]);
        record.age = atoi(fields[3]);
        copy_text(record.department, sizeof(record.department), fields[4]);
        copy_text(record.class_name, sizeof(record.class_name), fields[5]);
        copy_text(record.phone, sizeof(record.phone), fields[6]);
        copy_text(record.email, sizeof(record.email), fields[7]);
        record.score = atof(fields[8]);

        if (record.id[0] == '\0' || record.name[0] == '\0') {
            printf("[警告] %s 第 %d 行缺少编号或姓名，已跳过。\n", list->file, line_no);
            continue;
        }
        if (!list_push(list, &record)) {
            break;
        }
    }
    fclose(fp);
    printf("已加载 %d 条%s记录。\n", list->count, list->kind);
}

static int save_list(const RecordList *list) {
    ensure_data_dir();
    FILE *fp = fopen(list->file, "w");
    if (fp == NULL) {
        printf("[错误] 无法写入 %s。\n", list->file);
        return 0;
    }
    for (int i = 0; i < list->count; i++) {
        const Record *r = &list->items[i];
        fprintf(fp, "%s|%s|%s|%d|%s|%s|%s|%s|%.2f\n", r->id, r->name, r->gender,
                r->age, r->department, r->class_name, r->phone, r->email,
                r->score);
    }
    fclose(fp);
    return 1;
}

static int save_all(const RecordList *students, const RecordList *staff) {
    int ok = save_list(students);
    ok = save_list(staff) && ok;
    if (ok) {
        printf("数据已保存到 %s 和 %s。\n", STUDENT_FILE, STAFF_FILE);
    }
    return ok;
}

/* ========================== 显示 ========================== */

static void print_record(const RecordList *list, int index) {
    const Record *r = &list->items[index];
    printf("%s | %s | %s | %d | %s | %s | %s | %s | %.2f\n", r->id, r->name,
           r->gender, r->age, r->department, r->class_name, r->phone, r->email,
           r->score);
}

static void list_records(const RecordList *list) {
    printf("\n--- %s列表（共 %d 条）---\n", list->kind, list->count);
    if (list->count == 0) {
        printf("暂无记录。\n");
        return;
    }
    printf("学号/工号 | 姓名 | 性别 | 年龄 | 学院/部门 | 班级/职位 | 电话 | 邮箱 | 成绩/月薪\n");
    for (int i = 0; i < list->count; i++) {
        printf("%d. ", i + 1);
        print_record(list, i);
    }
}

/* ========================== 增删改查 ========================== */

static void add_record(RecordList *list) {
    printf("\n--- 新增%s记录 ---\n", list->kind);
    Record record;
    memset(&record, 0, sizeof(record));

    read_required("学号/工号: ", record.id, sizeof(record.id));
    if (find_by_id(list, record.id) >= 0) {
        printf("该编号已存在，新增失败。\n");
        return;
    }

    read_required("姓名: ", record.name, sizeof(record.name));
    read_required("性别（男/女/其他）: ", record.gender, sizeof(record.gender));
    record.age = read_int_in_range("年龄 (1-120): ", 1, 120);
    read_required("学院/部门: ", record.department, sizeof(record.department));
    if (strcmp(list->kind, "学生") == 0) {
        read_required("班级: ", record.class_name, sizeof(record.class_name));
    } else {
        read_required("职位: ", record.class_name, sizeof(record.class_name));
    }
    read_optional("电话（可空）: ", record.phone, sizeof(record.phone));
    read_optional("邮箱（可空）: ", record.email, sizeof(record.email));

    if (strcmp(list->kind, "学生") == 0) {
        record.score = read_double_in_range("成绩 (0-100): ", 0.0, 100.0);
    } else {
        record.score = read_double_in_range("月薪 (0-1000000): ", 0.0, 1000000.0);
    }

    if (list_push(list, &record)) {
        printf("新增成功，当前共 %d 条%s记录。\n", list->count, list->kind);
    }
}

static void delete_record(RecordList *list) {
    printf("\n--- 删除%s记录 ---\n", list->kind);
    char id[MAX_ID];
    read_required("要删除的学号/工号: ", id, sizeof(id));
    int pos = find_by_id(list, id);
    if (pos < 0) {
        printf("未找到编号为 %s 的记录。\n", id);
        return;
    }

    printf("将删除：\n");
    print_record(list, pos);
    if (!read_yes_no("确认删除？(y/N): ")) {
        printf("已取消。\n");
        return;
    }

    for (int i = pos; i < list->count - 1; i++) {
        list->items[i] = list->items[i + 1];
    }
    list->count--;
    printf("删除成功，当前共 %d 条记录。\n", list->count);
}

static void modify_record(RecordList *list) {
    printf("\n--- 修改%s记录 ---\n", list->kind);
    char id[MAX_ID];
    read_required("要修改的学号/工号: ", id, sizeof(id));
    int pos = find_by_id(list, id);
    if (pos < 0) {
        printf("未找到编号为 %s 的记录。\n", id);
        return;
    }

    for (;;) {
        printf("\n当前记录：\n");
        print_record(list, pos);
        printf("1. 姓名   2. 性别   3. 年龄   4. 学院/部门\n");
        printf("5. 班级/职位   6. 电话   7. 邮箱   8. 成绩/月薪   0. 返回\n");
        int choice = read_int_in_range("选择要修改的字段: ", 0, 8);
        if (choice == 0) {
            break;
        }

        char buf[128];
        int age;
        double score;
        switch (choice) {
        case 1:
            read_optional("新姓名（回车保留）: ", buf, sizeof(buf));
            if (buf[0] != '\0') {
                copy_text(list->items[pos].name, MAX_NAME, buf);
            }
            break;
        case 2:
            read_optional("新性别（回车保留）: ", buf, sizeof(buf));
            if (buf[0] != '\0') {
                copy_text(list->items[pos].gender, MAX_GENDER, buf);
            }
            break;
        case 3:
            if (read_int_optional("新年龄（回车保留）: ", 1, 120, &age)) {
                list->items[pos].age = age;
            }
            break;
        case 4:
            read_optional("新学院/部门（回车保留）: ", buf, sizeof(buf));
            if (buf[0] != '\0') {
                copy_text(list->items[pos].department, MAX_DEPT, buf);
            }
            break;
        case 5:
            read_optional("新班级/职位（回车保留）: ", buf, sizeof(buf));
            if (buf[0] != '\0') {
                copy_text(list->items[pos].class_name, MAX_CLASS, buf);
            }
            break;
        case 6:
            read_optional("新电话（回车保留）: ", buf, sizeof(buf));
            if (buf[0] != '\0') {
                copy_text(list->items[pos].phone, MAX_PHONE, buf);
            }
            break;
        case 7:
            read_optional("新邮箱（回车保留）: ", buf, sizeof(buf));
            if (buf[0] != '\0') {
                copy_text(list->items[pos].email, MAX_EMAIL, buf);
            }
            break;
        case 8:
            if (strcmp(list->kind, "学生") == 0) {
                if (read_double_optional("新成绩（回车保留）: ", 0.0, 100.0, &score)) {
                    list->items[pos].score = score;
                }
            } else {
                if (read_double_optional("新月薪（回车保留）: ", 0.0, 1000000.0, &score)) {
                    list->items[pos].score = score;
                }
            }
            break;
        default:
            break;
        }
        printf("已更新。\n");
    }
}

static void search_records(const RecordList *list) {
    printf("\n--- 查找%s记录 ---\n", list->kind);
    printf("1. 按学号/工号精确查找   2. 按姓名查找   3. 按电话查找   0. 返回\n");
    int choice = read_int_in_range("请选择: ", 0, 3);
    if (choice == 0) {
        return;
    }

    char keyword[128];
    if (choice == 1) {
        read_required("学号/工号: ", keyword, sizeof(keyword));
        int pos = find_by_id(list, keyword);
        if (pos < 0) {
            printf("未找到。\n");
        } else {
            printf("找到 1 条：\n");
            print_record(list, pos);
        }
    } else if (choice == 2) {
        read_required("姓名关键字: ", keyword, sizeof(keyword));
        int found = 0;
        for (int i = 0; i < list->count; i++) {
            if (contains_nocase(list->items[i].name, keyword)) {
                if (found == 0) {
                    printf("查找结果：\n");
                }
                print_record(list, i);
                found++;
            }
        }
        printf("共找到 %d 条。\n", found);
    } else {
        read_required("电话: ", keyword, sizeof(keyword));
        int pos = find_by_phone(list, keyword);
        if (pos < 0) {
            printf("未找到。\n");
        } else {
            printf("找到 1 条：\n");
            print_record(list, pos);
        }
    }
}

/* ========================== 排序 ========================== */

static int cmp_id(const void *a, const void *b) {
    const Record *ra = (const Record *)a;
    const Record *rb = (const Record *)b;
    return strcmp(ra->id, rb->id);
}

static int cmp_name(const void *a, const void *b) {
    const Record *ra = (const Record *)a;
    const Record *rb = (const Record *)b;
    return strcmp(ra->name, rb->name);
}

static int cmp_age(const void *a, const void *b) {
    const Record *ra = (const Record *)a;
    const Record *rb = (const Record *)b;
    return (ra->age > rb->age) - (ra->age < rb->age);
}

static int cmp_score(const void *a, const void *b) {
    const Record *ra = (const Record *)a;
    const Record *rb = (const Record *)b;
    return (ra->score > rb->score) - (ra->score < rb->score);
}

static void sort_records(RecordList *list) {
    if (list->count < 2) {
        printf("记录不足 2 条，无需排序。\n");
        return;
    }
    printf("1. 按学号/工号   2. 按姓名   3. 按年龄   4. 按成绩/月薪\n");
    int choice = read_int_in_range("排序依据: ", 1, 4);
    int (*cmp)(const void *, const void *) = cmp_id;
    switch (choice) {
    case 1:
        cmp = cmp_id;
        break;
    case 2:
        cmp = cmp_name;
        break;
    case 3:
        cmp = cmp_age;
        break;
    case 4:
        cmp = cmp_score;
        break;
    default:
        break;
    }
    qsort(list->items, (size_t)list->count, sizeof(Record), cmp);
    printf("排序完成。\n");
    list_records(list);
}

/* ========================== 统计 ========================== */

static void show_statistics(const RecordList *list) {
    printf("\n--- %s统计 ---\n", list->kind);
    if (list->count == 0) {
        printf("暂无数据。\n");
        return;
    }

    int male = 0;
    int female = 0;
    int other = 0;
    double sum_age = 0.0;
    double sum_score = 0.0;
    char departments[MAX_DEPT_STATS][MAX_DEPT];
    int dept_counts[MAX_DEPT_STATS] = {0};
    int dept_count = 0;

    for (int i = 0; i < list->count; i++) {
        const Record *r = &list->items[i];
        sum_age += r->age;
        sum_score += r->score;
        if (strcmp(r->gender, "男") == 0) {
            male++;
        } else if (strcmp(r->gender, "女") == 0) {
            female++;
        } else {
            other++;
        }

        int pos = -1;
        for (int j = 0; j < dept_count; j++) {
            if (strcmp(departments[j], r->department) == 0) {
                pos = j;
                break;
            }
        }
        if (pos < 0 && dept_count < MAX_DEPT_STATS) {
            pos = dept_count++;
            copy_text(departments[pos], MAX_DEPT, r->department);
        }
        if (pos >= 0) {
            dept_counts[pos]++;
        }
    }

    printf("总人数：%d\n", list->count);
    printf("平均年龄：%.2f\n", sum_age / list->count);
    printf("平均%s：%.2f\n", strcmp(list->kind, "学生") == 0 ? "成绩" : "月薪",
           sum_score / list->count);
    printf("性别分布：男 %d，女 %d，其他 %d\n", male, female, other);
    printf("院系/部门分布：\n");
    for (int i = 0; i < dept_count; i++) {
        printf("  %s：%d 人\n", departments[i], dept_counts[i]);
    }
}

/* ========================== 主菜单 ========================== */

static void print_menu(const RecordList *current) {
    printf("\n========================================\n");
    printf("        学生 / 职工信息管理系统\n");
    printf("        当前类别：%s（%d 条记录）\n", current->kind, current->count);
    printf("========================================\n");
    printf(" 1. 切换学生/职工        2. 新增记录\n");
    printf(" 3. 删除记录            4. 修改记录\n");
    printf(" 5. 查找记录            6. 显示全部\n");
    printf(" 7. 排序                8. 统计\n");
    printf(" 9. 保存全部            10. 重新加载\n");
    printf(" 0. 退出并保存\n");
    printf("----------------------------------------\n");
}

int main(void) {
    ensure_data_dir();

    RecordList students;
    RecordList staff;
    list_init(&students, "学生", STUDENT_FILE);
    list_init(&staff, "职工", STAFF_FILE);

    load_list(&students);
    load_list(&staff);

    RecordList *current = &students;
    int running = 1;
    while (running) {
        print_menu(current);
        int choice = read_int_in_range("请选择: ", 0, 10);
        switch (choice) {
        case 0:
            running = 0;
            break;
        case 1:
            current = (current == &students) ? &staff : &students;
            printf("已切换到%s。\n", current->kind);
            break;
        case 2:
            add_record(current);
            break;
        case 3:
            delete_record(current);
            break;
        case 4:
            modify_record(current);
            break;
        case 5:
            search_records(current);
            break;
        case 6:
            list_records(current);
            break;
        case 7:
            sort_records(current);
            break;
        case 8:
            show_statistics(current);
            break;
        case 9:
            save_all(&students, &staff);
            break;
        case 10:
            load_list(&students);
            load_list(&staff);
            printf("重新加载完成。\n");
            break;
        default:
            break;
        }
    }

    save_all(&students, &staff);
    list_free(&students);
    list_free(&staff);
    printf("再见。\n");
    return 0;
}
