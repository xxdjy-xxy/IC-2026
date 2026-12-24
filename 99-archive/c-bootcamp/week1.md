# Week 1（Day 1–7）语法落地：从"知道"到"写得出"

> 📅 按 1.5h/天走时，**以 [schedule-1.5h.md](schedule-1.5h.md) 的日历为准**：它规定了每天做哪几题；本文件没进排期的题留到 12 月延伸包。
>
> 本周目标：把"我看过"变成"我写过"。每天 3–5 道题，全部自己从空白文件敲出来。
> 本周所有程序都是**单文件**，不需要建项目。
> 验收物写进 `work\d01` … `work\d07`，每完成一题就在 `schedule-1.5h.md` 打勾。

---

## Day 1 — 类型、输入输出、sizeof

**今天的技能点：** `printf` 格式符、`scanf` 的 `&`、整数除法陷阱、`sizeof` 的意义、`rand()`。

### 1.1 你好，编译器
`work\d01\hello.c`

输出你的学号、姓名拼音、专业，格式自定，要求有分隔线。**目的只是跑通"写 → 编译 → 运行"这条链路。**

```text
=========================
  Student : ZHANG SAN
  ID      : 2024xxxxxx
  Major   : Integrated Circuits
=========================
```

### 1.2 sizeof 探针 ★
`work\d01\sizeof_probe.c`

**先写下你的预测值**（写在注释里），再运行对照。打印这些类型的 `sizeof`：

`char` / `short` / `int` / `long` / `long long` / `float` / `double` / `int*` / `char*` / `char[10]`

然后回答（写在注释里）：
- `long` 和 `int` 在你的机器上一样大吗？换成 51 单片机会怎样？
- 指针为什么是 8 字节？换成 32 位编译器呢？

> 这个练习看着没用，其实是 Week 2 结构体对齐、Week 4 `uint32_t` 的地基。

### 1.3 华氏→摄氏换算表 ★
`work\d01\fc_table.c`

读入三个整数：起始华氏度、结束华氏度、步长，输出换算表，摄氏保留 1 位小数，右对齐。

```text
input : 0 100 20
output:
  F       C
  0      -17.8
 20       -6.7
 40        4.4
 60       15.6
 80       26.7
100       37.8
```

**这道题只考一个坑：** `C = 5/9*(F-32)` 在 C 里算出来永远是 0。为什么？怎么改？

### 1.4 猜数字 ★
`work\d01\guess.c`

程序用 `rand() % 100 + 1` 生成答案，循环读用户输入：

```text
input : 50
        Too small!
        75
        Too big!
        63
        Correct! You got it in 3 tries.
```

要求：
- 用 `srand(time(NULL))`，让每次运行答案不同（**不写这句，每次都一样，先自己试出来为什么**）
- 输入次数上限 7 次，超了告诉用户答案
- 用户输入 `0` 时退出

### 1.5 scanf 的坑（实验题）
`work\d01\scanf_trap.c`

按下面这样写，运行，观察发生了什么：

```c
int n;
char name[32];
scanf("%d", &n);
gets(name);          /* 或者 fgets */
printf("[%s]\n", name);
```

- 记录现象：`name` 读到的是空的吗？为什么？
- 修复它：在 `scanf` 后加 `while (getchar() != '\n');`（或者用 `%*c`），再说清楚每一步在干嘛。
- **顺便：** `gets` 在 C11 里已经删掉了，永远不要用。改用 `fgets(name, sizeof(name), stdin)`，然后手动去掉末尾的 `\n`。

### 1.6（进阶，做不完可跳）大小写与命令行动作
把 `hello.c` 改成从 `main` 的 `argc/argv` 读名字：`prog.exe Wu` 输出 `Hello, Wu`。Dev-C++ 里可以在「运行 → 参数」填；命令行则是先 `tools\build.bat work\d01\hello.c -NoRun` 编译，再手动运行 exe 并带参数。

### Day 1 验收标准
- [ ] 6 个文件都能编译运行，编译日志**零警告**
- [ ] 1.3 输出对齐、保留 1 位小数
- [ ] 能解释"为什么 `5/9` 等于 0"
- [ ] 能解释"为什么 `scanf` 后 `fgets` 读到空串"

