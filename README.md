# C-Cpp-Learning

个人 C/C++ 学习仓库：**C++ 面向对象编程课程练习** + **C 语言数据结构与算法实现**。

- 仓库地址：https://github.com/hz-toby/C-Cpp-Learning
- 开发环境：Windows + VS Code + MinGW-w64 GCC
- C 代码标准：C11
- 编码：全仓库统一 UTF-8，控制台输出中文不乱码

> **C++ 代码说明**：`00-cpp-oop/` 是面向对象编程课程代码，课程期间**统一放在这里，暂不拆分**，方便上课查阅；等课程结束后再按主题整理。
>
> **数据结构代码说明**：`01`～`09` 的核心结构已升级为“完整操作版”（初始化/销毁、增删改查、边界检查、进阶操作、复杂度与易错点注释），不再只是 `main` 里跑一遍的演示。完整知识点手册见 [`docs/数据结构知识点手册.md`](docs/数据结构知识点手册.md)。

## 学习路线

```text
C++ 面向对象（课程中，暂不拆分）
        ↓
数组与广义表 → 线性表 → 栈 → 队列 → 串
        ↓
树 → 图 → 查找 → 排序 → 综合项目
```

## 知识点手册

[`docs/数据结构知识点手册.md`](docs/数据结构知识点手册.md) 按“线性表 → 栈/队列 → 串 → 数组/广义表 → 树 → 图 → 查找 → 排序”整理，包含：

- 每个结构的存储原理、核心操作、复杂度、适用场景；
- 经典题型的思路（链表反转/环检测/合并/相交、KMP、二叉树还原、AVL 旋转、B 树删除等）；
- 易错点清单和推荐复习顺序；
- 与本仓库代码文件的对应索引。

代码负责“看得见、跑得通”，手册负责“串起来、记得住”，建议对照使用。

## 目录结构

