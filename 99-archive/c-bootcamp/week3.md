# Week 3（Day 15–21）工程能力：从"会写题"到"会写项目"

> 📅 按 1.5h/天走时，**以 [schedule-1.5h.md](schedule-1.5h.md) 的日历为准**：Day 15–18 排在 11/23–11/27，Day 19 文件 I/O 和 Day 21 通讯录项目延后到寒假。
>
> 前两周你在写"一个文件几百行"的程序。真实项目是"十几个文件、几千行"。
> 这一周学的是**怎么把代码组织起来**——这正是学校课设和工作中最缺的一环。
>
> **本周开始要建 Dev-C++ 项目**（`文件 → 新建 → 项目 → Console Application → C 项目`），或者用命令行脚本编译整个目录。

---

## Day 15 — 预处理与多文件编译

### 15.1 四步编译流程（一定要亲眼看到）★
`work\d15\demo\`

一个最简单的 `hello.c`，依次运行，**观察每一步产出什么文件**：

| 命令 | 产出 | 干了什么 |
|---|---|---|
| `gcc -E hello.c -o hello.i` | `.i` | 预处理：展开 `#include`、替换宏 |
| `gcc -S hello.i -o hello.s` | `.s` | 编译：C → 汇编 |
| `gcc -c hello.s -o hello.o` | `.o` | 汇编：汇编 → 机器码（还没链接） |
| `gcc hello.o -o hello.exe` | `.exe` | 链接：加上启动代码、库函数 |

**用文本编辑器打开 `.i`**，往下翻 3000 行——你会看到 `#include <stdio.h>` 被展开成了几千行声明。**这就是"头文件只是声明"的实证。**

**再看 `.s`**，找到 `main` 标签，你会发现 C 代码变成了几十行汇编。**从今天起你知道 `printf` 不是魔法。**

> 用 `tools\build.bat` 也行，但这一步建议手动敲命令，亲眼看文件生成。

### 15.2 把 Week 1 的排序拆成多文件 ★★
`work\d15\sort_project\`

```
sort.h      ← 函数声明 + 头文件保护
sort.c      ← 实现
main.c      ← 测试代码
```

`sort.h` 必须这样写：
```c
#ifndef SORT_H
#define SORT_H

#include <stddef.h>

void bubble_sort(int *a, size_t n);
void insertion_sort(int *a, size_t n);
int  my_bsearch(const int *a, size_t n, int key);

#endif /* SORT_H */
```

**必须回答：**
- 为什么需要 `#ifndef / #define / #endif`？去掉它，然后让 `main.c` 和 `sort.c` 都 `#include "sort.h"` 两次，看报什么错（重复定义）
- `#include "sort.h"` 和 `#include <stdio.h>` 的引号/尖括号差别是什么？（搜索路径不同）
- `sort.c` 里为什么要 `#include "sort.h"`？（让编译器检查声明和实现是否一致——**这是最便宜的自检**）

**编译方式 A（Dev-C++）：** 建项目，把 3 个文件都添加进去，F11。
**编译方式 B（命令行）：**
```powershell
.\tools\build.bat work\d15\sort_project
```

### 15.3 static 与 extern 实验 ★
`work\d15\linkage\`

```c
/* a.c */
int  g_counter = 0;        /* 外部链接：别的文件也能用 */
static int s_local = 0;    /* 内部链接：只在本文件可见 */

/* b.c */
extern int g_counter;      /* 声明"这个变量在别处定义" */
/* extern int s_local;  ← 取消注释：链接错误，因为它是 static */
```

`main.c` 里调用两边。**实验：** 在 `a.c` 和 `b.c` 里各定义一个同名全局变量，观察链接器报 `multiple definition`。

**必须记住的三条：**
1. 变量/函数定义只能有一份（除了 `static` 各自的副本）
2. `static` 修饰函数 = 只在本文件可见，**工程上大量使用**（避免命名冲突）
3. 头文件里**只放声明**（`extern`、函数原型、类型定义、宏），**绝不放定义**（除非 `static inline`）

### 15.4 宏的坑 ★
`work\d15\macro.c`

```c
#define SQUARE(x) x * x            /* 错 */
#define SQUARE_OK(x) ((x) * (x))   /* 对 */