### 今日必须写进错题本的一句话
> `scanf("%d", &n);` 里的 `&` 是必须的，因为它要的是**变量地址**，不是变量的值。

---

## Day 2 — 运算符与位运算

**今天的技能点：** 优先级、整数提升、有符号 / 无符号的坑、`& | ^ ~ << >>`。
> 你是集成电路专业的，今天的东西就是硬件，认真吃透，Week 4 直接受益。

### 2.1 bitops 库 ★
`work\d02\bitops.c`

实现这 5 个函数（**全部用 `unsigned int`**），并在 `main` 里做自测：

```c
unsigned set_bit   (unsigned x, int n);   /* 把第 n 位置 1 */
unsigned clear_bit (unsigned x, int n);   /* 把第 n 位清 0 */
unsigned toggle_bit(unsigned x, int n);   /* 把第 n 位取反 */
int      test_bit  (unsigned x, int n);   /* 第 n 位是 1 返回 1，否则 0 */
int      popcount  (unsigned x);          /* 二进制里 1 的个数 */
```

验收：
- `test_bit(set_bit(0, 7), 7) == 1`
- `popcount(0xFFFFFFFF) == 32`
- `popcount(0) == 0`
- `set_bit(x, 31)` 不崩、不对符号位出错

> 提示：`popcount` 先写笨办法（循环 32 次），再写 Brian Kernighan 法：`while (x) { x &= x - 1; n++; }`。想一想它为什么循环次数恰好等于 1 的个数。

### 2.2 打印二进制
`work\d02\print_bits.c`

`void print_bin(unsigned x)`，输出 `0000 0000 0000 0000 0000 0000 0000 1101` 这种格式（每 4 位一个空格）。用它把 2.1 的自测结果打出来看。

### 2.3 判断 2 的幂
`work\d02\is_pow2.c`

`int is_pow2(unsigned x)`，用**一行** `x & (x - 1)` 写完。注意 `x == 0` 必须是 0（`0 & -1 == 0`，会误判，想一想怎么处理）。

再想一个：怎么判断"是 2 的幂或者 0"？这在单片机里对应什么样的位图？

### 2.4 交换两个数，两种写法
`work\d02\swap.c`

- 版本 A：用临时变量
- 版本 B：异或
  ```c
  a ^= b; b ^= a; a ^= b;
  ```
- **然后做这个实验：** `swap_xor(&a, &a)` 会发生什么？为什么？写注释说明。
- 结论记下来：**异或交换在工程上是禁止使用的**（可读性差 + 这种自赋值 bug），只用来理解位运算。

### 2.5 有符号 / 无符号陷阱（必须搞懂）★
`work\d02\signed_trap.c`

写代码验证并解释这三件事，每条把"为什么"写进注释：

```c
unsigned a = 1;
int b = -1;
if (a > b) printf("1 > -1\n"); else printf("WTF\n");   /* 会走哪个分支？为什么？ */

char c = 200;                 /* 你的 char 是有符号还是无符号？ */
printf("%d\n", c);            /* 打印什么？ */

printf("%u\n", -1);           /* 打印 4294967295，为什么？ */
```

再补一个：
```c
for (unsigned i = 10; i >= 0; i--) { /* 会怎样？ */ }
```

> **这是 C 语言最经典的 bug 来源**，也是单片机里的常客（因为寄存器都是无符号的）。搞懂这一节，Day 4 的 `size_t` 和 Day 5 的二分查找才不会翻车。

### 2.6 循环左移
`work\d02\rotate.c`

`unsigned rotl(unsigned x, int n)`（n 取 0–31），把 32 位整体左移 n 位、移出去的高位补到低位。Day 16 的 CRC 要用它。

验收：`rotl(0x80000000, 1) == 0x00000001`，`rotl(0x12345678, 0) == 0x12345678`。

