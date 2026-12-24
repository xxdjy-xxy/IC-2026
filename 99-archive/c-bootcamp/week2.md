# Week 2（Day 8–14）指针与内存：C 的分水岭

> 📅 按 1.5h/天走时，**以 [schedule-1.5h.md](schedule-1.5h.md) 的日历为准**：指针部分被排在 11/9–11/14 全周，Day 13 链表延后到 12 月延伸包。
>
> 这一周决定你是"会 C 语言"还是"学过 C 语言"。
> 90% 的大一学生卡在这里，原因是**他们试图用看书理解指针**。指针只能用画图 + 打印地址来理解。
>
> **本周要求：** 桌上放一张纸，每写一个指针程序就画一张内存图（变量名 | 地址 | 值 | 指向谁）。画满 20 张，你就过了。

---

## Day 8 — 指针到底是什么

**一句话：** 指针就是一个存"地址"的变量。类型决定的不是"能不能指"，而是**解引用时读几个字节**。

### 8.1 指针探针 ★
`work\d08\probe.c`

```c
int   i = 42;
int  *pi = &i;
char  c = 'A';
char *pc = &c;
double d = 3.14;
double *pd = &d;

printf("&i = %p, pi = %p, *pi = %d\n", (void*)&i, (void*)pi, *pi);
printf("sizeof(pi)=%d sizeof(*pi)=%d\n", (int)sizeof(pi), (int)sizeof(*pi));
```

然后**打印指针算术的步长**（这是理解数组的关键）：

```c
printf("pi+1 = %p  (差 %d 字节)\n", (void*)(pi+1), (int)((char*)(pi+1) - (char*)pi));
printf("pc+1 = %p  (差 %d 字节)\n", ...);
printf("pd+1 = %p  (差 %d 字节)\n", ...);
```

**必须回答（写注释）：** 为什么 `pi+1` 加了 4 字节，`pc+1` 只加 1 字节，`pd+1` 加了 8 字节？

> 想通这一点，你就懂了"数组下标 `a[i]` 等价于 `*(a+i)`"的全部秘密。

### 8.2 用指针交换 ★
`work\d08\swap.c`

```c
void swap(int *a, int *b) { int t = *a; *a = *b; *b = t; }
```
调用 `swap(&x, &y)`，打印交换前后的值，并**打印 `a`、`b` 的地址**证明它们指向 `x`、`y`。

**再写一个错误的版本** `void bad_swap(int a, int b)` 并在 `main` 里调用，观察什么都没发生。注释写：为什么？

### 8.3 `*p++` 三兄弟（必须分清）★
`work\d08/star_ops.c`

```c
int a[] = {10, 20, 30};
int *p = a;

printf("%d\n", *p++);    /* 输出什么？p 变成指向谁？ */
printf("%d\n", (*p)++);  /* 输出什么？a[1] 变成多少？ */
printf("%d\n", *++p);    /* 输出什么？p 变成指向谁？ */
```

**先写下预测，再运行。** 错一个就把 `++` 和 `*` 的优先级表抄一遍。
再写 `++*p` 和 `(*p)++` 的区别，说清哪个改指针、哪个改值。

### 8.4 NULL、野指针、悬垂指针（各写一个崩溃实验）
`work\d08\danger.c`

```c
int *p = NULL;
/* printf("%d\n", *p);  ← 取消注释运行一次，记住这个崩溃长什么样 */
```

然后：
- **野指针：** `int *q; *q = 5;`（未初始化）——运行，观察是否崩溃（可能不崩，这更危险）
- **悬垂指针：**
  ```c
  int *bad(void) { int local = 5; return &local; }   /* 返回局部变量地址 */
  ```
  调用它，观察结果。GCC 会警告 `function returns address of local variable` —— **这就是 `-Wall` 的价值**。

**结论写进错题本：** 指针必须"初始化即指向有效内存"或"立即置 NULL"。

### 8.5 二级指针初见
`work\d08\pp.c`

```c
int x = 7;
int *p = &x;
int **pp = &p;
printf("%d %d %d\n", x, *p, **pp);   /* 全是 7 */
```