```text
C-Cpp-Learning/
├── .vscode/                         # UTF-8、编译、调试、Code Runner 配置
│   ├── c_cpp_properties.json
│   ├── launch.json
│   ├── settings.json
│   ├── tasks.json
│   ├── utf8_console.h
│   └── .gitignore
│
├── docs/                            # 知识点手册
│   └── 数据结构知识点手册.md
│
├── 00-cpp-oop/                      # C++ 面向对象课程代码（暂不拆分）
│   ├── 01-class-basics/
│   ├── 02-constructors-destructors/
│   ├── 03-composition/
│   ├── 04-inheritance/
│   ├── 05-mini-project/
│   └── 99-drafts/
│
├── 01-array-and-generalized-list/   # 数组与广义表
│   ├── 01-two-dimension/
│   │   └── address_calculation.c
│   ├── 02-special-matrix/
│   │   ├── symmetric_matrix.c
│   │   └── triangular_matrix.c
│   ├── 03-sparse-matrix/
│   │   ├── triple_tuple.c
│   │   └── cross_linked_list.c
│   └── 04-generalized-list/
│       └── generalized_list.c
│
├── 02-linear-list/                  # 线性表
│   ├── 01-sequence-list/
│   │   └── sequence_list.c
│   ├── 02-single-linked-list/
│   │   ├── chained_list_single.c
│   │   └── test.c                   # 早期草稿
│   ├── 03-double-linked-list/
│   │   └── chained_list_double.c
│   ├── 04-circular-linked-list/
│   │   └── chained_list_cycle.c
│   ├── 05-static-linked-list/
│   │   └── static_linked_list.c
│   ├── 06-classic-problems/
│   │   └── classic_problems.c
│   └── 07-performance/
│       └── compare.c
│
├── 03-stack/                        # 栈
│   ├── 01-sequential-stack/
│   │   └── stack.c
│   ├── 02-dynamic-stack/
│   │   └── stack_plus.c
│   ├── 03-linked-stack/
│   │   └── linked_stack.c
│   └── 04-applications/
│       ├── bracket_matching.c
│       ├── infix_to_postfix.c
│       └── recursion_backtracking.c
│
├── 04-queue/                        # 队列
│   ├── 01-sequential-queue/
│   │   └── sequential_queue.c
│   ├── 02-circular-queue/
│   │   └── circular_queue.c
│   ├── 03-linked-queue/
│   │   └── queue_plus.c
│   ├── 04-deque-priority/
│   │   ├── deque.c
│   │   └── priority_queue.c
│   └── 05-applications/
│       ├── bfs_grid.c
│       └── task_scheduler.c
│
├── 05-string/                       # 串
│   ├── 01-storage/
│   │   └── string_storage.c
│   ├── 02-bf/
│   │   └── bf_match.c
│   └── 03-kmp/
│       └── kmp.c
│
├── 06-tree/                         # 树
│   ├── 01-basics/
│   │   └── tree_storage.c
│   ├── 02-binary-tree/
│   │   ├── binary_tree_properties.c
│   │   ├── binary_tree_traversal.c
│   │   └── build_from_traversal.c
│   ├── 03-threaded-binary-tree/
│   │   └── threaded_binary_tree.c
│   ├── 04-tree-forest/
│   │   └── tree_forest_conversion.c
│   ├── 05-huffman/
│   │   └── huffman.c
│   ├── 06-search-tree/
│   │   └── bst.c
│   ├── 07-avl/
│   │   └── avl.c
│   ├── 08-b-tree/
│   │   ├── b_tree.c
│   │   └── b_plus_tree.c
│   └── 09-red-black-tree/
│       └── red_black_tree.c
│
├── 07-graph/                        # 图
│   ├── 01-storage/
│   │   ├── adjacency_matrix.c
│   │   ├── adjacency_list.c
│   │   ├── cross_linked_list.c
│   │   └── adjacency_multilist.c
│   ├── 02-traversal/
│   │   └── dfs_bfs.c
│   ├── 03-minimum-spanning-tree/
│   │   ├── prim.c
│   │   └── kruskal.c
│   ├── 04-shortest-path/
│   │   ├── dijkstra.c
│   │   ├── floyd.c
│   │   └── bellman_ford.c
│   ├── 05-topological-sort/
│   │   └── topological_sort.c
│   └── 06-critical-path/
│       └── critical_path.c
│
├── 08-search/                       # 查找
│   ├── 01-linear-search/
│   │   └── sequential_search.c
│   ├── 02-binary-search/
│   │   └── binary_search.c
│   ├── 03-block-search/
│   │   └── block_search.c
│   └── 04-hash/
│       ├── hash_open_addressing.c
│       └── hash_chaining.c
│
├── 09-sort/                         # 排序
│   ├── 01-insertion/
│   │   ├── insertion_sort.c
│   │   └── shell_sort.c
│   ├── 02-exchange/
│   │   ├── bubble_sort.c
│   │   ├── quick_sort.c
│   │   └── bubble_sort_array_input.c # 早期数组练习
│   ├── 03-selection/
│   │   ├── selection_sort.c
│   │   └── heap_sort.c
│   ├── 04-merge/
│   │   └── merge_sort.c
│   ├── 05-radix/
│   │   └── radix_sort.c
│   ├── 06-comparison/
│   │   └── compare_sort.c
│   └── 07-external/
│       ├── external_merge_sort.c
│       └── loser_tree.c
│
├── 10-projects/                     # 综合项目
│   ├── README.md
│   ├── 01-student-staff-management/
│   │   ├── main.c
│   │   ├── README.md
│   │   └── data/
│   │       ├── students.txt
│   │       └── staff.txt
│   └── 02-fast-contact-search/
│       ├── main.c
│       ├── README.md
│       └── data/
│           └── contacts.txt
│
├── .gitignore
└── README.md
```

## 各文件夹作用

### 00-cpp-oop —— C++ 面向对象编程（课程中，暂不拆分）

课程代码统一保留在这里，方便上课查阅。课程结束后再按“类与对象、构造/析构、组合、继承、小项目”细分。

| 子目录 | 内容 |
| --- | --- |
| `01-class-basics` | 类与对象、静态成员、`const` 成员、友元 |
| `02-constructors-destructors` | 构造函数、析构函数、拷贝构造、动态内存 |
| `03-composition` | 对象组合、场景类、文件读写 |
| `04-inheritance` | 公有/保护继承、构造顺序 |
| `05-mini-project` | 五子棋小项目 |
| `99-drafts` | 草稿（`class.cpp` 没有 `main`，不能单独运行） |

