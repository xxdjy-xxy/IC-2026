# Week 4（Day 22–30）嵌入式预备 + 综合项目

> 📅 按 1.5h/天走时，**以 [schedule-1.5h.md](schedule-1.5h.md) 的日历为准**：Day 22–24 是 11/28–11/29 的重头戏；Day 25–30 的综合项目和总测挪到寒假，12 月的主线是单片机本身。
>
> 前三周你在学"C 语言"。这一周学的是"**单片机里的 C**"——很多内容学校课不教，但你一上手就会撞见。
> 学完这周，你去看 STM32 的 HAL 库源码，会发现"我好像看得懂"。

---

## Day 22 — 嵌入式 C 的 10 个硬习惯

### 22.1 `volatile` 实验（今天最重要）★★
`work\d22\volatile`

**背景：** 编译器会把你写的代码优化。对普通变量，它有权假设"没人偷偷改我"，于是把值缓存在寄存器里。但单片机的寄存器、中断里改的全局变量，**真的会"偷偷"变**。`volatile` 就是告诉编译器："每次都必须去内存里重新读。"

**实验 A（确定性验证，一定做得出来）：**

写 `spin.c`：
```c
static int g_flag = 0;          /* 把这一行改成 volatile int g_flag = 0; 再编译一次 */

void set_flag(void) { g_flag = 1; }

int main(void)
{
    while (g_flag == 0) { }
    return 0;
}
```

分别生成汇编并对比：
```powershell
$gcc = 'D:\Users\xxy\Dev-Cpp\MinGW64\bin\gcc.exe'
& $gcc -std=c11 -O2 -S work\d22\volatile\spin.c -o work\d22\volatile\plain.s
# 改成 volatile 后
& $gcc -std=c11 -O2 -S work\d22\volatile\spin.c -o work\d22\volatile\vol.s
```

打开两个 `.s` 文件，找到 `main`，对比循环体：
- **无 volatile**：循环里**没有**读 `g_flag` 的指令（编译器认为它永远是 0，把整个循环优化成了死循环）
- **有 volatile**：每次循环都有 `movl g_flag(%rip), %eax` 这样的读取指令

**把这两段汇编贴进注释里，写上你的结论。** 这比看一百篇讲 volatile 的博客都管用。

**实验 B（可选，更直观）：** 用 Windows 线程真的在另一个线程里改 `g_flag`，不加 `volatile` 且 `-O2` 时程序会**永远卡死**。
```c
#include <windows.h>
/* ... CreateThread 里 sleep 100ms 后 set_flag(); 主线程自旋等待 ... */
```

**必须回答：**
- 除了"中断里改的变量"和"硬件寄存器"，还有哪些地方必须 `volatile`？（内存映射 I/O、多线程共享标志）
- `volatile` 能保证原子性吗？（**不能！** `volatile` 不是锁，`x++` 依然不是原子操作）
- 为什么 `volatile` 会降低性能？（每次都真的访存，不能进寄存器）

### 22.2 `stdint.h`：永远不要用裸 `int` ★
`work\d22\stdint.c`

把 Day 5 的排序代码改造成"嵌入式风格"：

| 别写 | 写 |
|---|---|
| `int` | `int32_t` / `int16_t`（明确位宽） |
| `unsigned` | `uint32_t` |
| `char`（当字节用） | `uint8_t` |
| `int`（当长度用） | `size_t` 或 `uint16_t` |
| `1` / `0`（当布尔用） | `true` / `false`（`stdbool.h`） |

**回答：** 为什么 51 单片机上 `int` 是 16 位，而 PC 上是 32 位？这和 `stdint.h` 有什么关系？
（提示：51 是 8 位机，`int` 16 位；x86 是 32/64 位。**同一份代码换个平台，`int` 的位宽就变了——这就是 bug 的来源。**）

### 22.3 嵌入式 C 的十条军规（背下来）
写进 `work\d22\rules.md`，每条用自己的话解释一句：

