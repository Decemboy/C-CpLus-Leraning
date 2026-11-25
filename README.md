# C-Cpp-Learning

个人 C/C++ 学习仓库：包含 C 语言数据结构实现和 C++ 面向对象练习。代码按学习顺序编号，方便回顾和继续补充。

- 仓库地址：https://github.com/hz-toby/C-Cpp-Learning
- 开发环境：Windows + VS Code + MinGW-w64 GCC
- 代码语言：C / C++

## 学习路线

C++ 类与对象 → 数组与排序 → 线性表 → 栈 → 队列 → 树 → 图

## 目录结构

```text
C-Cpp-Learning/
├── .vscode/
│   ├── .gitignore
│   ├── c_cpp_properties.json
│   ├── launch.json
│   ├── settings.json
│   ├── tasks.json
│   └── utf8_console.h
├── 00-cpp-oop/
│   ├── 01-class-basics/
│   │   ├── clock_run.cpp
│   │   ├── test.cpp
│   │   └── test1.cpp
│   ├── 02-constructors-destructors/
│   │   ├── Homework.cpp
│   │   └── Homework22.cpp
│   ├── 03-composition/
│   │   ├── Homework1.cpp
│   │   ├── Homework2.cpp
│   │   ├── Homework3.cpp
│   │   └── Homework4.cpp
│   ├── 04-inheritance/
│   │   ├── kaoshi.cpp
│   │   └── test5.cpp
│   ├── 05-mini-project/
│   │   └── wuziqi.cpp
│   └── 99-drafts/
│       ├── class.cpp
│       └── test4.cpp
├── 01-array-and-sort/
│   └── index_two-dimension.c
├── 02-linear-list/
│   ├── 01-sequence-list/
│   │   └── sequence_list.c
│   ├── 02-single-linked-list/
│   │   ├── chained_list_single.c
│   │   └── test.c
│   ├── 03-double-linked-list/
│   │   └── chained_list_double.c
│   └── 04-circular-linked-list/
│       └── chained_list_cycle.c
├── 03-stack/
│   ├── 01-sequential-stack/
│   │   └── stack.c
│   └── 02-dynamic-stack/
│       └── stack_plus.c
├── 04-queue/
│   └── 01-linked-queue/
│       └── queue_plus.c
├── .gitignore
└── README.md
```

## 目录说明

### 00-cpp-oop —— C++ 面向对象练习

`00` 表示 C++ 基础练习，作为数据结构的预备内容；和后面的数据结构目录分开，避免代码混在一起。

#### 01-class-basics —— 类与对象基础

| 文件 | 说明 |
| --- | --- |
| `clock_run.cpp` | `Time` 类：输入 `g` 秒数加一，输入 `q` 退出，练习构造函数和成员函数。 |
| `test.cpp` | `student` 类的静态成员、`const` 成员，以及 `Point` 的友元函数 `distance`，练习 `static`、`const` 和友元。 |
| `test1.cpp` | `Cstudent_HZ` 学生信息统计，使用 `static totalStudents` 和 `majorCounts` 记录人数，练习静态成员和数组计数。 |

#### 02-constructors-destructors —— 构造、析构与动态内存

| 文件 | 说明 |
| --- | --- |
| `Homework.cpp` | `CStudent_HZ` 抛体运动：用数组记录轨迹点，计算最高点、飞行时间和落点。 |
| `Homework22.cpp` | `Cstudent_HZ` 火箭燃料飞行：构造函数、拷贝构造函数、析构函数和 `new/delete`，练习深拷贝。 |

#### 03-composition —— 对象组合

| 文件 | 说明 |
| --- | --- |
| `Homework1.cpp` | `Juxing`、`Circle`、`Cstudent_HZ` 组合成机器人 A/B，支持 WASD 移动、距离计算和拷贝构造。 |
| `Homework2.cpp` | `CCircle`、`CRectangle`、`Robot` 组合，WASD 移动并输出圆和矩形四个点。 |
| `Homework3.cpp` | `Rectangle`、`Circle`、`Scene` 场景组合，计算面积、周长，支持移动和缩放。 |
| `Homework4.cpp` | `Part`、`Computer` 组合，键盘输入电脑配置并写入 `Computer.txt`。 |

#### 04-inheritance —— 继承

| 文件 | 说明 |
| --- | --- |
| `kaoshi.cpp` | `Point` 基类，`Circle` 使用 `protected` 继承，练习继承和成员访问。 |
| `test5.cpp` | `Person` 基类，`Student`、`Teacher` 继承，`School` 组合多个对象，练习继承和构造顺序。 |

#### 05-mini-project —— 小项目

| 文件 | 说明 |
| --- | --- |
| `wuziqi.cpp` | 19×19 五子棋，落子、切换颜色、简单横向判胜。 |

#### 99-drafts —— 草稿

| 文件 | 说明 |
| --- | --- |
| `class.cpp` | `Circle` 构造、析构、拷贝构造草稿，没有 `main`，不能单独运行。 |
| `test4.cpp` | `CPoint`、`Algorithm` 最近点练习，`pt` 数组没有初始化，运行结果不可靠。 |

### 01-array-and-sort —— 数组与排序

| 文件 | 说明 |
| --- | --- |
| `index_two-dimension.c` | 文件名沿用旧名，实际内容是一维动态数组练习：用 `calloc` 申请内存，读取 n 个整数后冒泡排序（从大到小），再打印结果。 |

### 02-linear-list —— 线性表

#### 01-sequence-list —— 顺序表

