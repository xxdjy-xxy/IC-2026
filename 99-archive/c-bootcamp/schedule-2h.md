# C 语言 30 天 · 每天 2 小时 · 以题目为主

> **2026-11-02 → 2026-12-01**  
> **Day 1–2 已完成；从 Day 3（11/4）起按每天 2 小时执行。**  
> **12 月 2 日开始 51 单片机。**  
> 目标：**60 小时里，50+ 道 OJ，把“看懂”练成“写得出、调得动”。**  
> 概念讲解只占每天 10 分钟；课卡细节仍看 [schedule-90min.md](schedule-90min.md) 的 Day N。

---

## 0. 这版和 1.5h 版的区别

| | 1.5h 版 | 2h 版 |
|---|---|---|
| 每天 | 90 min | **120 min** |
| 30 天总量 | 45 h | **60 h** |
| OJ | 每天 1 道，共 30 道 | **每天 2 道为主，共 53 道** |
| 底层实验 | 20–25 min | **20–40 min** |
| 讲概念 | 15 min | **10 min** |
| 核心变化 | 把题做对 | **把题做快、做第二遍、补边界** |

**“以题目为主”不是刷完就算。** 每道题要过三关：

1. 样例对。
2. 自己造 3 组边界输入，不崩、不越界。
3. 关掉代码，10 分钟内从空白重写一遍。

---

## 1. 每天 120 分钟怎么切

### 标准日（大多数天）

| 时间 | 做什么 |
|---|---|
| 0–10 min | 闭卷重写昨天错的一个函数 |
| 10–20 min | 今日一课：只看今天用得上的 2–3 个点 |
| 20–50 min | **OJ 第 1 题**：30 分钟 |
| 50–80 min | **OJ 第 2 题**：30 分钟 |
| 80–105 min | 底层实验：OJ 判不了的东西 |
| 105–115 min | 重写今天的 OJ / 补边界 |
| 115–120 min | 三行复盘 |

### 重实验日（指针周、嵌入式周）

| 时间 | 做什么 |
|---|---|
| 0–10 min | 重写昨天错题 |
| 10–20 min | 今日一课 |
| 20–50 min | **只做 1 道 OJ** |
| 50–105 min | 实验（指针/结构体/状态机/环形缓冲） |
| 105–120 min | 测试、复盘 |

**重实验日**：Day 11–13、Day 22–29。第二道 OJ 改成“选做”，实验优先。

### 周测日（Day 7 / 14 / 21 / 30）

| 时间 | 做什么 |
|---|---|
| 0–15 min | 1 道简单 OJ 热身 |
| 15–75 min | 周测：闭卷 60 分钟 |
| 75–100 min | 重做错题 / 第二道 OJ |
| 100–120 min | 复盘、写 log |

---

## 2. 做题规则（最重要）

1. **一题一个文件**：`work/d01/题目号_名字.c`，例如 `work/d01/1013_sn.c`。
2. **先自己写 15 分钟**，再看提示；看完关掉，从空白重写。
3. **OJ 第 1 题 30 分钟没 AC**：第 2 题不开了，改成调第 1 题 + 补边界。
4. **OJ 第 2 题 30 分钟没 AC**：停，保存代码，写一句卡在哪；实验照做，不许熬夜补。
5. **AC 不算完**：关掉代码，从空白重写一遍；写不出说明是背答案。
6. **每题至少 3 组测试**：样例、边界、异常输入。
7. **不把整题丢给 AI**。AI 只用来解释一个概念、指出一行的问题。

---

## 3. 30 天题单

> 所有代码放 `work/d01/`。  
> `OJ1` 是主问题，`OJ2` 是同主题第二题；重实验日 OJ2 选做。