1. **硬件寄存器指针必须 `volatile`**：`#define GPIOA ((volatile uint32_t*)0x40020000)`
2. **不用 `malloc/free`**：用静态数组、定长池、环形缓冲（Day 18）
3. **不用递归**：栈只有几 KB，深递归直接溢出死机
4. **不用浮点**（除非有 FPU）：软件浮点又慢又占 Flash；用定点数（乘 1000 用整数算）
5. **不用标准 I/O**：`printf` 在单片机里要重定向 `_write`，还会吃几 KB Flash
6. **所有缓冲区定长 + 带长度参数**：`void f(uint8_t *buf, uint16_t len)`
7. **中断服务函数要短**：只做"标记 + 塞缓冲"，处理放主循环
8. **共享变量要 `volatile` + 注意临界区**：能用"单写单读"设计就别用锁
9. **不返回局部变量地址、不返回栈上指针**
10. **编译期能查的错不要留到运行期**：多用 `_Static_assert`、`enum`、`const`、`-Wall -Wextra`

> 第 4 条"不用浮点"你现在可能不理解。等你用 51 算一个 `sin()` 占掉 4KB Flash（总共 8KB）时就懂了。

### 22.4 定点数小练习（进阶）
`work\d22\fixed.c`

不用浮点，实现"温度保留 1 位小数"的计算：内部用 `int16_t` 存"0.1 度的整数倍"（25.3℃ 存 253）。
- 实现 `fixed_add`、`fixed_mul`（乘法后要除 10 或 100 还原）
- 实现输出：`253` → 打印 `25.3`
- 说明为什么这在单片机里比 `float` 好

### Day 22 验收标准
- [ ] 两个 `.s` 文件对比过，能指着汇编说"这里少了一次内存读取"
- [ ] 能说出 `volatile` 的两个作用和一个**不能**做的事（保证原子性）
- [ ] 十条军规能讲出至少 6 条
- [ ] 知道 51 的 `int` 是 16 位

---

## Day 23 — 用 C 模拟 MCU 寄存器

> 今天写的代码，结构和 STM32 的 `stm32f10x.h` 里的 `GPIO_TypeDef` **一模一样**。

### 23.1 寄存器映射 ★★
`work\d23\gpio_sim.c`

```c
#include <stdint.h>

/* 用一段数组模拟一片外设寄存器区 */
#define REG_BASE   ((volatile uint32_t *)fake_regs)
static uint32_t fake_regs[16];

/* 按"结构体映射"的方式定义外设 —— 这是真实驱动的写法 */
typedef struct {
    volatile uint32_t MODER;    /* 0x00 模式寄存器 */
    volatile uint32_t ODR;      /* 0x04 输出数据寄存器 */
    volatile uint32_t IDR;      /* 0x08 输入数据寄存器 */
    volatile uint32_t BSRR;     /* 0x0C 位设置/清除寄存器 */
} GPIO_TypeDef;

#define GPIOA  ((GPIO_TypeDef *)fake_regs)
```

实现：
```c
void     gpio_init   (GPIO_TypeDef *port, uint8_t pin, uint8_t mode);
void     gpio_write  (GPIO_TypeDef *port, uint8_t pin, int level);
int      gpio_read   (GPIO_TypeDef *port, uint8_t pin);
void     gpio_toggle (GPIO_TypeDef *port, uint8_t pin);
uint32_t gpio_read_port(GPIO_TypeDef *port);           /* 读整个端口 */
void     gpio_write_port(GPIO_TypeDef *port, uint32_t value);
```

**要求：** `gpio_write` 必须用 `BSRR` 的"原子置位/复位"语义（bit 0-15 置位、bit 16-31 复位），而不是 `ODR |= mask`。
**回答：** 为什么真实 MCU 要提供 `BSRR`？`ODR |= mask` 有什么问题？（提示：读-改-写不是原子的，中断插进来会丢位）

### 23.2 位带（Bit-Banding）思想
`work\d23\bitband.c`

STM32 有位带别名区：把某个 `uint32_t` 的第 n 位，映射成一个独立的 32 位地址，这样"改一位"就变成"写一个 32 位字"，天然原子。

用 C 模拟这个映射：
```c
/* 把 word 的第 bit 位映射成一个"地址"，写入 0/1 就改那一位 */
uint32_t *bitband_alias(volatile uint32_t *word, int bit);
```
要求：用 `gpio_toggle` 的测试来验证映射正确（写 1 那一位置 1，写 0 那一位清 0，不影响其他位）。