### Day 2 验收标准
- [ ] 2.1 的 5 个函数全部自测通过
- [ ] 能手算 `0b1011_0110 & 0b0000_1111`、`|`、`^`、`~`
- [ ] 能讲清 `a > b` 那个陷阱（整型提升 + 无符号转换规则）
- [ ] 知道 `char` 在你的机器上是否有符号（用 `CHAR_MIN` 验证）

---

## Day 3 — 分支与循环

**今天的技能点：** 三种循环的选择、`break`/`continue`、穷举思想、循环不变式、整数溢出。

### 3.1 埃氏筛素数 ★
`work\d03\sieve.c`

求 100000 以内所有素数，输出**个数**和**最大的 10 个**。

```text
count = 9592
last 10: 99877 99881 99901 99907 99923 99929 99961 99971 99989 99991
```

要求：
- 用 `int is_prime[N]` 或 `char` 数组做筛子
- 外层循环只到 `sqrt(N)`
- 用 `clock()` 计时，看它跑多少毫秒

### 3.2 九九乘法表
`work\d03\table99.c`

```text
1x1=1
1x2=2  2x2=4
1x3=3  2x3=6  3x3=9
...
```
要求每列对齐（用 `%-6d` 或 `%4d` 调）。

### 3.3 水仙花数
`work\d03\narcissus.c`

100–999 之间各位立方和等于本身的数（153、370、371、407）。用 `/` 和 `%` 拆位。

### 3.4 百钱买百鸡
`work\d03\chicken.c`

公鸡 5 文、母鸡 3 文、小鸡 3 只 1 文，100 文买 100 只，各多少？三重循环先写出来，再优化成两重。

### 3.5 阶乘求和（溢出现场）★
`work\d03\factorial_sum.c`

求 `1! + 2! + ... + n!`，n 从 1 到 20，输出每项和总和。

**故意用 `int` 存**，找出两个节点：**哪一项开始算错**、**哪一项开始变成负数**——这两个不是同一项。再改用 `unsigned long long` 重写，看能撑到第几项。

> 这题的意义：**单片机里几乎所有变量都是有限位宽的**，溢出不是"理论问题"，是你以后调三天的 bug。

### 3.6 菱形图案
`work\d03\diamond.c`

输入奇数 n（如 7），输出 n 行菱形。用嵌套循环，别用 `printf` 硬拼空格（那样不算学会循环）。

### Day 3 验收标准
- [ ] 筛法 10 万以内 1 秒内跑完，结果 9592 个
- [ ] 能把 3.1 的 `for` 改写成 `while` 和 `do-while`，并说清三者区别
- [ ] 能解释 `13!` 在 `int` 里为什么是错的
- [ ] 3.4 的优化版能说明"为什么少了一层循环"

---

## Day 4 — 函数与递归

**今天的技能点：** 值传递（C 只有值传递！）、栈帧、递归三要素、递归 vs 迭代的取舍。

### 4.1 汉诺塔 ★
`work\d04\hanoi.c`

`int hanoi(int n, char from, char to, char via)`：打印每一步，**返回步数**。

```text
input : 3
output:
  Move disk 1: A -> C
  ...
  total moves = 7
```

验证：`hanoi(n)` 的返回值恒等于 `2^n - 1`。**用手画出 n=3 时的递归调用树**（拍照或画在纸上，这道题的图比代码重要）。

### 4.2 阶乘的两种写法
`work\d04\factorial.c`

递归版 + 迭代版，n = 20 用 `unsigned long long`。加一个断言：n > 20 时打印 "too big"。

### 4.3 斐波那契三连 ★
`work\d04\fib.c`

- `fib1`：朴素递归（慢）
- `fib2`：记忆化递归（用一个全局数组缓存）
- `fib3`：迭代（最快）

用 `clock()` 分别算 `fib(35)`，打印三者耗时。**回答：为什么 fib1 慢得离谱？**（画出 fib(5) 的调用树，数一数 fib(2) 被算了几次）

> 这个实验是为了让你**亲身感受**"递归不是免费的"，以后写单片机代码时你就会本能地避开深递归（单片机的栈只有几 KB）。

### 4.4 gcd 与 lcm
`work\d04\gcd.c`