| Day | 日期 | 今日主题 | OJ1 | OJ2 | 实验 / 产出 | ✓ |
|---|---|---|---|---|---|---|
| 1 | 11/2 一 | I/O、`sizeof` | [1001](https://www.dotcpp.com/oj/problem1001.html) | [1005](https://www.dotcpp.com/oj/problem1005.html) | `hello.c`、`sizeof_probe.c` | ☑ |
| 2 | 11/3 二 | 类型、溢出、符号 | [1040](https://www.dotcpp.com/oj/problem1040.html) | — | `limits.c` | ☑ |
| 3 | 11/4 三 | 位运算、掩码、移位 | [1013](https://www.dotcpp.com/oj/problem1013.html) | [1018](https://www.dotcpp.com/oj/problem1018.html) | `bitops.c`、`print_bits.c` | ☐ |
| 4 | 11/5 四 | 分支、循环、边界 | [1017](https://www.dotcpp.com/oj/problem1017.html) | [1020](https://www.dotcpp.com/oj/problem1020.html) | `factorial_sum.c` | ☐ |
| 5 | 11/6 五 | 函数、值传递、递归 | [1027](https://www.dotcpp.com/oj/problem1027.html) | [1004](https://www.dotcpp.com/oj/problem1004.html) | `swap.c`、`factorial.c` | ☐ |
| 6 | 11/7 六 | 数组、矩阵、二分 | [1024](https://www.dotcpp.com/oj/problem1024.html) | [1030](https://www.dotcpp.com/oj/problem1030.html) | `bsearch.c`、`matrix.c` | ☐ |
| 7 | 11/8 日 | **周测 1 + 复盘** | [1019](https://www.dotcpp.com/oj/problem1019.html) | — | `test1/` 5 题 | ☐ |
| 8 | 11/9 一 | 字符串、`'\0'`、`fgets` | [1031](https://www.dotcpp.com/oj/problem1031.html) | [1032](https://www.dotcpp.com/oj/problem1032.html) | `my_string.c` | ☐ |
| 9 | 11/10 二 | 字符串函数、缓冲区 | [1048](https://www.dotcpp.com/oj/problem1048.html) | [1035](https://www.dotcpp.com/oj/problem1035.html) | `strcat_cmp.c`、`overflow.c` | ☐ |
| 10 | 11/11 三 | `atoi` / `itoa`、进制 | [1034](https://www.dotcpp.com/oj/problem1034.html) | [1033](https://www.dotcpp.com/oj/problem1033.html) | `atoi_itoa.c` | ☐ |
| 11 | 11/12 四 | 指针本质、步长、`swap` | [1045](https://www.dotcpp.com/oj/problem1045.html) | [1046](https://www.dotcpp.com/oj/problem1046.html) | `probe.c`、`swap_ptr.c` | ☐ |
| 12 | 11/13 五 | 指针 × 数组、退化 | [1047](https://www.dotcpp.com/oj/problem1047.html) | [1025](https://www.dotcpp.com/oj/problem1025.html) | `decay.c`、`stats.c` | ☐ |
| 13 | 11/14 六 | 指针 × 字符串、`const` | [1031](https://www.dotcpp.com/oj/problem1031.html)（指针重写） | [1032](https://www.dotcpp.com/oj/problem1032.html)（指针重写） | `star_ops.c`、`danger.c` | ☐ |
| 14 | 11/15 日 | **周测 2：指针** | [1046](https://www.dotcpp.com/oj/problem1046.html) | — | `test2/` 5 题 | ☐ |
| 15 | 11/16 一 | 结构体、`typedef` | [1049](https://www.dotcpp.com/oj/problem1049.html) | [1044](https://www.dotcpp.com/oj/problem1044.html) | `student.c` | ☐ |
| 16 | 11/17 二 | 对齐、`union`、字节序 | [1044](https://www.dotcpp.com/oj/problem1044.html) | [1042](https://www.dotcpp.com/oj/problem1042.html) | `align.c`、`endian.c` | ☐ |
| 17 | 11/18 三 | 函数指针、表驱动 | [1035](https://www.dotcpp.com/oj/problem1035.html) | [1041](https://www.dotcpp.com/oj/problem1041.html) | `calc_table.c` | ☐ |
| 18 | 11/19 四 | 多文件、`static`、宏 | [1036](https://www.dotcpp.com/oj/problem1036.html) | [1039](https://www.dotcpp.com/oj/problem1039.html) | `sort_project/` | ☐ |
| 19 | 11/20 五 | 调试、防御式编程 | [1042](https://www.dotcpp.com/oj/problem1042.html) | [1033](https://www.dotcpp.com/oj/problem1033.html) | `find_bug/` | ☐ |
| 20 | 11/21 六 | 内存四区、`malloc` | [1012](https://www.dotcpp.com/oj/problem1012.html) | [1030](https://www.dotcpp.com/oj/problem1030.html) | `zones.c`、`why_no_malloc.md` | ☐ |
| 21 | 11/22 日 | **周测 3 + 接口设计** | [1047](https://www.dotcpp.com/oj/problem1047.html) | — | `test3/`、`project.h` | ☐ |
| 22 | 11/23 一 | 寄存器读改写、位操作 | [1018](https://www.dotcpp.com/oj/problem1018.html) | [1019](https://www.dotcpp.com/oj/problem1019.html) | `regs.c` | ☐ |
| 23 | 11/24 二 | `volatile`、`stdint`、定点 | [1019](https://www.dotcpp.com/oj/problem1019.html) | [1021](https://www.dotcpp.com/oj/problem1021.html) | `spin.c`、`fixed.c` | ☐ |
| 24 | 11/25 三 | 结构体映射寄存器、GPIO | [1021](https://www.dotcpp.com/oj/problem1021.html) | [1029](https://www.dotcpp.com/oj/problem1029.html) | `gpio_sim.c` | ☐ |
| 25 | 11/26 四 | 状态机、按键消抖 | [1029](https://www.dotcpp.com/oj/problem1029.html) | [1025](https://www.dotcpp.com/oj/problem1025.html) | `debounce.c` | ☐ |
| 26 | 11/27 五 | 环形缓冲、空/满 | [1025](https://www.dotcpp.com/oj/problem1025.html) | [1026](https://www.dotcpp.com/oj/problem1026.html) | `ringbuf.c` | ☐ |
| 27 | 11/28 六 | 环形缓冲 + 串口解析 | [1026](https://www.dotcpp.com/oj/problem1026.html) | [1033](https://www.dotcpp.com/oj/problem1033.html) | `uart_sim.c` | ☐ |
| 28 | 11/29 日 | CRC8、帧格式 | [1033](https://www.dotcpp.com/oj/problem1033.html) | [1039](https://www.dotcpp.com/oj/problem1039.html) | `crc8.c`、`frame.c` | ☐ |
| 29 | 11/30 一 | 协议解析状态机 | [1039](https://www.dotcpp.com/oj/problem1039.html) | — | `protocol.c` | ☐ |
| 30 | 12/1 二 | **总测 + 51 路线** | — | — | `test4/` 6 题 + 口述 | ☐ |

**题量：53 道 OJ + 4 次周测/总测。**  
重实验日（11–13、22–29）OJ2 选做；做不完不补，实验优先。

---

## 4. 每周验收

| 周 | 日期 | OJ 目标 | 实验 / 测试 | 达标线 |
|---|---|---|---|---|
| Week 1 | 11/2–11/8 | 13 道 | I/O、类型、位运算、循环、函数、数组 | 周测 4/5；`bitops` 5 函数全过 |
| Week 2 | 11/9–11/15 | 13 道 | 字符串、指针、内存 | 周测 4/5；`memmove` 对 |
| Week 3 | 11/16–11/22 | 13 道 | 结构体、多文件、调试 | 周测 4/5；`project.h` 能编译 |
| Week 4 | 11/23–12/1 | 14 道 | 寄存器、状态机、环形缓冲、协议 | 总测 5/6；协议 5 种恶劣输入全过 |

---

## 5. 题目优先级

### 必做（P0）

- 循环、数组、字符串、指针、结构体
- 位运算、寄存器读改写
- 状态机、环形缓冲、CRC/协议

### 选做（P1）

- 同一道题换约束重写（如字符串题改成纯指针）
- 第二道同主题 OJ

### 不做（P2）

- 九九表、水仙花、百钱买百鸡、菱形、选择排序、单词计数
- 纯数学技巧题、复杂动态规划

**判断标准：这道题能不能迁移到 51/32 的驱动代码？不能就降级。**

---

## 6. 落后了怎么处理

1. **落后 ≤ 1 天**：第二天砍掉 OJ2，只做 OJ1 + 实验。
2. **落后 > 1 天**：直接跳到当天，**不许补债**；没做的题记在 `log.md`。
3. **某天只有 1 小时**：只做 OJ1 + 10 分钟复盘。
4. **某天只有 30 分钟**：只做 OJ1 的前 20 分钟 + 5 分钟复盘。
5. **一道题卡 2 天**：可以看完整解法，但必须关掉后从空白重写。

---

## 7. 课卡和资料

- **概念讲解**：看 [schedule-90min.md](schedule-90min.md) 的 Day N 课卡；2h 版只改时间、加第二题。
- **详细讲义**：`lessons/day01-io-sizeof.md`、`lessons/day02-types-limits.md`。
- **每日复盘**：写进 [log.md](log.md) 的当天日期下。
- **编译**：`.\tools\build.bat work\d01\文件名.c`。
- **所有代码**：`work/d01/`，不再按天分文件夹。

---

## 8. 12 月 2 日之后

51 的 8 个实验、STM32 路线不变，见 [schedule-90min.md](schedule-90min.md) 第 7 节。  
**这 60 小时的目标不是“刷完 53 题”，是“看到一道新题，能在 30 分钟内写出可编译、可过边界的版本”。**