> 这题有点绕，做不出来就只理解概念：**位带的本质是把"读改写"变成"单次写"，从而原子。** 51 单片机的 `sbit` 是类似思想。

### 23.3 模拟一个完整的"点灯"程序
`work\d23\blink.c`

用 23.1 的 GPIO 模拟，写一个"呼吸灯"状态机：
- 200 次 tick 为一个大周期
- 亮度 0→100→0 循环
- 每 10 次 tick 打印一次亮度（用 ASCII 画一个进度条 `##########..........`）

**这个程序的结构 = 你以后在真实单片机上写的 `while(1)` 主循环。**

### Day 23 验收标准
- [ ] `gpio_write` 走的是 `BSRR` 语义
- [ ] 能解释 `ODR |= mask` 为什么不是原子操作
- [ ] 呼吸灯能跑，进度条正确
- [ ] 能看出这段代码和 STM32 `GPIO_TypeDef` 的对应关系

---

## Day 24 — 协议帧解析器（Week 3 + Week 4 合体）

> 串口通信、I2C、SPI 传的都是"字节流"，而字节流会断、会乱、会粘包。
> **把字节流还原成一条条完整消息**，是嵌入式软件最核心的活儿。

### 需求
`work\d24\protocol.c`

**帧格式：**
```
+--------+--------+--------+----------+--------+
| 0xAA   | 0x55   |  LEN   | PAYLOAD  | CRC8   |
+--------+--------+--------+----------+--------+
  帧头1    帧头2   长度(1)   数据(LEN)   校验(1)

CRC8 = crc8(从 LEN 到 PAYLOAD 末尾)   多项式 0x07，初值 0x00
```

**要求实现：**
```c
typedef enum {
    FP_HEAD1, FP_HEAD2, FP_LEN, FP_DATA, FP_CRC, FP_DONE, FP_ERR
} FrameState;

typedef struct {
    FrameState st;
    uint8_t  len;
    uint8_t  idx;
    uint8_t  data[32];
    uint8_t  crc;
} FrameParser;

void    fp_init(FrameParser *fp);
/* 喂一个字节，返回: 0=继续 1=收到完整帧 -1=校验错 -2=格式错 */
int     fp_feed(FrameParser *fp, uint8_t byte);
/* 取走刚解析好的数据 */
uint8_t fp_get_payload(FrameParser *fp, uint8_t *out, uint8_t max);
/* 组一帧发出去（发送侧） */
uint16_t fp_build(uint8_t *out, const uint8_t *payload, uint8_t len);
```

### 必须处理的 5 种恶劣情况（这才是这道题的全部价值）
1. **开头就是乱码**：`0x11 0x22 0xAA 0x55 ...` → 要自动跳过乱码，正确找到帧头
2. **帧头被误判**：`0xAA 0xAA 0x55 ...` → 第一个 0xAA 应该是垃圾
3. **CRC 错**：整帧丢弃，回到找帧头状态，**不能卡死**
4. **长度超限**：LEN > 32 时直接判错，不要溢出 `data[32]`
5. **数据不完整**：喂到一半停住，程序要能停在那儿等，不会乱

### 测试（自己写 `main` 造数据）
```c
/* 1. 正常帧 */
uint8_t buf[64];
uint16_t n = fp_build(buf, (uint8_t*)"HELLO", 5);
for (i = 0; i < n; i++) fp_feed(&fp, buf[i]);        /* 应返回 1, payload = "HELLO" */

/* 2. 前面加 3 个垃圾字节 */
fp_feed(&fp, 0x11); fp_feed(&fp, 0x22); fp_feed(&fp, 0x33);
for (i = 0; i < n; i++) fp_feed(&fp, buf[i]);        /* 仍应成功 */

/* 3. 故意改错 CRC 的最后一字节 */
buf[n-1] ^= 0xFF;
for (i = 0; i < n; i++) { r = fp_feed(&fp, buf[i]); }/* 应返回 -1 */

/* 4. 连续 3 帧粘在一起 */
/* 5. LEN = 200（超限） */
```

### 加分项
- 用 Day 18 的环形缓冲做输入源，模拟"中断收字节 + 主循环解析"
- 加一个"超时重同步"：超过 N 个字节还没收完，自动复位（真实串口必须做）