printf("%d\n", SQUARE(2 + 3));     /* 输出 11，不是 25！ */
```

要求：
- 复现上面这个结果，说清为什么
- 写一个 `#define MAX(a,b) ((a) > (b) ? (a) : (b))`，然后说明它有什么隐患（参数被求值两次）
- 写一个多语句宏，用 `do { ... } while (0)` 包起来，说明为什么不能直接用 `{ }`
- 用 `#ifdef DEBUG` / `#define DEBUG 1` 实现"调试输出开关"

> **工程建议：** 能用 `static inline` 函数就别用宏（有类型检查、能调试）。宏只用于：条件编译、字符串化（`#x`）、连接（`##`）。

### 15.5 Makefile / 构建脚本
`work\d15\sort_project\build.ps1` 或 `Makefile`

写一个 3 行的 make：
```make
CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -g

app.exe: main.o sort.o
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c sort.h
	$(CC) $(CFLAGS) -c $< -o $@
```

用 `mingw32-make` 跑（注意 `Makefile` 里的缩进**必须是 Tab**，这是新手第一大坑）。

做完回答：`.o` 文件有什么好处？（增量编译：改了 `main.c` 只重编 `main.o`，不用全编）

### Day 15 验收标准
- [ ] 亲眼看过 `.i` / `.s` / `.o` 三种文件
- [ ] 3 文件项目能编译运行
- [ ] 能说出 `static` 对函数和变量的两种含义
- [ ] `SQUARE(2+3)` 的坑能讲清

---

## Day 16 — 位操作工程化（单片机的母语）

> 你在 Week 1 学过位运算的语法。今天学**怎么用它操作硬件寄存器**。

### 16.1 寄存器读改写 ★★
`work\d16\regs.c`

```c
#include <stdint.h>

/* 硬件寄存器是"易变的"，必须 volatile */
static uint32_t fake_reg;     /* 用普通变量模拟寄存器 */

/* 把 reg 中 mask 覆盖的位，写入 value（value 会自动左移到 shift 位置） */
void  reg_write_field(volatile uint32_t *reg, uint32_t mask, int shift, uint32_t value);
uint32_t reg_read_field(volatile uint32_t reg, uint32_t mask, int shift);
void  reg_set_bits   (volatile uint32_t *reg, uint32_t mask);
void  reg_clear_bits (volatile uint32_t *reg, uint32_t mask);
void  reg_toggle_bits(volatile uint32_t *reg, uint32_t mask);
```

`reg_write_field` 的经典三步（**背下来**）：
```c
*reg = (*reg & ~mask) | ((value << shift) & mask);
```

用它模拟一个 UART 控制寄存器：
```
bit 0      : enable
bit 1-3    : baud_div (0-7)
bit 4      : parity_en
bit 5      : irq_en
bit 6-15   : reserved
```
依次配置成 115200 对应的分频值、打开校验和中断，然后打印整个寄存器的十六进制值验证。

### 16.2 字节序转换 ★
`work\d16\endian.c`

手写（不许调库）：
```c
uint16_t my_htons(uint16_t x);    /* host to network short */
uint32_t my_htonl(uint32_t x);
```

测试：`my_htons(0x1234)` 在小端机器上应得 `0x3412`。用 union 打印字节数组验证。

**回答：**
- 网络字节序为什么规定用大端？
- 串口通信要转换字节序吗？（不用，串口是逐字节的，你自己约定）
- 如果两边字节序不同，会发生什么？（经典 bug：收到 `0x1234` 变成 `0x3412`）

### 16.3 CRC8 手写 ★★
`work\d16\crc8.c`

```c
uint8_t crc8(const uint8_t *data, size_t len);   /* 多项式 0x07，初值 0x00 */
```

实现：
```c
uint8_t crc = 0;
for (size_t i = 0; i < len; i++) {
    crc ^= data[i];
    for (int b = 0; b < 8; b++)
        crc = (crc & 0x80) ? (uint8_t)((crc << 1) ^ 0x07) : (uint8_t)(crc << 1);
}
```

验证：`crc8("123456789", 9)` 应该等于 **0xF4**（这是 CRC-8/ATM 的标准检验值）。

**为什么单片机离不开 CRC？** 串口/SPI/I2C 都可能因干扰翻位，校验和能挡住 99% 的错误。Day 24 的协议解析器要用它。

