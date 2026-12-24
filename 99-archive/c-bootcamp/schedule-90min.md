# C 语言 30 天 · 1.5 小时课卡（2 小时版引用）

> ⚠️ **实际进度看 [schedule-2h.md](schedule-2h.md)（每天 2 小时、53 道 OJ）。**
> 本文件保留为 **Day 1–30 概念课卡和实验细节**，不再作为每日打卡表。
>
> **2026-11-02（周一）→ 2026-12-01（周二）**  
> **12 月 2 日开始 51 单片机。**  
> 每天 90 分钟：约 70 分钟动手写代码/调试，15 分钟学新点，5 分钟复盘。  
> **路径约定（11/3 起）：所有代码统一放 `work/d01/`，和 `hello.c`、`sizeof_probe.c` 同目录。**  
> 课卡里的 `work/dNN/` 只表示“第几天”，实际都放 `d01`，文件名不变。  
> 旧的 1h / 2h 表已归档，不再作为打卡依据。  
> 环境已验证：GCC 4.9.2、GDB 7.8.1、C11 模式、64 位指针（8 字节）。

---

## 0. 先把目标说清楚

**30 天 × 1.5 小时 = 45 小时，仍然做不到“精通 C”。** 真正精通 C 需要 2–3 年，里面一半是工程经验。

这 45 小时能做到的是下面 5 条，**这就是本计划的“较为精通”**：

| # | 30 天后你能做到 | 怎么验收 |
|---|---|---|
| 1 | 从空白写出 100–200 行单文件程序，零警告 | 每天的交稿 + Day 30 总测 |
| 2 | 指针、数组、字符串、结构体不混，能画内存图 | Day 14 盲写 + 口述 |
| 3 | 手写位操作、寄存器读改写、`volatile`、状态机、环形缓冲 | Day 22–29 的实验 |
| 4 | 独立 AC 20 道以上 OJ，会自己造边界测试 | OJ 记录 + `work/` |
| 5 | 会用调试器/`printf` 定位 bug，不靠猜 | Day 19 三个 bug + 周测 |

**做不到的**：链表、文件 I/O、动态内存工程、`qsort` 深入、复杂算法。这些和 51/32 的第一年关系不大，已经砍掉，放到寒假延伸包。

**判断学会的唯一标准：关掉资料，从空白写出来还能对。** 看过、看懂、抄过，都不算。

---

## 1. 每天 90 分钟怎么切

| 时段 | 干什么 | 规则 |
|---|---|---|
| 0–5 min | **闭卷重写**昨天错的一个函数/一段代码 | 不看昨天文件，写不出就写伪代码 |
| 5–20 min | **今日一课**：只看今天用得上的 2–3 个点 | 不系统看视频，不从头读书 |
| 20–50 min | **OJ 一题**：限时 30 分钟 | 卡 15 分钟看提示；看完关掉重写 |
| 50–75 min | **底层实验**：OJ 判不了的东西 | 指针/位运算/结构体/状态机/环形缓冲 |
| 75–85 min | **加练**：重写、补边界、看汇编 | 首选“关掉代码从空白重写今天的 OJ”，不盲目加新题 |
| 85–90 min | **三行复盘**写进 `log.md` | 现象 / 真正原因 / 下次怎么避免 |

### 多出来的 30 分钟怎么用（不要用来刷视频）

优先级从高到低：

1. **OJ 没 AC**：用加练时间定位第一个错误，写清“输入是什么、期望是什么、实际是什么”，不重写。
2. **OJ 已 AC**：关掉代码，从空白重写一遍；写完再对照，找出“第二次还是卡住”的那一行。
3. **实验没做完**：加练时间全部给实验，OJ 重写顺延到明天热身。
4. **都做完了**：给今天的 OJ 补 3 组边界输入（0、负数、极大值/超长），或者把关键函数改成指针版/加 `const`。

> 1.5 小时不是“多刷一道题”，而是**把同一道题写两遍、把边界测透**。这比多 AC 一道新题更接近“较为精通”。

### 今天只剩 45 分钟

做：**5 分钟重写 + 30 分钟 OJ + 10 分钟复盘**。底层实验和加练顺延，不补债。

### 今天只剩 30 分钟

只做：**5 分钟重写 + 20 分钟 OJ + 5 分钟复盘**。底层实验顺延到第二天，**不许第二天做两倍补债**。

### 今天完全没时间

打开昨天的代码看 5 分钟，写一行注释“明天先改哪里”。**保持不断线，比多做一题重要。**

### 三条铁律（每份代码都按这个判）

1. **编译零警告**（`-Wall -Wextra`）。
2. **正常输入结果对**。
3. **异常输入不崩**：0、负数、极大值、EOF、非法字符、超长输入。

### OJ 五条规矩

1. WA 先查：输出格式、多组输入、整数除法、数组开小、变量没初始化。
2. 一题最多 30 分钟；到点没 AC 就存代码、写一句卡在哪，明天再看。
3. 过了不算完：代码复制回 `work/d01/题号_名字.c`。
4. 题解只看思路，不看代码；看完关掉，从空白重写。
5. **不把整题丢给 AI 生成。** AI 可以用来解释一个概念、指出一行的问题；整题代码必须你自己敲。

### 今天不要做的事

- 不刷视频课，不从头读《C Primer Plus》。
- 不碰链表、文件、`malloc` 工程、`qsort` 深入。
- 不抄 `starters/` 里的测试当答案。
- 不为了打卡熬夜；连续 6 天完成，第 7 天可以只做 30 分钟复盘。

---

## 2. 30 天总表