### 01-array-and-generalized-list —— 数组与广义表

| 文件 | 知识点 |
| --- | --- |
| `01-two-dimension/address_calculation.c` | 二维数组行优先/列优先地址公式 |
| `02-special-matrix/symmetric_matrix.c` | 对称矩阵压缩存储、下标映射 |
| `02-special-matrix/triangular_matrix.c` | 下三角/上三角矩阵压缩 |
| `03-sparse-matrix/triple_tuple.c` | 稀疏矩阵三元组、转置 |
| `03-sparse-matrix/cross_linked_list.c` | 十字链表（行链表 + 列链表） |
| `04-generalized-list/generalized_list.c` | 广义表递归解析、深度、原子个数 |

### 02-linear-list —— 线性表

| 文件 | 知识点 |
| --- | --- |
| `01-sequence-list/sequence_list.c` | 顺序表增删改查、动态扩容 |
| `02-single-linked-list/chained_list_single.c` | 单链表尾插、按位置插入/删除/查找 |
| `02-single-linked-list/test.c` | 早期单链表草稿 |
| `03-double-linked-list/chained_list_double.c` | 双链表前驱/后继操作 |
| `04-circular-linked-list/chained_list_cycle.c` | 循环链表、尾节点回指头节点 |
| `05-static-linked-list/static_linked_list.c` | 静态链表（数组模拟、空闲链表） |
| `06-classic-problems/classic_problems.c` | 链表反转、环检测、合并、相交节点 |
| `07-performance/compare.c` | 顺序表 vs 链表：头插、尾插、随机访问 |

**顺序表与链表对比**

| 操作 | 顺序表 | 链表 |
| --- | --- | --- |
| 按位置访问 | O(1) | O(n) |
| 头部插入/删除 | O(n)，要移动元素 | O(1) |
| 尾部插入 | 均摊 O(1) | 维护尾指针时 O(1) |
| 中间插入/删除 | O(n) | 找位置 O(n)，改指针 O(1) |
| 空间 | 可能预留浪费，扩容要搬迁 | 每结点多一个指针，按需分配 |
| 缓存友好 | 连续内存，命中率高 | 结点分散，指针跳转多 |
| 适用场景 | 频繁随机访问、数量可估计 | 频繁插入删除、数量变化大 |

### 03-stack —— 栈

| 文件 | 知识点 |
| --- | --- |
| `01-sequential-stack/stack.c` | 固定容量顺序栈 |
| `02-dynamic-stack/stack_plus.c` | 动态扩容顺序栈 |
| `03-linked-stack/linked_stack.c` | 链栈（头插/头删） |
| `04-applications/bracket_matching.c` | 括号匹配 |
| `04-applications/infix_to_postfix.c` | 中缀转后缀、后缀表达式求值 |
| `04-applications/recursion_backtracking.c` | 递归调用、汉诺塔、N 皇后回溯 |

### 04-queue —— 队列

| 文件 | 知识点 |
| --- | --- |
| `01-sequential-queue/sequential_queue.c` | 普通顺序队列、假溢出 |
| `02-circular-queue/circular_queue.c` | 循环队列、取模移动 |
| `03-linked-queue/queue_plus.c` | 链队列、队头/队尾指针 |
| `04-deque-priority/deque.c` | 双端队列（两端入队/出队） |
| `04-deque-priority/priority_queue.c` | 优先队列（大顶堆） |
| `05-applications/bfs_grid.c` | BFS 求网格最短路、路径回溯 |
| `05-applications/task_scheduler.c` | 时间片轮转任务调度 |

### 05-string —— 串

| 文件 | 知识点 |
| --- | --- |
| `01-storage/string_storage.c` | 定长顺序存储、堆分配存储 |
| `02-bf/bf_match.c` | BF 朴素匹配、比较次数统计 |
| `03-kmp/kmp.c` | next 数组、nextval 优化、KMP 匹配 |

### 06-tree —— 树