### 16.4 位域打包/解包
`work\d16\pack.c`

把三个字段打包进一个 `uint32_t`：
```
id   : 4 bit   (0-15)
type : 3 bit   (0-7)
len  : 9 bit   (0-511)
crc  : 16 bit
```
写 `uint32_t pack(...)` 和 `void unpack(uint32_t w, int *id, int *type, int *len, int *crc)`。用上面的 `reg_write_field` / `reg_read_field` 复用。

**这就是通信协议的报文头。** 单片机收一个 32 位字，要能立刻拆出各字段。

### 16.5 位运算小技巧合集
`work\d16\tricks.c`，每个都写一行实现 + 注释说明用途：

| 需求 | 写法 |
|---|---|
| 取最低位的 1 | `x & (-x)` |
| 清除最低位的 1 | `x & (x - 1)` |
| 判断奇偶 | `x & 1` |
| 取低 8 位 | `x & 0xFF` |
| 交换高低半字节 | `(x >> 4) \| (x << 4)` |
| 绝对值（不用分支） | `(x ^ (x >> 31)) - (x >> 31)` （32 位有符号） |
| 字节序反转 | 逐字节移位 |

> 最后两条不重要，前五条要烂熟。

### Day 16 验收标准
- [ ] `reg_write_field` 的三步能默写
- [ ] `my_htons(0x1234) == 0x3412`
- [ ] CRC8 算出 `0xF4`
- [ ] 打包解包函数能往返一致（`unpack(pack(...))` 还原原值）

---

## Day 17 — 状态机（嵌入式的骨架）

> 单片机程序基本长这样：`while(1) { 读输入; 跑状态机; 写输出; }`。
> 状态机写不好，程序就是一堆 `if-else` 泥潭。

### 17.1 交通灯 ★
`work\d17\traffic.c`

三个状态 `RED → GREEN → YELLOW → RED`，每个状态持续不同秒数（30/25/5）。用 `switch` 状态机实现：

```c
typedef enum { ST_RED, ST_GREEN, ST_YELLOW } LightState;

void tick(LightState *st, int *countdown);   /* 每"秒"调用一次 */
```

要求：用一个循环模拟 60 秒，每秒打印当前灯和剩余秒数。

### 17.2 按键消抖 ★★
`work\d17\debounce.c`

**背景：** 机械按键按下时会有 5–20ms 的抖动（电平快速跳变），直接读会触发多次。**这是每个单片机新手的第一个坑。**

用状态机写：
```c
typedef enum { KEY_UP, KEY_DEBOUNCE, KEY_DOWN, KEY_RELEASE } KeyState;

/* 每 ms 调用一次，返回"本次是否检测到一次有效按下" */
int key_scan(KeyState *st, int raw_level, int *stable_level);
```

规则（经典实现）：
- `KEY_UP`：读到低电平 → 进 `KEY_DEBOUNCE`，计时清零
- `KEY_DEBOUNCE`：连续 20 次都是低电平 → 进 `KEY_DOWN`，返回"按下事件"；中途出现高电平 → 回 `KEY_UP`
- `KEY_DOWN`：读到高电平 → 进 `KEY_RELEASE`
- `KEY_RELEASE`：稳定后回 `KEY_UP`

**测试：** 自己构造一串抖动的输入序列（比如 `0,1,0,0,1,0,0,0,...`），验证只触发一次事件。

### 17.3 协议状态机（解析 AT 指令）★
`work\d17\parser.c`

逐字节喂入，识别 `AT+LED=1\r\n` 这种命令，提取命令名和参数：

```c
typedef enum { P_IDLE, P_AT, P_CMD, P_PARAM, P_DONE, P_ERROR } ParseState;

/* 每次喂一个字节，返回: 0=继续, 1=解析完成, -1=错误 */
int parse_feed(ParseState *st, char c, char *cmd_out, int *arg_out);
```

要求：垃圾字符要能自动回到 `IDLE`（**这非常重要**：串口上随时可能来乱码，程序不能卡死）。

### 17.4 表驱动状态机（进阶）
`work\d17\table_fsm.c`