### Day 24 验收标准
- [ ] 5 种恶劣情况全部处理正确
- [ ] 连续多帧不丢、不粘
- [ ] 代码零警告，无数组越界（LEN 超限必须挡住）
- [ ] 能说出"为什么必须用状态机，不能用一次 `fread` 读一整帧"

---

## Day 25–28 — 综合项目（四选一）

**规则：**
- 300 行以上，多文件（至少 3 个 `.c` + 对应 `.h`）
- 零警告、无崩溃、有输入校验
- Day 28 结束前必须能完整演示 + 有一份 `README.md` 说明怎么编译运行
- **不许查 AI 生成整份代码**（可以查函数用法）。这四天是检验你 24 天成果的唯一机会。

### 选项 A：串口命令行 Shell（最贴近单片机）★推荐
`work\d25-28\shell\`

模拟一个嵌入式设备的命令行，结构完全对应真实固件的 shell：

```
> help                    列出所有命令
> led on / led off        控制"LED"（用变量模拟）
> adc                   读"ADC"值（用 rand 模拟）
> echo hello            原样返回
> info                  打印版本、运行时间、内存占用（估算）
> reboot                模拟重启（复位状态）
> history               显示最近 10 条命令
```

**技术要点（都是 Week 1–4 学过的）：**
- 命令表用**函数指针数组**（Day 10）
- 输入用 `fgets`，按空格切词（Day 6）
- 每个命令带 `help` 文本
- 未知命令不崩
- **加分：** 用 Day 18 的环形缓冲接收输入，用 Day 24 的帧格式做"二进制命令通道"

### 选项 B：表达式求值计算器
`work\d25-28\calc\`

```
> 1 + 2 * 3
7
> (1 + 2) * 3
9
> 10 / 3
3.333
> -2 ^ 3
-8
> 1 + 
error: unexpected end
```

**技术要点：**
- 词法分析（数字、运算符、括号）
- 递归下降或**调度场算法**（转后缀再求值）
- 错误处理：括号不匹配、除以零、非法字符
- **加分：** 支持变量 `x = 5`、支持 `sqrt()`/`sin()`

> 这个项目做完，你对"编译器怎么工作"就有了直觉——比同学早两年。

### 选项 C：通讯录 v2（升级版）
`work\d25-28\contacts2\`

v1 的全部功能 + ：
- 用**链表**存（Day 13），支持任意数量
- 按任意字段排序（用 `qsort`）
- 导入/导出 CSV
- 模糊搜索（子串匹配）
- **加分：** 用二进制"记录文件 + 索引"实现快速查找

### 选项 D：简易虚拟机（最硬核，选它说明你 Week 2 真的通了）
`work\d25-28\vm\`

设计一套 8 条指令的小 VM：

```
PUSH n / POP / ADD / SUB / MUL / JMP addr / JZ addr / HALT
```

- 用 `uint8_t code[]` 存"机器码"，`int32_t stack[64]` 当栈
- 写一个"汇编器"：把文本 `PUSH 1\nPUSH 2\nADD\nHALT` 编译成字节码
- 写一个"解释器"：取指、译码、执行
- 跑几个程序验证：`1+2`、`5!`、`斐波那契(10)`

**技术要点：** 函数指针表做指令分派、`switch` 做译码、边界检查（栈溢出/非法指令）。

### Day 25–28 每日节奏
| Day | 目标 |
|---|---|
| 25 | 设计接口（先写 `.h`！）、搭骨架、能编译通过 |
| 26 | 核心功能 60% 可跑 |
| 27 | 功能 100% + 自己写测试用例 |
| 28 | **演示**：把功能从头到尾走一遍，录屏或截图 |

> **Day 25 一定要先写 `.h`。** 先想清楚"有哪些函数、参数是什么"，再写实现——这是"设计"和"堆代码"的分界线。

---

## Day 29 — 项目收尾

### 29.1 三件事 ★
1. **边界测试清单**：空输入、超长输入、非法字符、连续调用 1000 次、输入刚好等于缓冲区大小。逐条测，逐条打勾。
2. **代码规范**：命名统一（函数 `snake_case`、常量 `UPPER_CASE`）、函数不超过 50 行、每个文件头部有一句话说明、关键逻辑有注释（**注释写"为什么"，不写"是什么"**）。
3. **README**：项目是什么、怎么编译、怎么运行、有什么已知限制。

### 29.2 用 `-Wall -Wextra -Wpedantic` 全量编译
```powershell
.\tools\build.bat work\d25-28\shell -Release
```
**零警告**才算过。有警告就一个一个修——这一步能白捡 3 个 bug。

### 29.3 回看 24 天
把 `log.md` 里所有错题翻一遍，挑出"现在看还是有点心虚"的 5 个，重写一遍。

---

## Day 30 — 总测

### 第一部分：盲写 6 个函数（60 分）★★
不许查资料、不许看以前的代码。每题 10 分，限时 15 分钟。

| # | 函数 | 考点 |
|---|---|---|
| 1 | `void *my_memmove(void *dst, const void *src, size_t n)` | 内存重叠、指针 |
| 2 | 环形缓冲的 `rb_put` / `rb_get` / `rb_count`（含结构体定义） | 位运算、边界、`volatile` |
| 3 | `void reg_write_field(volatile uint32_t *r, uint32_t mask, int shift, uint32_t v)` + `int popcount(uint32_t x)` | 位运算、`volatile` |
| 4 | 按键消抖状态机 `int key_scan(KeyState *st, int raw, int *stable)` | 状态机 |
| 5 | `Node *list_reverse(Node *head)` | 指针、链表 |
| 6 | `char *my_itoa(int v, char *buf, int base)` | 字符串、进制、边界 |

**判分：** 6 个全对 = 你确实"较为精通"了；4–5 个 = 达标；≤3 个 = 把对应那天的内容重做。

### 第二部分：概念快问（40 分）
**口头回答，或者写在纸上。** 每题都要答得出来：

1. `int a[10]` 里 `a` 和 `&a` 有什么区别？
2. `sizeof(struct {char c; int i;})` 是多少？为什么？
3. `static` 修饰全局变量和修饰局部变量，分别是什么效果？
4. 指针和数组到底是不是一回事？
5. `volatile` 能保证线程安全吗？
6. `malloc(0)` 返回什么？合法吗？
7. `char *s = "abc"` 和 `char s[] = "abc"` 有什么区别？
8. 函数指针怎么写？`int (*f)(int)` 和 `int *f(int)` 有什么区别？
9. 为什么单片机里 `printf` 一般不直接用？
10. 大端小端怎么用一行代码判断？
11. `#include <>` 和 `#include ""` 的区别？
12. 头文件里为什么不能放函数定义？
13. `while (getchar() != '\n');` 这行在干什么？
14. 什么情况下 `a[i]` 和 `*(a+i)` 不一样？（提示：只有 `sizeof` 和 `&` 两种）
15. 你的项目里，哪个函数最难写？为什么？（**这题最重要**）