| 文件 | 知识点 |
| --- | --- |
| `01-basics/tree_storage.c` | 双亲表示法、孩子兄弟表示法 |
| `02-binary-tree/binary_tree_properties.c` | 结点数、叶子数、深度、度、顺序存储 |
| `02-binary-tree/binary_tree_traversal.c` | 前/中/后序递归 + 非递归、层序 |
| `02-binary-tree/build_from_traversal.c` | 前序+中序、后序+中序还原二叉树 |
| `03-threaded-binary-tree/threaded_binary_tree.c` | 中序线索化、沿线索遍历 |
| `04-tree-forest/tree_forest_conversion.c` | 树/森林转二叉树、遍历对应关系 |
| `05-huffman/huffman.c` | 哈夫曼树、WPL、哈夫曼编码 |
| `06-search-tree/bst.c` | 二叉排序树查找/插入/删除 |
| `07-avl/avl.c` | 平衡因子、LL/RR/LR/RL 旋转 |
| `08-b-tree/b_tree.c` | 4 阶 B 树插入、分裂、查找 |
| `08-b-tree/b_plus_tree.c` | 4 阶 B+ 树插入、叶子链表、范围查询 |
| `09-red-black-tree/red_black_tree.c` | 红黑树插入、旋转、性质检查 |

### 07-graph —— 图

| 文件 | 知识点 |
| --- | --- |
| `01-storage/adjacency_matrix.c` | 邻接矩阵、度计算 |
| `01-storage/adjacency_list.c` | 邻接表、出度/入度 |
| `01-storage/cross_linked_list.c` | 有向图十字链表（出弧/入弧） |
| `01-storage/adjacency_multilist.c` | 无向图邻接多重表 |
| `02-traversal/dfs_bfs.c` | DFS 递归/非递归、BFS、连通分量 |
| `03-minimum-spanning-tree/prim.c` | Prim 最小生成树 |
| `03-minimum-spanning-tree/kruskal.c` | Kruskal + 并查集 |
| `04-shortest-path/dijkstra.c` | Dijkstra 单源最短路、路径输出 |
| `04-shortest-path/floyd.c` | Floyd 多源最短路 |
| `04-shortest-path/bellman_ford.c` | Bellman-Ford、负权边、负权回路检测 |
| `05-topological-sort/topological_sort.c` | Kahn 拓扑排序、环检测 |
| `06-critical-path/critical_path.c` | AOE 网、ve/vl、关键活动 |

**图算法选择**

| 问题 | 算法 | 复杂度 | 适用 |
| --- | --- | --- | --- |
| 最小生成树 | Prim | O(V²) | 稠密图 |
| 最小生成树 | Kruskal | O(E log E) | 稀疏图 |
| 单源最短路 | Dijkstra | O(V²) | 非负权边 |
| 单源最短路 | Bellman-Ford | O(VE) | 允许负权边 |
| 多源最短路 | Floyd | O(V³) | 顶点少、允许负权边 |
| 拓扑排序 | Kahn | O(V+E) | DAG、任务调度 |
| 关键路径 | 拓扑 + 逆拓扑 | O(V+E) | AOE 工程进度 |

### 08-search —— 查找

| 文件 | 知识点 |
| --- | --- |
| `01-linear-search/sequential_search.c` | 顺序查找、哨兵优化、ASL |
| `02-binary-search/binary_search.c` | 二分查找迭代/递归、判定树 |
| `03-block-search/block_search.c` | 分块查找、索引表 |
| `04-hash/hash_open_addressing.c` | 除留余数法、线性探测、二次探测 |
| `04-hash/hash_chaining.c` | 链地址法、装填因子 |

**常见 ASL**

| 查找方式 | 成功 ASL | 失败 ASL / 备注 |
| --- | --- | --- |
| 顺序查找 | `(n+1)/2` | `n+1`（带哨兵） |
| 折半查找 | 约 `log2(n+1)-1` | 与判定树有关 |
| 分块查找 | 索引 ASL + 块内 ASL | 常取 `sqrt(n)+1` 量级 |
| 哈希查找 | 与装填因子 α 有关 | α 越大冲突越多 |

### 09-sort —— 排序