画图：`pp → p → x → 7`。这张图在 Day 11（`malloc` 封装）和 Day 13（链表删除头节点）会再次用到，**一定要画对**。

### Day 8 验收标准
- [ ] 能不看笔记说出 `pi+1` 加几个字节，为什么
- [ ] `*p++` / `(*p)++` / `*++p` / `++*p` 四个全会
- [ ] 亲手见过 NULL 解引用的崩溃（这比看一百遍文字有用）
- [ ] 能画出二级指针的三层图

---

## Day 9 — 指针 × 数组 × 函数

**今天的核心：数组名会"退化"成指针。** 这一个知识点解释了大一 C 语言课上 80% 的困惑。

### 9.1 退化的实验 ★
`work\d09\decay.c`

```c
void f(int a[]) { printf("in f : sizeof(a) = %d\n", (int)sizeof(a)); }

int main(void) {
    int arr[10];
    printf("in main: sizeof(arr) = %d\n", (int)sizeof(arr));  /* 40 */
    f(arr);                                                   /* 8 */
    return 0;
}
```

**回答：** 为什么两个数不一样？`f` 里的 `sizeof(a)` 是什么东西的大小？

再验证：`arr == &arr[0]` 吗？`&arr` 和 `arr` 的值一样，但 `&arr + 1` 和 `arr + 1` 差多少？（提示：`&arr` 的类型是 `int(*)[10]`）

### 9.2 用指针返回多个结果 ★
`work\d09\stats.c`

```c
void stats(const int *a, int n, int *out_min, int *out_max, double *out_avg);
```
对数组求最小值、最大值、平均值，**通过指针参数带回**。

这是 C 里"一个函数返回多个值"的标准写法。单片机里到处都是：
```c
HAL_StatusTypeDef HAL_UART_Receive(UART_HandleTypeDef *huart, uint8_t *pData, uint16_t Size, uint32_t Timeout);
```
——你以后看 HAL 库时，会发现它的参数全是"指针 + 长度"，跟今天写的一模一样。

### 9.3 指针版字符串函数
`work\d09\str_ptr.c`

把 Day 6 的 `my_strlen` / `my_strcpy` 用**纯指针**重写，不许出现 `[` `]`：

```c
size_t my_strlen(const char *s) {
    const char *p = s;
    while (*p) p++;
    return (size_t)(p - s);
}
```

写完对比下标版，说出哪个更贴近硬件。（答案：指针版编译出来的汇编更直接，但**可读性差**，工程上优先用下标版，除非在极端性能场景。）

### 9.4 二维数组与指针（考试必考，工程少用）★
`work\d09\matrix_ptr.c`

```c
int a[3][4];
```
分别打印 `a`、`a[0]`、`&a[0][0]`、`a+1`、`a[0]+1` 的地址，验证：
- `a` 和 `a[0]` 值相同，但**类型不同**（`int(*)[4]` vs `int*`），所以 `a+1` 跳 16 字节、`a[0]+1` 跳 4 字节
- 传参写法：`void f(int (*p)[4], int rows)` —— 为什么不能写 `int **`？

### 9.5 指针数组 vs 数组指针
`work\d09\ptr_array.c`

```c
char *names[] = {"banana", "apple", "cherry"};
```
用 `qsort` 或自己写的冒泡，按字典序排序并打印。然后再用 `char names[3][16]` 做一遍，比较两者的内存布局（打印 sizeof 和每个元素的地址）。

**理解这两者的区别 = 理解了 C 里大部分"看起来是数组的东西"。**

### Day 9 验收标准
- [ ] 9.1 两个 sizeof 的差异能一句话解释
- [ ] 能不看书写出 `stats` 这种"指针带回多值"的接口
- [ ] 知道 `int a[3][4]` 作为参数应该写成 `int (*p)[4]`
- [ ] 能说清 `char *names[]` 和 `char names[][16]` 的区别

---

## Day 10 — const、void*、函数指针