递归版欧几里得 + 迭代版，再求 lcm（注意 `a*b` 会溢出，要先除后乘）。

### 4.5 递归进制转换 ★
`work\d04\base_convert.c`

`void print_base(unsigned n, int base)`，用递归把十进制 n 按 base（2–16）打印出来。**不许用数组暂存**，靠递归的"回溯"天然逆序。

```text
print_base(255, 16)  ->  0xFF  (或 FF)
print_base(10, 2)    ->  1010
```

### 4.6 递归处理数组
`work\d04\recursion_array.c`

`int sum_rec(int *a, int n)`、`int max_rec(int *a, int n)`，用递归写。然后想：**这两个用递归有什么好处？**（答案：没有。为什么要练？为了理解"递归可以处理任意长度"，以及 `a` 退化成指针这件事——Week 2 会用上）

### Day 4 验收标准
- [ ] 4.1 能默画 n=3 的调用树
- [ ] 能说清"为什么 C 里 `void swap(int a, int b)` 一定失败"（这直接通向 Day 8）
- [ ] fib(35) 三个版本耗时差至少 100 倍
- [ ] 4.5 能解释"为什么递归天然就是逆序输出"

---

## Day 5 — 数组与排序

**今天的技能点：** 数组遍历、排序三件套、二分查找、二维数组、`size_t` 的正确用法。

### 5.1 排序三件套 ★
`work\d05\sort.c`

```c
void bubble_sort(int *a, int n);
void selection_sort(int *a, int n);
void insertion_sort(int *a, int n);
```

要求：
- 生成 100000 个随机数，分别用三种排序，`clock()` 计时并打印
- 加一个"打印前 10 个 + 后 10 个"的检查函数
- 加一个 `is_sorted()` 断言，排序后必须为真

观察：冒泡和插入谁快？为什么插入排序在"几乎有序"的数组上特别快？（造一个只有 10 个元素错位的数组测一下）

### 5.2 二分查找 ★
`work\d05\bsearch.c`

`int my_bsearch(const int *a, int n, int key)`，返回下标，找不到返回 -1。

三个必须处理的边界（**每个都要写测试**）：
- 空数组（n = 0）
- 只有 1 个元素
- key 比最小值还小 / 比最大值还大

**坑：** `mid = (lo + hi) / 2` 在 lo、hi 都很大时会溢出。改用 `lo + (hi - lo) / 2` 并说明原因。

### 5.3 学生成绩统计 ★
`work\d05\grades.c`

读入 n 个成绩（0–100），输出：

```text
count   = 10
mean    = 76.30
max     = 98
min     = 51
median  = 78.50
stddev  = 12.41
```

中位数要先排序（用你写的排序）。要求：非法分数（>100 或 <0）跳过并计数，最后提示 `skipped 2 invalid`。

### 5.4 二维数组：转置与乘法
`work\d05\matrix.c`

- `void transpose(int a[3][3])` 原地转置
- `void matmul(int a[3][3], int b[3][3], int c[3][3])`
- 打印矩阵用对齐格式

### 5.5 前缀和
`work\d05\prefix_sum.c`

给一个长度 n 的数组，做 m 次区间查询 `[l, r]` 的和。先写暴力版（O(nm)），再用前缀和（O(n+m)），计时对比。**这是你第一次体会"算法优化"的感觉。**

### Day 5 验收标准
- [ ] 10 万个数排序，最快的那种 < 0.1 秒
- [ ] `is_sorted` 断言从来没失败过
- [ ] 二分查找 3 种边界都测过
- [ ] 能解释 `size_t` 和 `int` 混用为什么危险（回到 Day 2 的坑）

---

## Day 6 — 字符串

**今天的技能点：** `'\0'`、`char[]` vs `char*`、标准库函数的实现、缓冲区溢出、`fgets`。

> 单片机里的串口、AT 指令、JSON 解析，全是字符串处理。今天手写的东西你以后会天天用。

### 6.1 手写 4 个字符串函数 ★
`work\d06\my_string.c`

```c
size_t my_strlen(const char *s);
char  *my_strcpy(char *dst, const char *src);
char  *my_strcat(char *dst, const char *src);
int    my_strcmp(const char *a, const char *b);
```