| 文件 | 知识点 |
| --- | --- |
| `01-insertion/insertion_sort.c` | 直接插入、折半插入 |
| `01-insertion/shell_sort.c` | 希尔排序、缩小增量 |
| `02-exchange/bubble_sort.c` | 冒泡排序、提前结束优化 |
| `02-exchange/quick_sort.c` | 快速排序、Lomuto 分区 |
| `03-selection/selection_sort.c` | 简单选择排序 |
| `03-selection/heap_sort.c` | 大顶堆、建堆、堆调整 |
| `04-merge/merge_sort.c` | 二路归并、递归分治 |
| `05-radix/radix_sort.c` | LSD 基数排序、桶 |
| `06-comparison/compare_sort.c` | 8 种排序基准 + 稳定性演示 |
| `07-external/external_merge_sort.c` | 多路平衡归并（模拟） |
| `07-external/loser_tree.c` | 败者树多路归并 |

**排序算法对比**

| 算法 | 平均时间 | 最坏时间 | 空间 | 稳定性 |
| --- | --- | --- | --- | --- |
| 直接插入 | O(n²) | O(n²) | O(1) | 稳定 |
| 折半插入 | O(n²) | O(n²) | O(1) | 稳定 |
| 希尔排序 | 约 O(n^1.3) | O(n²) | O(1) | 不稳定 |
| 冒泡排序 | O(n²) | O(n²) | O(1) | 稳定 |
| 快速排序 | O(n log n) | O(n²) | O(log n) 栈 | 不稳定 |
| 简单选择 | O(n²) | O(n²) | O(1) | 不稳定 |
| 堆排序 | O(n log n) | O(n log n) | O(1) | 不稳定 |
| 归并排序 | O(n log n) | O(n log n) | O(n) | 稳定 |
| 基数排序 | O(d(n+r)) | O(d(n+r)) | O(n+r) | 稳定 |

**选择建议**

- 数据量小：直接插入、简单选择即可。
- 基本有序：插入排序、冒泡排序（带优化）。
- 一般随机数据、追求速度：快速排序。
- 要求最坏也稳定 O(n log n)：堆排序 / 归并排序。
- 要求稳定：归并排序、插入排序、冒泡排序。
- 非负整数且位数不多：基数排序。
- 数据量大于内存：外部排序（多路归并 + 败者树）。

## 10-projects —— 项目实战

这一部分是把前面的数据结构组合起来做的完整小项目，均使用 C 语言实现，和 `01`～`09` 的代码保持同一套编译环境。C++ 面向对象版本仍统一留在 `00-cpp-oop/`，课程结束后再整理。

| 项目 | 核心技术 | 主要功能 |
| --- | --- | --- |
| `01-student-staff-management` | 动态顺序表、`qsort`、文件读写 | 学生/职工双模式，增删改查、排序、统计、保存加载 |
| `02-fast-contact-search` | 动态数组 + 双哈希表（链地址法） | 姓名/电话 O(1) 精确查找、前缀/模糊查找、增删改、性能演示 |

### 01-student-staff-management —— 学生 / 职工信息管理系统

- 学生、职工两类记录分开保存，菜单里一键切换。
- 字段：编号、姓名、性别、年龄、学院/部门、班级/职位、电话、邮箱、成绩/月薪。
- 支持按编号精确查找、按姓名关键字查找、按电话查找。
- 支持按编号、姓名、年龄、成绩/月薪排序。
- 支持人数、平均年龄、平均成绩/月薪、性别、院系分布统计。
- 数据保存在 `data/students.txt`、`data/staff.txt`，退出自动保存。
- 详细说明：[`10-projects/01-student-staff-management/README.md`](10-projects/01-student-staff-management/README.md)

### 02-fast-contact-search —— 快速查找通讯录

- 联系人保存在动态数组里，姓名和电话各建一张哈希表。
- 按姓名、电话精确查找平均 O(1)；前缀/关键字查找为 O(n) 补充功能。
- 支持添加、删除、修改、按姓名排序、分组统计。
- 内置 20,000 条模拟数据的“哈希 vs 顺序查找”性能演示。
- 数据保存在 `data/contacts.txt`，退出自动保存。
- 详细说明：[`10-projects/02-fast-contact-search/README.md`](10-projects/02-fast-contact-search/README.md)

## 重点代码索引