> 今天最后一个知识点（函数指针）是**单片机里最重要的 C 特性之一**：中断向量表、回调、驱动注册、RTOS 任务函数，全是函数指针。

### 10.1 const 的四个位置 ★
`work\d10\const.c`

```c
const int  *p1;   /* 指向的内容不能改 */
int  const *p2;   /* 同上，写法等价 */
int  * const p3;  /* 指针本身不能改 */
const int * const p4;  /* 都不能改 */
```

每种都写一段代码，**故意违规**，把 GCC 的报错信息抄进注释。**读懂 const 报错是 C 程序员的日常。**

再回答：为什么库函数的参数经常是 `const char *`？（提示：告诉调用者"我不会改你的数据"，同时允许传字符串字面量）

### 10.2 void* 为什么存在
`work\d10\voidptr.c`

```c
void *memcpy(void *dst, const void *src, size_t n);   /* 原型 */
```
- 写一个 `void print_bytes(const void *p, size_t n)`，把任意变量按十六进制逐字节打印
- 用它打印一个 `int`、一个 `double`、一个结构体 —— **一次写，处处能用**，这就是 `void*` 的意义
- **注意：** `void*` 不能直接解引用，必须转类型。为什么 C 允许 `void*` 自动转成任何指针类型，而 C++ 不允许？（面试常问）

### 10.3 函数指针入门 ★
`work\d10\funcptr.c`

```c
int add(int a, int b) { return a + b; }
int main(void) {
    int (*fp)(int, int) = add;        /* 注意括号，这是最容易写错的地方 */
    printf("%d\n", fp(2, 3));         /* 5，用起来跟函数一样 */
    printf("%d\n", (*fp)(2, 3));      /* 5，等价写法 */
    printf("%p\n", (void*)fp);        /* 函数的地址 */
    return 0;
}
```

**必答题：** `int (*fp)(int,int)` 和 `int *fp(int,int)` 有什么区别？（后者是"返回 int* 的函数"，不是函数指针）

### 10.4 用函数指针表写计算器 ★★
`work\d10\calc.c`

```c
int add(int a,int b), sub(int a,int b), mul(int a,int b), divide(int a,int b);

/* 函数指针表 —— 这就是"命令表"模式 */
struct Op { char sym; int (*fn)(int,int); };
static const struct Op ops[] = {
    {'+', add}, {'-', sub}, {'*', mul}, {'/', divide}
};
```

要求：
- 读入 `12 + 5` 这种形式，输出结果（循环直到输入 `q`）
- 除零要报错不崩
- **再用 `switch` 写一遍**，对比两种写法：加一个新运算符，哪个改得少？

> 这个"表驱动"的写法，以后就是你的**命令解析器**、**协议分发器**、**状态机跳转表**。

### 10.5 qsort：标准库给的最好范例
`work\d10\myqsort.c`

```c
void qsort(void *base, size_t nmemb, size_t size, int (*compar)(const void *, const void *));
```

用它排序：
1. `int` 数组（升序 + 降序）
2. 字符串数组 `char *names[]`
3. 一个 `struct Student { char name[16]; int score; }` 数组，按分数降序（分数相同按名字升序）

写完后回答：**`qsort` 为什么能做到"什么类型都能排"？**（答案：`void*` + 元素大小 + 比较函数——三个设计凑齐了泛型。这个设计思想比代码本身重要。）

### 10.6 typedef 函数指针 + 模拟中断向量表
`work\d10\vector.c`

```c
typedef void (*isr_t)(void);      /* 中断服务函数类型 */

static void isr_timer(void) { printf("timer irq\n"); }
static void isr_uart(void)  { printf("uart irq\n"); }

static isr_t vector_table[2] = { isr_timer, isr_uart };   /* 中断向量表 */
```

写 `void trigger(int irq)` 调用对应函数。**这就是 STM32 启动文件 `startup_stm32f10x.s` 里那张表的 C 语言版。**

### Day 10 验收标准
- [ ] 10.1 四种 const 都能一眼说出含义
- [ ] 函数指针的声明括号不会写错
- [ ] 10.4 表驱动版能正常跑，且你能说出它的扩展优势
- [ ] 能解释 `qsort` 的泛型设计