把上面某个状态机改成表驱动：
```c
typedef struct { State cur; Event ev; State next; void (*action)(void); } Trans;
static const Trans trans_table[] = { {ST_UP, EV_PRESS, ST_DEBOUNCE, act_start}, ... };
```
在表里查一次就能跳转。**好处：加状态只改表，不改代码。**

### Day 17 验收标准
- [ ] 交通灯能连续跑 60 秒不漏状态
- [ ] 消抖状态机能挡住抖动，且松开时也能正确识别
- [ ] 解析器喂乱码不卡死
- [ ] 能说出"状态机 vs 一堆 if"的 3 个优势

---

## Day 18 — 环形缓冲区（串口收发的核心）

> **这是本周最重要的一天。** 单片机串口接收的最标准做法就是环形缓冲：中断里往里塞，主循环里往外取。

### 18.1 实现 ring buffer ★★
`work\d18\ringbuf.c`

```c
#define RB_SIZE 16   /* 必须是 2 的幂，方便用 & 代替 % */

typedef struct {
    uint8_t  buf[RB_SIZE];
    volatile uint16_t head;   /* 写指针：只有生产者改 */
    volatile uint16_t tail;   /* 读指针：只有消费者改 */
} RingBuf;

void     rb_init (RingBuf *rb);
int      rb_put  (RingBuf *rb, uint8_t byte);   /* 满返回 0 */
int      rb_get  (RingBuf *rb, uint8_t *out);   /* 空返回 0 */
uint16_t rb_count(const RingBuf *rb);           /* 当前元素个数 */
int      rb_is_empty(const RingBuf *rb);
int      rb_is_full (const RingBuf *rb);
uint16_t rb_put_block(RingBuf *rb, const uint8_t *src, uint16_t n);  /* 批量写入，返回实际写入数 */
uint16_t rb_get_block(RingBuf *rb, uint8_t *dst, uint16_t n);
```

**核心的两个坑（必须自己想明白）：**

1. **怎么区分"空"和"满"？** 因为 `head == tail` 既可能是空也可能是满。两种解法：
   - 留一个空位：`(head + 1) % SIZE == tail` 就是满（**推荐，实现简单**）
   - 用 `count` 计数（多一个变量，但语义清晰）
   **选一种，并在注释里写清为什么。**

2. **下标回绕**：`(head + 1) % RB_SIZE`，因为 `RB_SIZE` 是 2 的幂，可以写成 `(head + 1) & (RB_SIZE - 1)`。为什么这样快？如果 `RB_SIZE` 不是 2 的幂会怎样？

### 18.2 压力测试
`work\d18\stress.c`

- 写 1000 个字节，读到空，验证一个不少、顺序正确、**没有回绕错误**
- 写入直到满，验证 `rb_put` 返回 0 且不覆盖旧数据
- 反复"写满 → 读空" 100 次，验证状态自洽
- **边界：** 一次写入刚好等于剩余空间的量

> 用一个 `uint32_t` 累加校验和，跟"原始数据校验和"比对，就能一条指令验证顺序对不对。

### 18.3 模拟串口收发 ★
`work\d18\uart_sim.c`

- 一个"中断函数" `void uart_isr(RingBuf *rx, uint8_t byte)` —— 代表中断把收到的字节塞进缓冲
- 一个"主循环" 从 `rx` 里取数据，按行（`\n` 结尾）处理
- 主程序：喂入 `"HELLO\nWORLD\n"` 逐字节（中间加随机延迟），验证主循环正确切出两行

**这个程序的结构，跟你以后在 STM32 上写的串口程序一模一样**，只是 `uart_isr` 换成真正的 `HAL_UART_RxCpltCallback`。

### 18.4 为什么 `volatile` 必须有
在 `work\d18\notes.md` 里回答：
- 如果去掉 `head`/`tail` 的 `volatile`，`-O2` 编译后可能出什么问题？
- 单生产者单消费者（SPSC）为什么不需要锁？（提示：head 只被写者改、tail 只被读者改，各自读对方的值）
- 为什么这个结构在多核上还需要内存屏障？（进阶，了解即可）

### Day 18 验收标准
- [ ] 18.2 的全部压力测试通过
- [ ] 能一句话说清"怎么区分空和满"
- [ ] 18.3 的两行数据都正确切分
- [ ] 能说清 `volatile` 在这里防的是什么

---

## Day 19 — 文件与持久化