> 每天的交稿都在 `work/d01/`。OJ 题号来自 [dotcpp 题库](https://www.dotcpp.com/oj/problemset/)，提交选 **C / GCC**。  
> 题量仍是每天 1 道 OJ；多出的 30 分钟优先用来**重写、补边界、把实验做完整**，不盲目加新题。

| Day | 日期 | 今日一课 | OJ | 今天交什么 | ✓ |
|---|---|---|---|---|---|
| 1 | 11/2 一 | 环境、`printf`/`scanf`、`sizeof` | [1001](https://www.dotcpp.com/oj/problem1001.html) + [1005](https://www.dotcpp.com/oj/problem1005.html) | `hello.c`、`sizeof_probe.c` | ☑ |
| 2 | 11/3 二 | 类型、整数除法、溢出、有符号/无符号 | [1040](https://www.dotcpp.com/oj/problem1040.html) | `limits.c` | ☑ |
| 3 | 11/4 三 | 位运算、掩码、移位 | [1013](https://www.dotcpp.com/oj/problem1013.html) | `bitops.c`、`print_bits.c` | ☐ |
| 4 | 11/5 四 | 分支、循环、边界、循环不变式 | [1017](https://www.dotcpp.com/oj/problem1017.html) | `factorial_sum.c` | ☐ |
| 5 | 11/6 五 | 函数、值传递、递归三要素 | [1027](https://www.dotcpp.com/oj/problem1027.html) | `swap.c`、`factorial.c` | ☐ |
| 6 | 11/7 六 | 数组、二分查找、`size_t` | [1024](https://www.dotcpp.com/oj/problem1024.html) | `bsearch.c`、`matrix.c` | ☐ |
| 7 | 11/8 日 | **周测 1 + 复盘** | [1020](https://www.dotcpp.com/oj/problem1020.html) | `test1/` 5 题 | ☐ |
| 8 | 11/9 一 | 字符串、`'\0'`、`fgets` | [1031](https://www.dotcpp.com/oj/problem1031.html) | `my_string.c` | ☐ |
| 9 | 11/10 二 | 字符串函数、缓冲区溢出 | [1032](https://www.dotcpp.com/oj/problem1032.html) | `strcat_cmp.c`、`overflow.c` | ☐ |
| 10 | 11/11 三 | `atoi` / `itoa`、进制转换 | [1034](https://www.dotcpp.com/oj/problem1034.html) | `atoi_itoa.c` | ☐ |
| 11 | 11/12 四 | 指针本质、步长、`swap` | [1048](https://www.dotcpp.com/oj/problem1048.html) | `probe.c`、`swap_ptr.c` | ☐ |
| 12 | 11/13 五 | 指针 × 数组、退化、多返回值 | [1045](https://www.dotcpp.com/oj/problem1045.html) | `decay.c`、`stats.c` | ☐ |
| 13 | 11/14 六 | `*p++`、`const`、野指针/悬垂指针 | [1031](https://www.dotcpp.com/oj/problem1031.html)（指针重写） | `star_ops.c`、`danger.c` | ☐ |
| 14 | 11/15 日 | **周测 2：指针** | [1046](https://www.dotcpp.com/oj/problem1046.html) | `test2/` 5 题 | ☐ |
| 15 | 11/16 一 | 结构体、`typedef`、结构体指针 | [1049](https://www.dotcpp.com/oj/problem1049.html) | `student.c` | ☐ |
| 16 | 11/17 二 | 内存对齐、`union`、字节序、位域 | [1044](https://www.dotcpp.com/oj/problem1044.html) | `align.c`、`endian.c` | ☐ |
| 17 | 11/18 三 | 函数指针、表驱动 | [1035](https://www.dotcpp.com/oj/problem1035.html) | `calc_table.c` | ☐ |
| 18 | 11/19 四 | 多文件、`static`/`extern`、宏 | [1036](https://www.dotcpp.com/oj/problem1036.html) | `sort_project/` | ☐ |
| 19 | 11/20 五 | 调试器、防御式编程、`assert` | [1042](https://www.dotcpp.com/oj/problem1042.html) | `find_bug/` | ☐ |
| 20 | 11/21 六 | 内存四区、`malloc` 为什么慎用 | [1012](https://www.dotcpp.com/oj/problem1012.html) | `zones.c`、`why_no_malloc.md` | ☐ |
| 21 | 11/22 日 | **周测 3 + 毕设接口设计** | [1047](https://www.dotcpp.com/oj/problem1047.html) | `test3/`、`project.h` | ☐ |
| 22 | 11/23 一 | 寄存器读改写、位操作工程化 | [1018](https://www.dotcpp.com/oj/problem1018.html) | `regs.c` | ☐ |
| 23 | 11/24 二 | `volatile`、`stdint.h`、定点数 | [1019](https://www.dotcpp.com/oj/problem1019.html) | `spin.c`、`fixed.c` | ☐ |
| 24 | 11/25 三 | 结构体映射寄存器、GPIO/BSRR | [1021](https://www.dotcpp.com/oj/problem1021.html) | `gpio_sim.c` | ☐ |
| 25 | 11/26 四 | 状态机、按键消抖 | [1029](https://www.dotcpp.com/oj/problem1029.html) | `debounce.c` | ☐ |
| 26 | 11/27 五 | 环形缓冲、空/满、回绕 | [1025](https://www.dotcpp.com/oj/problem1025.html) | `ringbuf.c` | ☐ |
| 27 | 11/28 六 | 环形缓冲 + 串口按行解析 | [1026](https://www.dotcpp.com/oj/problem1026.html) | `uart_sim.c` | ☐ |
| 28 | 11/29 日 | CRC8、帧格式、打包/解包 | [1033](https://www.dotcpp.com/oj/problem1033.html) | `crc8.c`、`frame.c` | ☐ |
| 29 | 11/30 一 | 协议解析状态机 + 5 种恶劣输入 | [1039](https://www.dotcpp.com/oj/problem1039.html) | `protocol.c` | ☐ |
| 30 | 12/1 二 | **总测 + 51 路线** | — | `test4/` 6 题 + 口述 | ☐ |

**统计：30 道 OJ（Day 1 两题）+ 4 次周测/总测 + 每天都有的底层实验。** 平均每天 1 题，不贪多。

---

## 3. 30 张课卡

### Day 1 · 11/2 一 · 环境 + I/O + `sizeof`

**今日一课**
- `printf` 的格式符和宽度：`%d`、`%u`、`%f`、`%c`、`%s`、`%p`；`sizeof` 的结果先转 `(unsigned)` 再用 `%u`（GCC 4.9 + Windows 老运行库对 `%zu` 支持不稳）。
- `scanf` 要的是**地址**，所以基本类型要加 `&`；字符串数组名本身是地址，不加 `&`。
- `sizeof` 是**编译期**的字节数，不是字符串长度；`sizeof(char[10])` 是 10。

**OJ**
- [1001 第一个HelloWorld程序](https://www.dotcpp.com/oj/problem1001.html)：先跑通提交链路。
- [1005 温度转换](https://www.dotcpp.com/oj/problem1005.html)：注意整数除法和输出格式。

**动手**
- `work/d01/hello.c`：把你的学号、姓名拼音、专业用框线对齐输出，五行必须同宽。
- `work/d01/sizeof_probe.c`：先在手写预测值，再打印 `char/short/int/long/long long/float/double/int*/char*/char[10]` 的 `sizeof`。
- 回答：`long` 和 `int` 一样大吗？指针为什么是 8 字节？换成 51 会怎样？

**过关**
- 两题 OJ AC，代码存进 `work/d01/`。
- 能解释 `5/9` 为什么等于 0。
- 能说出 `sizeof(char[10])` 和 `sizeof(char*)` 的区别。

---

### Day 2 · 11/3 二 · 类型、表达式、溢出

**今日一课**
- `int`、`unsigned`、`char` 的位宽和符号性；`char` 是否有符号由实现决定。
- 整数除法向零截断；`%` 的符号跟被除数走。
- 有符号溢出是未定义行为；无符号溢出按 \(2^n\) 回绕。
- 整型提升：`unsigned` 和 `int` 混用，`-1` 可能变成很大的正数。

**OJ**
- [1040 实数的打印](https://www.dotcpp.com/oj/problem1040.html)：注意小数点位数和格式。

**动手**
- `work/d01/limits.c`：打印 `INT_MAX`、`INT_MIN`、`UINT_MAX`、`CHAR_MIN`；先预测再运行。
- 写四段并解释：`INT_MAX + 1`、`-1 < 0U`、`5/9`、`5.0/9`。
- 用 `-Wall -Wextra` 编译，把警告抄进注释。

**过关**
- 能解释 `-1 < 0U` 为什么可能为假。
- 能说出“有符号溢出”和“无符号回绕”不是一回事。

---

### Day 3 · 11/4 三 · 位运算

**今日一课**
- `& | ^ ~ << >>` 的真值表和优先级；掩码 `mask` 的用法。
- 置位 `x |= (1u << n)`、清位 `x &= ~(1u << n)`、取反 `x ^= (1u << n)`、测试 `(x >> n) & 1u`。
- 移位量不能大于等于位宽；左移负数/溢出是未定义行为。

**OJ**
- [1013 Sn的公式求和](https://www.dotcpp.com/oj/problem1013.html)：循环和整数运算，先热身。

**动手**
- `work/d03/bitops.c`：实现 `set_bit / clear_bit / toggle_bit / test_bit / popcount`，全部用 `unsigned`。
- `work/d03/print_bits.c`：每 4 位一个空格打印 32 位。
- 验收：`popcount(0xFFFFFFFF) == 32`、`popcount(0) == 0`、`set_bit(0, 31)` 不崩。
- 再用 Brian Kernighan 法写一遍 `popcount`：`while (x) { x &= x - 1; n++; }`。

**过关**
- 能手算 `0b1011_0110 & 0b0000_1111`、`|`、`^`、`~`。
- 能说出 `x & (x - 1)` 消掉的是哪一位。

---

### Day 4 · 11/5 四 · 分支、循环、边界

**今日一课**
- `for` / `while` / `do-while` 的选择；`break` 和 `continue` 的区别。
- 循环不变式：每一轮开始时，什么条件必须为真。
- 无符号循环变量倒序是陷阱：`for (unsigned i = 10; i >= 0; i--)` 死循环。
- off-by-one：`< n` 还是 `<= n`，用边界值 0、1、n-1、n 测。

**OJ**
- [1017 完数的判断](https://www.dotcpp.com/oj/problem1017.html)：枚举 + 因子求和。

**动手**
- `work/d04/factorial_sum.c`：求 \(1!+2!+\cdots+n!\)，先用 `int` 找出“哪一项开始错”“哪一项开始变负”，再换 `unsigned long long`。
- 再用 `while` 和 `do-while` 各写一遍求和，比较三者。
- 回答：`13!` 在 32 位 `int` 里为什么错？

**过关**
- 能解释两个节点为什么不是同一项。
- 能把一个 `for` 正确改成 `while`，边界不差一。

---

### Day 5 · 11/6 五 · 函数、值传递、递归

**今日一课**
- C 只有**值传递**；传指针也是把地址的值拷一份。
- 栈帧：每次调用都有自己的局部变量；递归太深会栈溢出。
- 递归三要素：出口、规模缩小、调用自己。
- 递归不是免费的；单片机的栈只有几 KB。

**OJ**
- [1027 自定义函数处理最大公约数与最小公倍数](https://www.dotcpp.com/oj/problem1027.html)。

**动手**
- `work/d05/swap.c`：写 `bad_swap(int a, int b)` 和 `swap(int *a, int *b)`，打印地址证明为什么一个失败。
- `work/d05/factorial.c`：递归版 + 迭代版，`n=20` 用 `unsigned long long`。
- 用递归写 `gcd`，再写迭代版，比较。

**过关**
- 能解释 `bad_swap` 为什么什么都没改。
- 能画出 `factorial(4)` 的调用栈（4 层）。

---

### Day 6 · 11/7 六 · 数组、二分、`size_t`

**今日一课**
- 数组是一段连续内存；`a[i]` 等价于 `*(a + i)`。
- 数组下标越界不会自动报错，可能改坏别的变量。
- 二分查找的前提是**有序**；`mid = lo + (hi - lo) / 2` 防止 `lo + hi` 溢出。
- `size_t` 是无符号的，和 `int` 混用要小心。

**OJ**
- [1024 矩阵对角线求和](https://www.dotcpp.com/oj/problem1024.html)：二维数组和边界。

**动手**
- `work/d06/bsearch.c`：`int my_bsearch(const int *a, int n, int key)`，必须测 4 种边界：空数组、1 个元素、比最小还小、比最大还大。
- `work/d06/matrix.c`：3×3 矩阵转置并打印。
- 写 `is_sorted`，排序/查找后自检。

**过关**
- 4 种边界全过。
- 能解释 `mid = (lo + hi) / 2` 什么时候溢出。

---

### Day 7 · 11/8 日 · 周测 1 + 复盘

**规则**：60 分钟，不许查资料，不许看前面代码；OJ 20 分钟；复盘 10 分钟。

**周测 5 题**（`work/d07/test1/`）
1. 输入 `n`，输出 \(1!+2!+\cdots+n!\)（`n ≤ 20`，用 `unsigned long long`）。
2. 写 `set_bit / clear_bit / toggle_bit / test_bit / popcount`。
3. 递归写 `gcd(a,b)`，再写 `lcm`（先除后乘，防溢出）。
4. 写二分查找，测 4 种边界。
5. 在注释里回答：`5/9` 为什么是 0？`13!` 为什么错？

**OJ**
- [1020 猴子吃桃的问题](https://www.dotcpp.com/oj/problem1020.html)：倒推/递归，20 分钟。

**复盘**
- 把错得最狠的 1 题从空白重写。
- 在 `log.md` 写：哪题卡最久、真正原因、下周改什么。

**过关**：5 题对 4 题。≤3 题，只重做 Day 2–6 里对应的那一天，不要整周重来。

---

### Day 8 · 11/9 一 · 字符串基础

**今日一课**
- 字符串是 `char` 数组，以 `'\0'` 结尾；`strlen` 不算 `'\0'`，`sizeof` 算。
- `char s[] = "abc"` 可改；`char *s = "abc"` 指向只读字面量，改会崩。
- `fgets(buf, sizeof(buf), stdin)` 会保留 `'\n'`，要手动去掉。
- `scanf("%s", buf)` 没有宽度限制会溢出；至少写 `%31s`。

**OJ**
- [1031 自定义函数之字符串反转](https://www.dotcpp.com/oj/problem1031.html)。

**动手**
- `work/d08/my_string.c`：手写 `my_strlen`、`my_strcpy`，不许调用库函数。
- 测空串、单字符、长串；与库函数结果对比。
- 写 `fgets` 读一行并去掉换行的小程序。

**过关**
- 能说出 `sizeof("abc")` 和 `strlen("abc")` 差多少。
- 能解释 `char *s = "abc"; s[0] = 'A';` 为什么危险。

---

### Day 9 · 11/10 二 · 字符串函数与缓冲区

**今日一课**
- `strcmp` 返回的是差值，不是 `1/-1`；`strcpy` 返回 `dst` 以支持链式调用。
- 任何写缓冲区的函数都要带**容量**；`strncpy` 不保证 `'\0'`，`snprintf` 返回“想写多长”。
- `gets` 已从 C11 删除，永远不用。

**OJ**
- [1032 自定义函数之字符串连接](https://www.dotcpp.com/oj/problem1032.html)。

**动手**
- `work/d09/strcat_cmp.c`：手写 `my_strcat`、`my_strcmp`，与库函数对比。
- `work/d09/overflow.c`：`char buf[8]` 用 `strcpy` 拷 20 字节，观察现象；再用 `snprintf` 写安全版。
- 注释里写：为什么工程上必须带 `size` 参数？

**过关**
- 能解释 `strcmp` 返回值为什么是 `int`。
- 能说出 `strncpy` 的两个坑：不补 `'\0'`、长度语义反直觉。

---

### Day 10 · 11/11 三 · `atoi` / `itoa` / 进制

**今日一课**
- `atoi` 要跳前导空格、处理正负号、遇到非数字停止；溢出行为未定义。
- `itoa` 不是标准 C 函数，必须自己写；缓冲区由调用者提供。
- 进制转换：取余得到最低位，倒序输出；负数先转成幅值，注意 `INT_MIN` 直接取负会溢出，用 `long long` 或先转无符号。

**OJ**
- [1034 自定义函数之数字分离](https://www.dotcpp.com/oj/problem1034.html)。

**动手**
- `work/d10/atoi_itoa.c`：实现 `my_atoi` 和 `my_itoa(int v, char *buf, int base)`。
- 测：`"   -123abc"`、`"+42"`、`""`、`"abc"`、`0`、`INT_MIN`、base 2/8/10/16。
- 不许用 `malloc`，缓冲区由调用者给。

**过关**
- 7 组边界全过。
- 能解释为什么 `my_itoa` 要先反转再输出。

---

### Day 11 · 11/12 四 · 指针本质

**今日一课**
- 指针是存地址的变量；类型决定**解引用读几个字节**和**加 1 跳几个字节**。
- `&` 取地址，`*` 解引用；`NULL` 表示不指向任何对象。
- 指针大小和机器有关：本机 8 字节；51 上通常是 1–3 字节（看存储区）。

**OJ**
- [1048 自定义函数之字符串拷贝](https://www.dotcpp.com/oj/problem1048.html)：尝试用指针写，不用 `[]`。

**动手**
- `work/d11/probe.c`：打印 `int/char/double` 变量和指针的地址，以及 `pi+1`、`pc+1`、`pd+1` 与基址的字节差。
- `work/d11/swap_ptr.c`：`swap(int *a, int *b)`，打印 `a`、`b` 的地址证明指向 `x`、`y`。
- 画一张内存图：变量名 / 地址 / 值 / 指向谁。

**过关**
- 能解释 `pi+1` 加 4 字节、`pc+1` 加 1 字节、`pd+1` 加 8 字节。
- 能说出“指针类型决定步长”这句话的意思。

---

### Day 12 · 11/13 五 · 指针 × 数组

**今日一课**
- 数组名在大多数表达式里退化成首元素指针；`sizeof(arr)` 和 `sizeof(参数)` 不一样。
- `a[i]`、`*(a+i)`、`*(i+a)` 等价；`&a` 的类型是“数组指针”，`&a+1` 跳整个数组。
- 函数里 `int a[]` 其实就是 `int *a`，必须另传长度。
- 用指针参数带回多个结果：`stats(a, n, &min, &max, &avg)`。

**OJ**
- [1045 自定义函数之整数处理](https://www.dotcpp.com/oj/problem1045.html)：数组 + 函数。

**动手**
- `work/d12/decay.c`：在 `main` 和函数里分别打印 `sizeof(arr)`，解释差异；打印 `arr`、`&arr`、`&arr+1` 的地址。
- `work/d12/stats.c`：实现 `stats`，通过指针带回 min/max/avg。

**过关**
- 能一句话解释两个 `sizeof` 为什么不同。
- 能写出“指针 + 长度”的函数接口。

---

### Day 13 · 11/14 六 · 指针 × 字符串、`const`、未定义行为

**今日一课**
- `*p++`、`(*p)++`、`*++p`、`++*p` 四个动作，先预测再运行。
- `const int *p`：指向的内容不能改；`int * const p`：指针本身不能改；`const int * const p`：都不能改。
- 野指针（未初始化）、悬垂指针（指向已释放/局部变量）、空指针解引用，都是未定义行为。
- `-Wall` 会帮你抓“返回局部变量地址”这类问题。

**OJ**
- [1031 字符串反转](https://www.dotcpp.com/oj/problem1031.html)：这次**只用指针**重写，不许出现 `[` `]`。

**动手**
- `work/d13/star_ops.c`：先写预测值，再运行对照；每个结果写一行注释。
- `work/d13/const.c`：四种 `const` 各写一段，故意违规，把 GCC 报错抄进注释。
- `work/d13/danger.c`：分别做 NULL 解引用、野指针、返回局部变量地址；一次只运行一个。

**过关**
- 四个 `*p` 表达式全对。
- 能说出 `const int *` 和 `int * const` 的区别。
- 能解释“未定义行为”为什么可能不崩但仍然是错的。

---

### Day 14 · 11/15 日 · 周测 2：指针

**规则**：60 分钟盲写，不许查资料；OJ 20 分钟；复盘 10 分钟。

**周测 5 题**（`work/d14/test2/`）
1. `size_t my_strlen(const char *s)`（纯指针）。
2. `void my_swap(int *a, int *b)`。
3. `void *my_memcpy(void *dst, const void *src, size_t n)`。
4. `void *my_memmove(void *dst, const void *src, size_t n)`，处理重叠。
5. `void stats(const int *a, int n, int *min, int *max, double *avg)`。

**OJ**
- [1046 自定义函数之数字后移](https://www.dotcpp.com/oj/problem1046.html)：20 分钟，数组/指针都行。

**过关**：5 题对 4 题。`my_memmove` 必须能解释“什么时候从后往前拷”。

---

### Day 15 · 11/16 一 · 结构体

**今日一课**
- `struct` 把不同类型打包；`typedef` 只是起别名。
- 访问成员：对象用 `.`，指针用 `->`。
- 传结构体默认是拷贝整个结构体；大结构体传 `const Student *`。
- 结构体数组 + `count` 是嵌入式最常见的表。

**OJ**
- [1049 结构体之时间设计](https://www.dotcpp.com/oj/problem1049.html)。

**动手**
- `work/d15/student.c`：`Student { char name[16]; int id; float score; }`，存 3 个，按分数排序，按名字查找。
- 写 `void print_student(const Student *s)` 和 `void set_score(Student *s, float score)`。

**过关**
- 能说出 `.` 和 `->` 各什么时候用。
- 能解释为什么打印函数用 `const Student *`。

---

### Day 16 · 11/17 二 · 对齐、`union`、字节序、位域

**今日一课**
- 对齐规则：成员起始偏移是自身对齐要求的整数倍；结构体总大小是最大对齐要求的整数倍。
- `offsetof` 可以验证偏移；换成员顺序能省空间。
- `union` 所有成员共用一块内存，可做类型双关；字节序用 `union` 或指针检测。
- 位域布局是编译器实现定义，**硬件寄存器不要用位域，用位运算**。

**OJ**
- [1044 三个字符串的排序](https://www.dotcpp.com/oj/problem1044.html)：字符串 + 排序。

**动手**
- `work/d16/align.c`：先手算 `struct A { char; int; short; }` 和 `struct B { int; short; char; }` 的 `sizeof`，再用 `offsetof` 验证。
- `work/d16/endian.c`：判断本机大小端；用 `union` 打印 `1.0f` 的位模式。
- 注释里写：为什么 51/STM32 是小端？位域为什么不能直接映射寄存器？

**过关**
- 能口算 A/B 的大小并解释 padding。
- 能说出“位域不可移植”的两个原因。

---

### Day 17 · 11/18 三 · 函数指针与表驱动

**今日一课**
- 声明：`int (*fp)(int, int)`；`int *fp(int, int)` 是返回指针的函数，不是函数指针。
- `typedef int (*BinOp)(int, int);` 之后可以像类型一样用。
- 函数指针表 = 命令表/中断向量表/回调注册表。
- `qsort` 的最后一个参数就是函数指针；今天不深入 `qsort`。

**OJ**
- [1035 自定义函数之字符类型统计](https://www.dotcpp.com/oj/problem1035.html)：热身。

**动手**
- `work/d17/calc_table.c`：`struct Op { char sym; int (*fn)(int,int); }`，支持 `+ - * /`，除零报错不崩。
- 再用 `switch` 写一遍，比较“加一个运算符”哪个改得少。
- 写 `typedef void (*isr_t)(void);` 和一张 2 项向量表，模拟 `trigger(irq)`。

**过关**
- 函数指针声明的括号不会写错。
- 能说出表驱动相对 `switch` 的两个优势。

---

### Day 18 · 11/19 四 · 多文件、链接、宏

**今日一课**
- 头文件只放**声明**、类型、宏；函数定义放 `.c`。
- 头文件保护 `#ifndef/#define/#endif` 防重复包含。
- `static` 修饰全局变量/函数 = 只在本文件可见；`extern` 是声明“别处有定义”。
- 宏要加括号；`SQUARE(2+3)` 会展开成 `2+3*2+3`；多语句宏用 `do { } while (0)`。

**OJ**
- [1036 带参数宏定义练习](https://www.dotcpp.com/oj/problem1036.html)。

**动手**
- `work/d18/sort_project/`：`sort.h` + `sort.c` + `main.c`，把二分/冒泡拆成多文件。
- 用 `.\tools\build.bat work\d18\sort_project` 编译运行。
- `work/d18/macro.c`：复现 `SQUARE(2+3)` 的 11，再写正确版；写 `MAX` 并说明“参数求值两次”的坑。

**过关**
- 3 个文件能编译运行，零警告。
- 能解释为什么头文件里不能放函数定义。
- 能说出 `static` 修饰函数和局部变量各是什么效果。

---

### Day 19 · 11/20 五 · 调试与防御式编程

**今日一课**
- 调试 6 个动作：断点、开始、单步跳过、单步进入、看变量、看调用栈。
- `assert` 用于“绝不该发生”的条件；发布版可用 `NDEBUG` 关掉。
- 防御五条：指针判空、长度参数、入口断言、返回值检查、边界测试。
- `printf` 调试在单片机里是主力，不要看不起它。

**OJ**
- [1042 电报加密](https://www.dotcpp.com/oj/problem1042.html)。

**动手**
- `work/d19/find_bug/`：自己写三个 bug 并定位：
  1. `for (i = 0; i <= 10; i++) a[i] = i;`
  2. `char buf[5]` 填 5 个 `'a'` 不加 `'\0'` 就 `printf("%s")`。
  3. `scanf("%d", n)` 漏 `&`。
- 每个 bug 注释写：现象、怎么找到、真正原因。
- 把 Day 6 的 `my_bsearch` 加上空指针/长度检查。

**过关**
- 三个 bug 都用调试器或 `printf` 定位到，不是猜。
- 能背出 6 个调试动作。

---

### Day 20 · 11/21 六 · 内存四区与 `malloc`

**今日一课**
- 代码区、全局/静态区（data/bss）、栈、堆；局部变量在栈上，函数返回就失效。
- 四种内存错误：泄漏、悬垂、双重释放、越界。
- 51 只有 128/512 字节 RAM，STM32F103 也只有 20KB；碎片和不可预测的分配时间很致命。
- 嵌入式优先：静态数组、定长池、环形缓冲。

**OJ**
- [1012 字符串分类统计](https://www.dotcpp.com/oj/problem1012.html)。

**动手**
- `work/d20/zones.c`：打印全局、静态、局部、`malloc`、字符串字面量的地址，按高低排序。
- 写一次 `malloc`/`free`，再故意写一个悬垂指针（只观察，不留在工程里）。
- `work/d20/why_no_malloc.md`：5 行回答“为什么 51 里几乎不用 malloc”。

**过关**
- 能画出四区的大致位置。
- 能说出 3 条“单片机慎用 malloc”的理由。

---

### Day 21 · 11/22 日 · 周测 3 + 毕设接口设计

**规则**：60 分钟周测，15 分钟 OJ，10 分钟接口草图，5 分钟复盘；OJ 做不出就砍掉，优先把 `project.h` 写出来。

**周测 5 题**（`work/d21/test3/`，60 分钟，不许查资料）
1. 手算并验证 `struct { char c; int i; short s; }` 的 `sizeof` 和偏移。
2. 写 `typedef int (*BinOp)(int,int);` 和一张 4 项运算表。
3. 修好 `#define SQUARE(x) x * x`，并说明原式为什么错。
4. 解释四种 `const` 的位置含义。
5. 解释 `static` 修饰全局变量、函数、局部变量分别是什么效果。

**OJ**
- [1047 报数问题](https://www.dotcpp.com/oj/problem1047.html)：15 分钟，做不出就记思路，不耗满。

**动手**
- `work/d21/project.h`：10 分钟只写头文件，不写实现。为最后 9 天的“串口协议解析器”设计接口：
  - `RingBuf` 结构体和 `rb_init/put/get/count`
  - `KeyState` 和 `key_scan`
  - `FrameParser` 和 `fp_init/feed/get_payload`
  - `crc8`
- 每个函数写一句注释：参数、返回、失败时怎么办。

**过关**
- 周测 5 题对 4 题。
- `project.h` 能被一个空 `main.c` 包含并编译通过。

---

### Day 22 · 11/23 一 · 位操作工程化

**今日一课**
- 寄存器读改写三步：`*reg = (*reg & ~mask) | ((value << shift) & mask);`
- 清位用 `& ~mask`，置位用 `|`，不要用 `^` 去“置位”。
- `ODR |= mask` 是读-改-写，不是原子；真实 MCU 用 BSRR 这类“写 1 生效”的寄存器。
- 字段写入前先检查 `value` 是否超出 mask 宽度。

**OJ**
- [1018 有规律的数列求和](https://www.dotcpp.com/oj/problem1018.html)：循环热身。

**动手**
- `work/d22/regs.c`：实现
  ```c
  void reg_write_field(volatile uint32_t *reg, uint32_t mask, int shift, uint32_t value);
  uint32_t reg_read_field(uint32_t reg, uint32_t mask, int shift);
  void reg_set_bits(volatile uint32_t *reg, uint32_t mask);
  void reg_clear_bits(volatile uint32_t *reg, uint32_t mask);
  ```
- 模拟 UART 控制寄存器：bit0 enable、bit1–3 baud_div、bit4 parity、bit5 irq、bit6–31 reserved。
- 配置后打印十六进制，确认 reserved 位没被改。

**过关**
- 三步能默写。
- 能解释 `|=` 为什么不是原子操作。

---

### Day 23 · 11/24 二 · `volatile`、`stdint.h`、定点数

**今日一课**
- `volatile` 告诉编译器“每次都要真读内存”，用于硬件寄存器、中断共享变量、内存映射 I/O。
- `volatile` **不保证原子性**；`x++` 仍然不是原子操作。
- `stdint.h`：`int8_t/uint8_t/int16_t/uint16_t/int32_t/uint32_t`；51 的 `int` 是 16 位，PC 是 32 位。
- 没有 FPU 时浮点又慢又占空间；用定点数（25.3℃ 存 253）。

**OJ**
- [1019 自由下落的距离计算](https://www.dotcpp.com/oj/problem1019.html)。

**动手**
- `work/d23/spin.c`：`static int g_flag` 自旋等待；分别用 `-O2 -S` 生成汇编，再把 `g_flag` 改成 `volatile` 生成一次，对比循环体里有没有重新读内存。
- `work/d23/fixed.c`：用 `int16_t` 存 0.1℃ 为单位，实现加法、乘法和 `253 -> 25.3` 输出。

**过关**
- 能指着汇编说“这里少了一次内存读取”。
- 能说出 `volatile` 的两个作用和一个做不到的事。
- 能说出 51 的 `int` 是多少位。

---

### Day 24 · 11/25 三 · 结构体映射寄存器与 GPIO

**今日一课**
- 用 `typedef struct { volatile uint32_t CRL, CRH, IDR, ODR, BSRR, BRR; } GPIO_TypeDef;` 把外设寄存器区映射成结构体（这是 F103 风格；F4 才是 `MODER/OTYPER/...`）。
- 结构体成员的偏移就是寄存器偏移；真实 F103 的 `GPIOA` 基址是 `0x40010800`，这里用 `fake_regs` 模拟。
- `BSRR` 低位写 1 置位、高位写 1 复位；比 `ODR |= mask` 安全。
- 位带思想：把一位映射成一个 32 位地址，写入即原子。

**OJ**
- [1021 迭代法求平方根](https://www.dotcpp.com/oj/problem1021.html)。

**动手**
- `work/d24/gpio_sim.c`：用 `static uint32_t fake_regs[16]` 模拟寄存器区，定义 `GPIO_TypeDef` 和 `#define GPIOA ((GPIO_TypeDef *)fake_regs)`。
- 实现 `gpio_init/write/read/toggle/read_port/write_port`；`gpio_write` 必须走 BSRR 语义。
- 用 20 次 tick 做一个 LED 状态机，打印亮灭。

**过关**
- `gpio_write` 不出现 `ODR |=`。
- 能解释 `ODR |= mask` 在中断插进来时为什么会丢位。

---

### Day 25 · 11/26 四 · 状态机与按键消抖

**今日一课**
- 状态机 = 状态 + 事件 + 转移 + 动作；`switch` 或转移表都能写。
- 机械按键抖动 5–20ms；每 1ms 采样，连续 20 次低电平才算按下。
- 状态：`KEY_UP → KEY_DEBOUNCE → KEY_DOWN → KEY_RELEASE → KEY_UP`。
- 中断/扫描函数只做“采样 + 状态”，不要在里面 `delay`。

**OJ**
- [1029 自定义函数处理素数](https://www.dotcpp.com/oj/problem1029.html)。

**动手**
- `work/d25/debounce.c`：实现 `int key_scan(KeyState *st, int raw_level, int *stable_level)`，每 ms 调用一次。
- 构造抖动序列 `0,1,0,0,1,0,0,0,...`，验证一次按下只触发一次。
- 再测：按住不放、快速连按、松开抖动。

**过关**
- 一次按下只返回一次 1。
- 松开能正确回到 `KEY_UP`。
- 能说出“状态机 vs 一堆 if”的三个优势。

---

### Day 26 · 11/27 五 · 环形缓冲

**今日一课**
- `head` 写、`tail` 读；`head == tail` 可能是空也可能是满，所以**留一个空位**。
- 满：`(head + 1) % SIZE == tail`；`SIZE` 是 2 的幂时可写成 `& (SIZE - 1)`。
- 单生产者单消费者（SPSC）不需要锁；`head/tail` 要 `volatile`。
- 中断里只 `put`，主循环 `get`；不要在中断里做耗时处理。

**OJ**
- [1025 数组插入处理](https://www.dotcpp.com/oj/problem1025.html)。

**动手**
- `work/d26/ringbuf.c`：`rb_init/rb_put/rb_get/rb_count/rb_is_empty/rb_is_full`，`RB_SIZE 16`。
- 压测：写 1000 字节读空，验证顺序和数量；写满不覆盖；反复“写满→读空”100 次。
- 用 `uint32_t` 校验和对比原始数据。

**过关**
- 1000 字节一个不少、顺序正确。
- 能一句话说清“怎么区分空和满”。

---

### Day 27 · 11/28 六 · 环形缓冲 + 串口按行解析

**今日一课**
- 真实串口：中断收字节 → 环形缓冲 → 主循环取 → 按 `\n` 拼行。
- 行缓冲要定长；超长要丢弃并重新同步，不能溢出。
- `\r\n` 和 `\n` 都要兼容；最后一行没有换行也要能处理。
- 这个结构换成 STM32 的 `HAL_UART_RxCpltCallback` 一模一样。

**OJ**
- [1026 数字逆序输出](https://www.dotcpp.com/oj/problem1026.html)：15 分钟热身。

**动手**
- `work/d27/uart_sim.c`：`uart_isr(RingBuf*, uint8_t)` 只 put；主循环 get 并按行解析。
- 喂入 `"HELLO\nWORLD\n"`，逐字节、中间随机延迟，验证切出两行。
- 再加：超长行（> 32 字节）、末尾无 `\n`、空行。

**过关**
- 两行都正确，不丢字符。
- 超长行不越界，能重新同步。

---

### Day 28 · 11/29 日 · CRC8 与帧格式

**今日一课**
- CRC-8/ATM：多项式 `0x07`，初值 `0x00`；逐字节异或，再逐位左移，溢出就异或多项式。
- 帧：`0xAA 0x55 | LEN | PAYLOAD | CRC8`；CRC 覆盖 `LEN` 到 payload 末尾。
- 打包和解包必须能往返；长度字段要先检查上限。
- 串口/SPI/I2C 都可能翻位，CRC 是低成本保险。

**OJ**
- [1033 自定义函数之字符提取](https://www.dotcpp.com/oj/problem1033.html)。

**动手**
- `work/d28/crc8.c`：`uint8_t crc8(const uint8_t *data, size_t len)`，验证 `"123456789"` 得 `0xF4`。
- `work/d28/frame.c`：`fp_build(out, payload, len)` 和 `fp_parse` 的打包/解包往返。
- 测：空 payload、最大 payload、长度超限。

**过关**
- CRC 检验值 `0xF4`。
- `unpack(pack(x)) == x`。
- 长度超限不越界。

---

### Day 29 · 11/30 一 · 协议解析状态机

**今日一课**
- 字节流会断、会粘、会乱；解析器必须是**逐字节状态机**，不能假设一次读到整帧。
- 状态：`HEAD1 → HEAD2 → LEN → DATA → CRC → DONE`；任何错误回到 `HEAD1`。
- 五种恶劣情况：开头乱码、帧头误判、CRC 错、长度超限、数据不完整。
- 解析器只负责“还原帧”，业务处理放主循环。

**OJ**
- [1039 宏定义之闰年判断](https://www.dotcpp.com/oj/problem1039.html)：10 分钟，保持手感。

**动手**
- `work/d29/protocol.c`：实现 `fp_init`、`fp_feed`、`fp_get_payload`，复用 Day 28 的 `crc8`。
- 用 `fp_build` 造帧，逐个喂字节；测 5 种恶劣情况 + 连续 3 帧粘包。
- 和 Day 26 的环形缓冲接起来：`rb_get` 出一个字节，`fp_feed` 吃一个。

**过关**
- 5 种恶劣情况全过。
- 连续多帧不丢、不粘。
- 长度 > 32 不越界，CRC 错能回到找帧头。

---

### Day 30 · 12/1 二 · 总测 + 51 路线

**总测（60 分钟，不许查资料，不许看以前代码）**

在 `work/d30/test4/` 写 6 个函数，每个 10 分钟：

1. `void *my_memmove(void *dst, const void *src, size_t n)`：处理重叠。
2. `rb_put` / `rb_get` / `rb_count`：含 `RingBuf` 结构体定义。
3. `reg_write_field(volatile uint32_t *r, uint32_t mask, int shift, uint32_t v)` + `popcount(uint32_t x)`。
4. `int key_scan(KeyState *st, int raw, int *stable)`：20ms 消抖。
5. `char *my_itoa(int v, char *buf, int base)`：2–16 进制，处理负数和 0。
6. `uint8_t crc8(const uint8_t *data, size_t len)`：多项式 0x07。

**口述 10 问（15 分钟，每个一句话）**
1. `a` 和 `&a` 的区别？
2. `sizeof(struct { char c; int i; })` 是多少，为什么？
3. `static` 修饰全局变量、函数、局部变量分别什么效果？
4. 指针和数组是不是一回事？
5. `volatile` 能保证线程安全吗？
6. `char *s = "abc"` 和 `char s[] = "abc"` 的区别？
7. `int (*f)(int)` 和 `int *f(int)` 的区别？
8. 为什么单片机里一般不直接用 `printf`？
9. 大端小端怎么用一行代码判断？
10. 环形缓冲怎么区分空和满？

**判分**
- 6 题对 5 题 + 口述对 8 题：**达标，12/2 上 51。**
- 4 题：可以上 51，但 Day 22–29 对应内容每周补 1 次。
- ≤3 题：先重做 Day 22–29 的实验，不要急着上板；上板会卡在 C 上。

**最后 15 分钟**
- 把 30 天的 `work/` 目录备份一次。
- 在 `log.md` 写 5 句总结：最卡的 3 个点、最满意的 1 个程序、上 51 前最心虚的 1 件事。
- 列 51 购物清单（见下）。

---

## 4. 四次验收

| 周 | 日期 | 验收物 | 达标线 |
|---|---|---|---|
| Week 1 | 11/2–11/8 | 8 道 OJ + 5 个小程序 + 周测 1 | 周测 4/5，零警告 |
| Week 2 | 11/9–11/15 | 7 道 OJ + 字符串/指针实验 + 周测 2 | 周测 4/5，`memmove` 对 |
| Week 3 | 11/16–11/22 | 7 道 OJ + 结构体/多文件/调试 + 周测 3 | 周测 4/5，`project.h` 能编译 |
| Week 4 | 11/23–12/1 | 8 道 OJ + 嵌入式 C 实验 + 总测 | 总测 5/6，协议解析 5 种恶劣输入全过 |

**周测低于 4/5 怎么办**：只重做对应主题的那 2–3 天，不要整周重来，也不要停掉后面的 OJ。

---

## 5. 落后了怎么处理

1. **落后 ≤ 2 天**：用最近的周测日补，先补 OJ，再补实验；不补已经过的 P2。
2. **落后 > 2 天**：直接跳到当天内容，**不许“补债”**。没做的题记在 `log.md`，寒假再说。
3. **某天只有 45 分钟**：只做 OJ + 10 分钟复盘，实验和加练顺延。
4. **某天只有 30 分钟**：只做 OJ + 5 分钟复盘，实验顺延。
5. **连续 3 天不想写**：把目标降到“每天 10 分钟，只写一个函数”，先恢复节奏；不要靠看视频找回动力。
6. **一道题卡 2 天**：可以要完整解法，但必须关掉后从空白重写，并加自己的注释。

---

## 6. 被砍掉的内容（不是不重要，是这 45 小时装不下）

| 内容 | 为什么不排 | 什么时候补 |
|---|---|---|
| 单链表 / 反转 / 快慢指针 | 51 用不上，STM32 前期也少用 | 寒假第 1 周 |
| 文件 I/O / 通讯录 | 51 没有文件系统 | 寒假 |
| 动态数组 / `malloc` 工程 | 51 RAM 太小，碎片危险 | 学完 STM32 后 |
| `qsort` 深入 / 复杂排序 | OJ 用不到，先会冒泡/插入/二分 | 数据结构课 |
| 二叉树 / 哈希 / 图 | 大一上不需要 | 大二 |
| 51 的数码管/矩阵键盘/DS18B20/红外/DS1302 | 迁移价值低，容易把 3 周拖成 3 个月 | 不做 |

**这 45 小时保住的是**：指针、数组、字符串、结构体、位运算、`volatile`、状态机、环形缓冲、多文件、调试。这十样是 51/32 驱动代码的 80%。

---

## 7. 12 月 2 日之后：51 → 32

### 51（12/2–12/20，3 周，只做 8 个实验）

| # | 实验 | 对应 STM32 |
|---|---|---|
| 1 | 点亮 1 个 LED，再点亮 8 个 | GPIO 输出 |
| 2 | 按键读取 + 20ms 消抖 | GPIO 输入 + 状态机 |
| 3 | 软件延时 vs 定时器延时 | SysTick / TIM |
| 4 | 定时器 0 中断闪灯 | 定时器中断 |
| 5 | 串口发一个字节、再发字符串 | UART |
| 6 | 串口接收 + 环形缓冲 + 回显 | UART 中断接收 |
| 7 | 两个 GPIO 模拟 I2C，读一个字节 | 软件 I2C |
| 8 | 看原理图：晶振、复位、EA、P0 上拉 | 硬件最小系统 |

**工具/板子**：STC89C52RC 开发板（30–50 元）、CH340 USB 转 TTL（8–15 元）、杜邦线、Keil C51、stc-isp。**11/15 前下单**，别等 12 月。

**51 阶段不要做**：数码管动态扫描、矩阵键盘、DS18B20、红外遥控、DS1302、EEPROM、电子钟综合项目。这些是“51 专属忙活”，对 32 迁移价值低。

### STM32（寒假，6 周）

- 板子：STM32F103C8T6 + ST-Link。
- 工具：STM32CubeMX + HAL + Keil MDK 或 STM32CubeIDE。
- 顺序：GPIO → 按键/EXTI → 定时器 → 串口 → ADC → DMA → Flash → FreeRTOS。
- 方法：**用 51 学过的 8 个实验，在 32 上重做一遍**；每做一个，问“51 里对应哪个寄存器，32 里被 HAL 封装到哪”。

### 软硬件结合方向

- 大二上：做一个“传感器 + STM32 + 串口协议 + 上位机”的完整小项目，把 UART 帧、CRC、环形缓冲真正用起来。
- 大二下：STM32 + FPGA（SPI/并口）做数据采集或电机控制；Verilog/Quartus 不要丢，这是集成电路专业的差异化。
- 不要在大一同时开 Linux、RTOS、Qt、FPGA 五条线；**一条主线 + 一个项目**最有效。

---

## 8. 今晚只做 20 分钟（Day 0）

1. 打开 `c-bootcamp`，运行 `.\tools\check.bat`，看到 `[OK] compile + run works`。
2. 打开 `work\d01\hello.c` 读一遍，**不要改**；想一想“如果从空白写，我第一行会写什么”。
3. 确认 Dev-C++ 的编译参数是 `-std=c11 -Wall -Wextra`（见 `setup-dev-cpp.md`）。
4. 睡觉。明天 11/2 开始 Day 1。

---

## 9. 每天怎么找我问

直接说：

- `Day 3 打卡`：我按这张表给你今天的题、文件和验收标准。
- `批一下 work/d05/swap.c`：我按“零警告 / 边界 / 未定义行为”三条批，只讲最重要的两条。
- `这题卡住了`：先说你卡在哪一行、期望是什么、实际是什么；卡满 15 分钟我才给指向性提示。
- `今天只有 45 分钟`：我给你减到“1 道 OJ + 10 分钟复盘”的版本。
- `今天只有 30 分钟`：我给你减到“1 道 OJ + 5 分钟复盘”的版本。

**不要只说“我看完了”“我懂了”。** 把代码文件发我，或者把编译/运行结果贴出来；没有代码的一天等于没学。