---

## Day 11 — 内存四区与动态内存

### 11.1 内存四区实测 ★
`work\d11\zones.c`

打印这五类变量的地址，按地址从高到低排序，判断谁在哪：

```c
int g_var = 1;                /* 全局已初始化 */
int g_zero;                   /* 全局未初始化 (BSS) */
int main(void) {
    int local = 2;            /* 栈 */
    static int st = 3;        /* 静态区 */
    char *heap = malloc(16);  /* 堆 */
    const char *str = "lit";  /* 常量区（字符串字面量） */
    ...
}
```

> 64 位 Windows 上栈地址可能比堆高，跟书上画的不完全一致——**以你实测的为准**，并写注释说明。

### 11.2 动态数组（可增长）★
`work\d11\dynamic_array.c`

```c
struct IntVec {
    int   *data;
    size_t size;      /* 已用 */
    size_t cap;       /* 容量 */
};
void vec_init(struct IntVec *v);
void vec_push(struct IntVec *v, int x);   /* 满了就 realloc 到 2 倍 */
void vec_free(struct IntVec *v);
```

要求：
- 从 0 开始 push 1000 次，打印每次扩容时的 `cap`，**观察 2 倍增长**
- `realloc` 失败要处理（返回 NULL 时原指针仍有效，不能覆盖）
- `malloc` 之后必须判断 NULL —— 这是铁律

> 这就是 C++ `std::vector` 的雏形。你手写一遍，以后用任何语言的可变数组都知道它内部在干嘛。

### 11.3 三种内存错误（必做）★
`work\d11\bugs.c`

故意写这三段，运行观察，把现象写进注释：

| 错误 | 代码 | 现象 |
|---|---|---|
| 内存泄漏 | 循环里 `malloc` 不 `free` | 不崩，但内存一直涨；Tasks Manager 能看到 |
| 悬垂指针 | `free(p); ` 然后 `*p = 1;` | 可能不崩（更危险） |
| 双重释放 | `free(p); free(p);` | 崩溃 / 堆损坏 |
| 越界写 | `int *a = malloc(10*sizeof(int)); a[10] = 1;` | 可能踩坏别的数据 |

**重要：** GCC 4.9 在 Windows 上**没有** AddressSanitizer，所以这些 bug 不会被自动抓出来。你怎么发现它们？
- 用 `valgrind`？Windows 上没有。
- **所以更要靠：`malloc`/`free` 配对检查 + 代码审查 + 断言。** 这也是为什么嵌入式工程**禁止随意动态内存分配**——出问题极难查。

### 11.4 为什么单片机里几乎不用 malloc ★
`work\d11\why_no_malloc.md`（写个 Markdown，不用写代码）

查资料后用自己的话回答：
1. 堆碎片是什么？为什么长期运行的嵌入式系统最怕它？
2. 单片机的栈/堆有多大？（STM32F103 通常 RAM 20KB，栈默认 1KB）
3. `malloc` 的执行时间可预测吗？中断里能调用吗？
4. 那动态内存需求怎么办？（答：**定长缓冲池 / 静态分配 / 环形缓冲**——Day 18 会实现）

> 这段思考题比代码重要。它是"PC 程序员"和"嵌入式程序员"的思维分界线。

### 11.5 my_strdup
`work\d11\strdup.c`

```c
char *my_strdup(const char *s);   /* malloc + strcpy, 返回新串 */
```
写完配合 `free` 使用，并说清：为什么返回的指针必须由调用者释放？（所有权 / ownership 概念）

### Day 11 验收标准
- [ ] 四区地址能画出来
- [ ] `IntVec` 1000 次 push 无泄漏（用 `free` 前后自己数）
- [ ] 能说出 4 种内存错误的区别
- [ ] 能讲出 3 条"嵌入式为何慎用 malloc"的理由

---

## Day 12 — 结构体 / 联合体 / 枚举 / 位域