### 19.1 文本文件读写 ★
`work\d19\text_io.c`

- 用 `fprintf` 写一个 10 行的文本文件
- 用 `fgets` 逐行读回来，打印每行的长度（**注意去掉 `\n`**）
- 用 `fscanf` 读结构化数据（如 `name score`）—— 并说明它为什么不适合处理"格式可能错"的真实输入
- 统计行数、最长行

### 19.2 二进制文件读写 ★★
`work\d19\binary.c`

```c
struct Record { int id; char name[16]; double score; };
```

- 写 100 条记录到 `data.bin`
- 用 `fseek` + `ftell` 拿到文件大小，算出记录条数
- 随机读取第 50 条（`fseek(fp, 50*sizeof(struct Record), SEEK_SET)`）
- 修改第 50 条再写回（`"r+b"` 模式）

**必答：**
- 二进制文件和文本文件的本质区别？（换行符、可读性、体积、跨平台）
- 为什么不建议直接把结构体写进文件？（不同编译器对齐不同、指针不能存、换编译器就废）
  正确做法是什么？（**序列化**：逐字段写 → 这也是 Day 24 的协议思想）
- `fread` 的返回值是"元素个数"还是"字节数"？（**元素个数**，很多人搞错）

### 19.3 带时间戳的日志 ★
`work\d19\log.c`

```c
void log_msg(const char *level, const char *fmt, ...);   /* 变参函数 */
```

输出：
```
[2025-01-15 14:32:07] [INFO ] system start, version 1.0
[2025-01-15 14:32:08] [ERROR] uart timeout
```

要求：
- 用 `time()` + `localtime()` + `strftime()` 生成时间戳
- 用 `...` 变参 + `vsnprintf`（**这就是 `printf` 的实现方式**）
- 同时输出到屏幕和文件
- 用 Day 15 学到的宏做"日志级别开关"

> 变参函数是 C 里最容易出 bug 的地方之一（类型不安全）。写一遍就够，工程上知道有这回事即可。

### 19.4 命令行参数
`work\d19\args.c`

```
prog.exe -i input.txt -o output.txt -n 10
```
用 `argc/argv`+ 循环解析这三个选项，参数缺失要报错并打印用法。

**这就是你以后写的"烧录工具"、"配置工具"的样子。**

### Day 19 验收标准
- [ ] 文本文件能读能写，行尾正确处理
- [ ] 二进制文件能随机读写第 50 条
- [ ] 日志能同时输出到屏幕和文件，带正确时间戳
- [ ] 命令行参数缺失时有清晰报错，不崩

---

## Day 20 — 调试与防御式编程

> 你以后 60% 的时间在调试，不是写代码。这天的技能直接决定你的效率。

### 20.1 GDB 十三个命令（在 Dev-C++ 里对应菜单操作）★
`work\d20\gdb_practice.c`

写一个带 bug 的程序（比如数组求和时 `i <= n` 越界），在 Dev-C++ 里用调试器找出来。**必须练会这 6 个动作：**

| 动作 | Dev-C++ 菜单 | 命令行的等价 |
|---|---|---|
| 设断点 | 行号左边点一下 | `break file.c:12` |
| 开始调试 | 调试 → 调试 | `run` |
| 单步跳过 | 调试 → 单步跳过 | `next` |
| 单步进入 | 调试 → 单步进入 | `step` |
| 看变量 | 调试 → 添加查看 | `print x` |
| 看调用栈 | 调试 → 调用栈 | `backtrace` |

再学三个高级动作（在 Dev-C++ 的调试窗口里找对应项）：
- **查看内存**：`x/16xb &arr`（看 16 个字节的十六进制）
- **条件断点**：`break file.c:20 if i == 5`（循环里只在 i=5 时停）
- **运行到光标处**：跳过没问题的代码