| 主题 | 推荐先看 |
| --- | --- |
| 链表经典题 | `02-linear-list/06-classic-problems/classic_problems.c` |
| 顺序表 vs 链表 | `02-linear-list/07-performance/compare.c` |
| 中缀转后缀 | `03-stack/04-applications/infix_to_postfix.c` |
| KMP | `05-string/03-kmp/kmp.c` |
| 二叉树非递归遍历 | `06-tree/02-binary-tree/binary_tree_traversal.c` |
| 线索二叉树 | `06-tree/03-threaded-binary-tree/threaded_binary_tree.c` |
| 哈夫曼编码 | `06-tree/05-huffman/huffman.c` |
| AVL 旋转 | `06-tree/07-avl/avl.c` |
| B 树 / B+ 树 | `06-tree/08-b-tree/` |
| 红黑树 | `06-tree/09-red-black-tree/red_black_tree.c` |
| 图的最短路 | `07-graph/04-shortest-path/` |
| 关键路径 | `07-graph/06-critical-path/critical_path.c` |
| 哈希表 | `08-search/04-hash/` |
| 排序综合对比 | `09-sort/06-comparison/compare_sort.c` |
| 学生/职工管理系统 | `10-projects/01-student-staff-management/main.c` |
| 快速查找通讯录 | `10-projects/02-fast-contact-search/main.c` |

## 编译与运行

### 方式一：VS Code

1. 用 VS Code 打开仓库根目录。
2. 打开任意 `.c` 或 `.cpp` 文件。
3. `Ctrl+Shift+B`：编译当前文件。
4. `F5`：使用独立外部控制台调试。
5. `Ctrl+Alt+N`：Code Runner 在独立 cmd 窗口运行。

`.vscode` 已统一配置：

- 源文件、终端、Code Runner 全部 UTF-8
- MinGW GCC 编译 `.c` / `.cpp`
- 自动包含 `utf8_console.h`，程序启动时把控制台切到 65001
- 调试使用独立外部控制台，`scanf`/`cin` 可正常输入

### 方式二：Git Bash

```bash
# 编译一个 C 示例（以 KMP 为例）
gcc -std=c11 -Wall -Wextra \
  -finput-charset=UTF-8 -fexec-charset=UTF-8 \
  -include .vscode/utf8_console.h \
  05-string/03-kmp/kmp.c -o kmp.exe

# 运行
./kmp.exe

# 编译一个 C++ 示例（以时钟为例）
g++ -std=c++17 -Wall -Wextra \
  -finput-charset=UTF-8 -fexec-charset=UTF-8 \
  -include .vscode/utf8_console.h \
  00-cpp-oop/01-class-basics/clock_run.cpp -o clock_run.exe

./clock_run.exe
```

批量做语法检查（不生成 exe）：

```bash
find . -path './00-cpp-oop' -prune -o -name '*.c' -print0 \
  | xargs -0 -n1 gcc -std=c11 -Wall -Wextra -fsyntax-only
```

## 如何新增学习代码

1. 先判断属于哪个大类，放进对应编号目录。
2. 文件名建议：`结构_功能.c`，例如 `binary_tree_traversal.c`。
3. 每个 `.c` 保持独立可编译，包含自己的 `main`。
4. 中文注释可以保留，源文件统一 UTF-8。
5. 新增后同步更新本 README 的目录树和文件说明。
6. 提交并推送：

```bash
git status
git add .
git commit -m "feat: 新增 xxx 示例"
git push origin main
```

## 说明

- `00-cpp-oop/` 的 C++ 课程代码**暂时不拆分**，课程结束后再整理。
- `10-projects/` 的两个项目是 C 语言综合练习；如果课程要求 C++ 面向对象版本，课程结束后再统一改写。
- `02-linear-list/02-single-linked-list/test.c` 是早期单链表草稿，保留用于对比学习。
- `09-sort/02-exchange/bubble_sort_array_input.c` 是早期“输入数组 + 冒泡排序”练习，保留原始写法。
- 仓库早期误提交的 `test.exe` 已移除，`.gitignore` 已忽略 `*.exe`、`*.o` 等编译产物。

## 后续计划

- 课程结束后拆分 `00-cpp-oop/`，按“类与对象、构造/析构、组合、继承、项目”整理。
- 补充更多树、图、动态规划、字符串算法题。
- 给重点算法补充输入输出样例和测试数据。
- 给两个综合项目补充更多业务字段、导入导出和单元测试。

## License

仅用于个人学习，未指定开源许可证。