> 这一天的内容**直接对应硬件寄存器**。学完你就能看懂 STM32 的 `GPIO_TypeDef` 了。

### 12.1 结构体基础 ★
`work\d12\struct_basic.c`

```c
struct Student { char name[16]; int id; float score; };
typedef struct Student Student;    /* 之后可以只写 Student */

void print_student(const Student *s);        /* 传指针，避免拷贝 */
void set_score(Student *s, float score);     /* 要改就传指针 */
```

要求：结构体数组存 3 个学生，实现按分数排序、按名字查找。

### 12.2 内存对齐（必考 + 必懂）★★
`work\d12\align.c`

```c
struct A { char a; int b; short c; };
struct B { int b; short c; char a; };   /* 只是换顺序 */
```

打印 `sizeof(struct A)` 和 `sizeof(struct B)`，**先手算预测**。
再用 `offsetof`（需要 `#include <stddef.h>`）打印每个成员的偏移，验证你的计算。

**必须回答：**
- 为什么 `A` 是 12 字节而不是 7？
- 对齐规则是什么？（每个成员起始偏移必须是自身大小的整数倍；结构体总大小是最大成员大小的整数倍）
- 为什么把 `int` 放前面能省 4 字节？
- 在单片机里，为了省 RAM，**结构体成员顺序该怎么排**？

> 单片机 RAM 只有几十 KB，一个结构体浪费 4 字节，存 1000 个就浪费 4KB。这是真金白银。

### 12.3 union：类型双关 ★
`work\d12\union.c`

```c
union FloatBits { float f; unsigned u; };

union FloatBits fb;
fb.f = 3.14f;
printf("0x%08X\n", fb.u);        /* 直接看到 float 的二进制表示 */
```

要求：
- 打印 1.0f、-1.0f、0.5f 的位模式，自己分析符号位/指数位/尾数位
- 写 `int is_little_endian(void)` 检测字节序（用 union 或指针都行）
- **回答：** 你的电脑是小端还是大端？51 单片机呢？STM32 呢？（答案：都是小端；但网络字节序是大端——Day 16 会用到）

### 12.4 位域模拟寄存器 ★★
`work\d12\bitfield.c`

```c
struct CtrlReg {
    unsigned enable   : 1;    /* bit 0 */
    unsigned mode     : 3;    /* bit 1-3 */
    unsigned irq      : 1;    /* bit 4 */
    unsigned reserved : 11;   /* bit 5-15 */
};
```

要求：
- 打印 `sizeof(struct CtrlReg)`
- 设置 `enable=1, mode=5, irq=1`，然后把整个结构体按十六进制打印（用 `unsigned short` 指针强制转型），验证位布局
- **写注释说明位域的坑：** 位域的内存布局是**编译器实现定义**的（不同编译器、大小端排列可能不同），所以**真正的硬件驱动不用位域，用位运算**。位域只用于"自己程序内部的紧凑标志位"。

> 这个坑很多人不知道，面试时说出来很加分。

### 12.5 枚举
`work\d12\enum.c`

```c
typedef enum { STATE_IDLE, STATE_RUN, STATE_ERR } State;
```
配合 `switch` 写一个状态打印函数。**为什么用 enum 而不是 `#define`？**（类型检查、调试器能显示名字、可以限制取值范围）

### Day 12 验收标准
- [ ] `sizeof(struct A)` 能口算，结果正确
- [ ] 能调成员顺序把结构体从 12 压到 8
- [ ] 能说出自己机器的字节序，且知道 51/STM32 是小端
- [ ] 知道位域不可移植，工程上用位运算代替

---

## Day 13 — 单链表（结构体 + 指针的终极组合）

> 为什么大一就要写链表？不是为了考试，是为了**练"用指针管理内存"的手感**。链表写通了，你就能看懂 RTOS 的就绪队列、驱动的设备链表、文件系统的目录树。

### 13.1 单链表全套 ★★
`work\d13\list.c`