### 20.2 三个真实 bug，限时找出来 ★★
`work\d20\find_bug\`

**自己写**下面三段（故意写错），然后用调试器定位，把"怎么找到的"写进注释：

1. **越界：**
   ```c
   int a[10];
   for (int i = 0; i <= 10; i++) a[i] = i;   /* 多了一次 */
   ```
   现象：可能崩溃、可能不崩但 `a[10]` 踩坏了别的变量。**用 `x/16xb` 看内存能看到踩到了哪。**

2. **字符串没结尾：**
   ```c
   char buf[5];
   for (int i = 0; i < 5; i++) buf[i] = 'a';  /* 没有 '\0' */
   printf("%s\n", buf);                        /* 输出乱码或崩溃 */
   ```

3. **scanf 漏 &：**
   ```c
   int n;
   scanf("%d", n);    /* 少了 & */
   ```

### 20.3 防御式编程（五条军规）★
`work\d20\defensive.c`

| 军规 | 做法 |
|---|---|
| 1. 指针先判空 | `if (!p) return -1;` |
| 2. 长度参数永远带着 | `void f(int *a, size_t n)`，循环用 `n` 不用魔法数字 |
| 3. 函数入口断言 | `assert(n <= MAX_LEN);`（`#include <assert.h>`） |
| 4. 返回值必须检查 | `malloc`、`fopen`、`fread` 全部判 NULL / 判个数 |
| 5. 边界写测试 | 空、1 个、满、超限 四种情况都测 |

**做一个练习：** 拿 Day 6 的 `my_strcpy` 改造，让它能安全处理 `dst` 太小的情况（加一个 `size` 参数，返回"实际拷贝长度"或"所需长度"，学 `strlcpy` 的语义）。

### 20.4 打开所有警告编译一次
把 Week 2 的代码全部用 `-Wall -Wextra -Wpedantic` 重新编译一遍，**把警告当错误看**，一条条修掉。

额外试这几个开关（了解即可）：
```powershell
.\tools\build.bat work\d20\defensive.c -Extra -Wconversion
```
`-Wconversion` 会警告所有隐式类型转换——**警告会多到吓人**，这正是 C 的类型系统有多松的证据。日常不用开，但要知道。

### Day 20 验收标准
- [ ] 三个 bug 都用调试器定位到了（不是靠猜）
- [ ] 能背出 6 个基本调试动作
- [ ] 五条军规能说出对应的检查代码
- [ ] Week 1–2 的代码全部零警告

---

## Day 21 — 小项目 1：通讯录 v1

**这是你的第一个"项目"，不是练习题。** 要求按真实项目的方式做。

### 需求
`work\d21\contacts\`

```
===== Contact Book v1.0 =====
1. List all
2. Add
3. Delete by name
4. Search by name
5. Save to file
6. Load from file
0. Exit
Choice:
```

字段：`name[32]`、`phone[16]`、`email[64]`、`group`（枚举：FAMILY/FRIEND/WORK/OTHER）

### 强制要求（这些才是这个项目的价值）

| 要求 | 说明 |
|---|---|
| **多文件** | `contact.h` / `contact.c` / `file_io.c` / `main.c` |
| **不用动态内存** | 用 `struct Contact list[MAX_CONTACTS]`（`MAX_CONTACTS 100`）+ `int count`。**这是嵌入式的写法** |
| **输入全部校验** | 名字不能为空、电话只允许数字和 `-`、邮箱必须含 `@`、满了要提示 |
| **不崩** | 任何输入都不能让程序崩溃或死循环（比如输入字母当菜单选项） |
| **文件持久化** | 退出时自动保存，启动时自动加载；文件不存在时不算错 |
| **零警告** | `-Wall -Wextra` 编译干净 |
| **能删除** | 删除后数组要前移填补空洞（`memmove`），`count` 减一 |

### 加分项（做完了就做）
- 按名字/组排序显示（用 Day 5 的排序 + Day 10 的 `qsort`）
- 删除前确认（`y/n`）
- 统计：总人数、各组人数
- 重复名字检测

### 验收清单
- [ ] 添加 100 个联系人后提示"已满"，不越界
- [ ] 删除不存在的名字，提示"未找到"，不崩
- [ ] 输入 `abc` 当菜单选项，提示重新输入，不崩
- [ ] 关闭程序再打开，数据还在
- [ ] 手动删掉数据文件后启动，程序正常（空通讯录）
- [ ] 代码行数 300–500 行，多文件，零警告

### 复盘（写进 log.md）
1. 哪个函数写得最痛苦？为什么？
2. 如果要求"支持 10000 个联系人"，你的设计要怎么改？
3. 如果要求"存到单片机的 Flash 里"，哪些地方要变？（提示：Flash 不能原地改写，要先擦后写）