### 第三部分：项目演示（通过/不通过）
把 Day 25–28 的项目跑一遍，讲清楚：整体结构、数据流、遇到的最大 bug、怎么解决的。

---

## 30 天之后：你的路线图

| 阶段 | 学什么 | 为什么现在学 |
|---|---|---|
| 第 5–6 周 | 数据结构：线性表、栈、队列、树、哈希（**全部用 C 手写**） | 你已经会指针和内存，正是学数据结构的最好时机 |
| 第 7–10 周 | **51 单片机**（STC89C52 + Keil）：GPIO / 定时器 / 中断 / 串口 / I2C / SPI | 结构简单，能看清"寄存器怎么被 C 操作" |
| 第 11–16 周 | **STM32**（CubeMX + HAL）：GPIO/EXTI/TIM/UART/ADC/DMA/Flash | 找工作/竞赛的主力平台 |
| 之后 | FreeRTOS（任务、队列、信号量）；数字方向继续 Verilog/FPGA | 你做的是集成电路，软硬结合才是差异化优势 |

**推荐教程：** 江协科技（B 站）的 51 和 STM32 系列，配套代码完整，是国内公认最好的入门课。

**最后一句：**
> 你现在这套东西（指针、内存、位操作、状态机、环形缓冲、协议解析、寄存器映射）**已经覆盖了 80% 的嵌入式 C 面试题和 90% 的实际驱动代码**。
> 剩下的是经验，只能靠项目和年头堆。别停在"看完教程"，要停在"跑通一个能用的东西"。