| 文件 | 说明 |
| --- | --- |
| `sequence_list.c` | 顺序表练习的占位文件，目前为空，后续在这里补充顺序表的增删改查。 |

#### 02-single-linked-list —— 单链表

| 文件 | 说明 |
| --- | --- |
| `chained_list_single.c` | 单链表完整实现：初始化、尾插、按位置插入、按位置删除、按位置查找、销毁。 |
| `test.c` | 单链表的早期练习草稿，包含创建、尾插、插入、删除、查找等基础操作。 |

#### 03-double-linked-list —— 双向链表

| 文件 | 说明 |
| --- | --- |
| `chained_list_double.c` | 双向链表实现，节点同时保存 `pFront` 和 `pNext`，支持尾插、插入、删除和查找。 |

#### 04-circular-linked-list —— 循环链表

| 文件 | 说明 |
| --- | --- |
| `chained_list_cycle.c` | 循环链表实现，尾节点的 `pNext` 指回头节点；销毁时用 `do-while` 遍历，避免死循环。 |

### 03-stack —— 栈

#### 01-sequential-stack —— 顺序栈

| 文件 | 说明 |
| --- | --- |
| `stack.c` | 固定容量为 10 的顺序栈，包含初始化、判满、判空、入栈、出栈、取栈顶、清空。 |

#### 02-dynamic-stack —— 动态栈

| 文件 | 说明 |
| --- | --- |
| `stack_plus.c` | 支持自动扩容的顺序栈，初始容量为 4，空间不足时用 `resizeStack` 扩容，并提供销毁函数。 |

### 04-queue —— 队列

#### 01-linked-queue —— 链式队列

| 文件 | 说明 |
| --- | --- |
| `queue_plus.c` | 链式队列实现，维护 `head`、`tail` 和 `size`，支持入队、出队、取队头/队尾、清空、销毁和获取长度。 |

### .vscode —— 编辑器配置

| 文件 | 作用 |
| --- | --- |
| `settings.json` | 统一 UTF-8 编码、代码格式化、保存时自动格式化、Code Runner 在独立窗口运行。 |
| `tasks.json` | Debug/Release 编译任务，使用 `gcc + -lstdc++`，同时支持 `.c` 和 `.cpp`，并强制包含 `utf8_console.h`。 |
| `launch.json` | `gdb` 调试配置，F5 使用独立外部控制台，Debug/Release 都可用。 |
| `c_cpp_properties.json` | MinGW64、C17、C++20 的 IntelliSense 配置。 |
| `utf8_console.h` | 程序启动时自动把控制台输入/输出代码页切到 65001，解决中文乱码。 |
| `.gitignore` | 编辑器目录内部的忽略规则。 |

### 根目录文件

| 文件 | 说明 |
| --- | --- |
| `.gitignore` | 忽略 `*.exe`、`*.o`、`*.obj`、`*.ilk`、`*.pdb`、`*.stackdump` 等编译产物。 |
| `README.md` | 本说明文档。 |

## 编译与运行

### 方式一：VS Code

1. 用 VS Code 打开仓库根目录。
2. 打开任意 `.c` 或 `.cpp` 文件。
3. `Ctrl+Shift+B` 编译当前文件；`F5` 使用独立外部控制台调试；`Ctrl+Alt+N` 用 Code Runner 在独立 cmd 窗口运行。

Code Runner 和 F5 的调试配置都已经统一为 UTF-8，C 和 C++ 都可以直接使用。

### 方式二：Git Bash / 命令行

```bash
# 编译 C 文件（以数组与排序为例）
gcc -g -finput-charset=UTF-8 -fexec-charset=UTF-8 01-array-and-sort/index_two-dimension.c -o index_two-dimension.exe

# 运行 C 程序
./index_two-dimension.exe

# 编译 C++ 文件（以 Time 时钟为例）
g++ -g -finput-charset=UTF-8 -fexec-charset=UTF-8 00-cpp-oop/01-class-basics/clock_run.cpp -o clock_run.exe

# 运行 C++ 程序
./clock_run.exe
```

其他文件同理，把路径和文件名替换掉即可。

## 如何添加新的学习代码

1. C++ 基础练习放进 `00-cpp-oop/` 对应主题；数据结构练习放进 `01-04` 或后续 `05-tree`、`06-graph`。
2. 文件名建议写成 `结构_功能.c` / `结构_功能.cpp`，例如 `binary_tree_traverse.c`。
3. 每个源文件保持可以独立编译，包含自己的 `main` 函数。
4. 新增后同步更新本 README 的目录结构和文件说明。
5. 提交并推送：

```bash
git add .
git commit -m "feat: 新增 xxx"
git push
```

## 后续计划

- `05-tree`：二叉树、二叉搜索树、堆
- `06-graph`：邻接矩阵、邻接表、DFS/BFS
- `07-search-and-sort`：二分查找、快速排序、归并排序

## 说明

- `sequence_list.c` 目前是 0 字节的占位文件，后续补充内容。
- `class.cpp` 没有 `main`，`test4.cpp` 的 `pt` 数组未初始化，这两个仅作为草稿保留。
- 仓库早期误提交的 `test.exe` 已移除；根目录 `.gitignore` 已忽略所有编译产物。
- `.vscode` 配置已与桌面 `c_c++` 同步，统一 UTF-8，并保留独立控制台窗口。
- 代码中的注释主要用于个人学习记录，命名和写法会随着学习进度逐步规范。

## License

仅用于个人学习，未指定开源许可证。