**不许调用标准库的同名函数。** 然后用 `strlen/strcpy/strcmp` 交叉验证你的实现（同一个程序里都调，比对结果）。

思考并写注释：
- `my_strlen` 为什么不把 `'\0'` 算进去？
- `my_strcmp` 为什么返回 `int` 而不是 `bool`？返回的差值是 `a[i] - b[i]` 还是 `1/-1`？
- `my_strcpy` 的返回值有什么用？（提示：支持 `strcpy(dst2, strcpy(dst1, src))` 这种链式）

### 6.2 atoi 与 itoa ★
`work\d06\atoi_itoa.c`

```c
int  my_atoi(const char *s);                          /* 处理前导空格、正负号 */
char *my_itoa(int value, char *buf, int base);        /* 支持 2-16 进制 */
```

`my_atoi` 要能处理：`"   -123abc"` → `-123`，`"abc"` → `0`，`"+42"` → `42`，`""` → `0`。
`my_itoa` 要能处理负数和 0，缓冲区由调用者提供（**不许用 malloc**）。

### 6.3 单词计数
`work\d06\words.c`

用 `fgets` 读最多 100 行，统计：总单词数、最长单词（打印出来）、平均长度。分隔符为空格和标点。

### 6.4 回文与反转 ★
`work\d06\palindrome.c`

- `void reverse(char *s)` 原地反转
- `int is_palindrome(const char *s)` 忽略大小写、忽略非字母数字字符
  `"A man, a plan, a canal: Panama"` → 1

### 6.5 删除字符 + 大小写转换
`work\d06\filter.c`

`void remove_char(char *s, char c)`（原地，要求 O(n)、不加数组）
`void to_upper(char *s)` / `void to_lower(char *s)`

### 6.6 缓冲区溢出（安全实验）
`work\d06\overflow.c`

写一个 `char buf[8]`，用 `strcpy` 拷入 20 个字符，运行看会发生什么（可能崩溃、可能不崩但内存被踩）。然后在注释里写：**为什么工程上要用 `snprintf` / `strncpy`，它们的坑又是什么？**

> 单片机里栈溢出是最常见的死机原因，这段代码你以后写驱动时一定会想起。

### Day 6 验收标准
- [ ] 4 个字符串函数与库函数结果完全一致（含空串、单字符、长串）
- [ ] `my_atoi` 5 种边界全过
- [ ] 能解释 `char *s = "abc"; s[0] = 'A';` 为什么崩溃
- [ ] 知道 `sizeof("abc")` 和 `strlen("abc")` 差多少

---

## Day 7 — 周测 1

**规则：限时 90 分钟，不许查资料，不许看前面的代码。** 写完自己对答案，错题手写进 `log.md`。

放在 `work\d07\` 下，每题一个文件。

| # | 题目 | 分值 |
|---|---|---|
| 1 | 输入 n（1–20），输出杨辉三角 | 10 |
| 2 | 判断素数，要求用 `sqrt` 优化 | 10 |
| 3 | 求两数 gcd 和 lcm（不许溢出） | 10 |
| 4 | 输入数字字符串，转 int 并逆序输出各位 | 10 |
| 5 | 统计一段英文中各字母出现次数（忽略大小写） | 10 |
| 6 | 冒泡排序，输出每一轮排序后的数组 | 10 |
| 7 | 输出 1000 以内所有完数（真因子之和等于自身） | 10 |
| 8 | 输入年月日，输出是这一年第几天（含闰年） | 10 |
| 9 | 3×3 矩阵转置并打印 | 10 |
| 10 | 用递归求 1!+2!+...+n!（n ≤ 15） | 10 |

**判分：**
- ≥ 80 分：Week 2 正常推进
- 60–79 分：Week 2 每天多加 1 道洛谷入门题
- < 60 分：**Week 1 重做一遍**，别硬上 Week 2。指针是建立在这一周的基础上的，地基不稳越往后越痛苦。

**周测后必做：** 把每道错题的正确写法**从空白重写一遍**，这次可以查资料，但必须重写。