```c
typedef struct Node {
    int value;
    struct Node *next;
} Node;

Node *list_create(int value);          /* 新建一个节点 */
void  list_push_front(Node **head, int v);
void  list_push_back (Node **head, int v);
Node *list_find(Node *head, int v);
int   list_remove(Node **head, int v); /* 删除第一个值为 v 的，成功返回 1 */
void  list_print(Node *head);
void  list_free(Node **head);          /* 全部释放，头指针置 NULL */
int   list_length(Node *head);
```

**关键点（每个都要想清楚）：**
- 为什么 `push_front` 要传 `Node **head` 而不是 `Node *head`？（回到 Day 8 的二级指针图）
- **删除头节点**是最容易错的：`Node *p = *head; *head = p->next; free(p);`
- `list_free` 里为什么不能 `free(p); p = p->next;`？（必须先存 `next`）

### 13.2 反转链表 ★★
`work\d13\reverse.c`

```c
Node *list_reverse(Node *head);    /* 迭代版，三指针 */
```

画图！三个指针 `prev / cur / next` 在纸上走一遍 3 个节点。**这是面试出现频率最高的链表题。**

再写递归版：
```c
Node *list_reverse_rec(Node *head);
```
理解它为什么能用递归（栈帮我们存了 `prev`）。

### 13.3 进阶：快慢指针
`work\d13\two_pointers.c`

- `Node *list_middle(Node *head)`：返回中间节点（快指针走两步、慢指针走一步）
- `int list_has_cycle(Node *head)`：检测环（Floyd 判圈）

**技巧提示：** 想做环测试，需要手动把尾节点指回中间节点，造一个环出来。

### 13.4 链表 vs 数组
在 `work\d13\compare.md` 里写一个 5 行对比表：插入、删除、随机访问、内存开销、缓存友好性。
**结论一句话：** 单片机里到底该用数组还是链表？（提示：链表每次 `malloc` 一次，碎片风险；工程上常用"静态节点池 + 空闲链表"）

### Day 13 验收标准
- [ ] 6 个基础函数全通过测试（含空链表、单节点、删头、删尾）
- [ ] 能不看书写出反转（迭代版）
- [ ] `list_free` 后没有内存泄漏（用计数器或肉眼审代码）
- [ ] 能说出链表在嵌入式里的真实用法

---

## Day 14 — 周测 2

**规则：不许查资料，不许看前几天的代码。** 每题限时写。

### 第一部分：盲写 4 个内存函数（40 分）★★
`work\d14\my_mem.c`

```c
void *my_memcpy (void *dst, const void *src, size_t n);
void *my_memmove(void *dst, const void *src, size_t n);
void *my_memset (void *s, int c, size_t n);
int   my_strcmp (const char *a, const char *b);
```

**`my_memmove` 是关键：** 它必须处理内存重叠（`memcpy` 不处理）。测试用例：

```c
char buf[16] = "0123456789";
my_memmove(buf + 2, buf, 5);   /* 期待 "0101234789" */
my_memmove(buf, buf + 2, 5);   /* 期待前 5 字节变成原来 buf[2..6] */
```

**必答：** 为什么要从后往前拷贝？（重叠时 `dst > src`）

### 第二部分：链表（30 分）
现写一个单链表，支持：尾插 10 个数、删除所有偶数、反转、打印、释放。**一次写完不调试成功**才算过。

### 第三部分：计算题（30 分，写在纸上）

1. 一个 32 位机器，`struct { char c; double d; short s; }` 的 `sizeof` 是多少？画出内存布局。
2. `int a[5]; int *p = a; p += 2;` 后 `p[-1]` 是哪个元素？
3. 下面输出什么？
   ```c
   char *s = "hello";
   printf("%d\n", (int)sizeof(s));
   printf("%d\n", (int)sizeof("hello"));
   ```
4. `int *p = malloc(10);` 有几个错？（提示：类型不匹配 + 大小算错 + 没判 NULL + 没释放）

**判分：**
- ≥ 80：Week 3 正常推进
- 60–79：把 Day 8–13 的崩溃实验重做一遍
- < 60：**Week 2 重做**。指针这关过不去，后面全是痛苦。
