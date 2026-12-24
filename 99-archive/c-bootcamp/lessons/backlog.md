# 补课包：所有还没交的题（2026-10-27 盘点）

> 盘点结果：**欠 8 题，约 4.6 小时**。按优先级排好了，从上往下做。
> 每题都给了「题面 / 文件 / 验收」，照抄 `week1.md`，没有改题。
> 讲解放哪：1.x → `lessons/lesson-01.md`；4.x → `lessons/lesson-03.md`；2.x 看本文末尾的速查。

## 总览

| # | 题号 | 题目 | 文件 | 时长 | 级别 | 状态 |
|---|---|---|---|---|---|---|
| 1 | 1.1 | 你好，编译器 | `work\d01\hello.c` | 15 min | P1 | ☐ |
| 2 | 1.2 | sizeof 探针 ★ | `work\d01\sizeof_probe.c` | 30 min | P1 | ☐ |
| 3 | 2.1 | bitops 库 ★ | `work\d02\bitops.c` | 40 min | **P0** | ☐ |
| 4 | 2.5 | 有符号/无符号陷阱 ★ | `work\d02\signed_trap.c` | 25 min | **P0** | ☐ |
| 5 | 1.5 | scanf 的坑 | `work\d01\scanf_trap.c` | 20 min | P1 | ☐ |
| 6 | 4.1 | 汉诺塔 ★ | `work\d04\hanoi.c` | 45 min | **P0** | ☐ |
| 7 | 4.2 | 阶乘两种写法 | `work\d04\factorial.c` | 45 min | P1 | ☐ |
| 8 | 3.1 | 埃氏筛素数 ★ | `work\d03\sieve.c` | 50 min | P1（可丢） | ☐ |

**明确不补（已丢弃）**：1.3 温度表、1.4 猜数字、2.2 打印二进制、2.3 判断 2 的幂、2.4 异或交换、2.6 循环左移、3.2 九九表、3.3 水仙花、3.4 百钱买百鸡、3.6 菱形。这些是纯语法重复，补它们的时间不如用来把 P0 写熟。

---

## 1) 1.1 你好，编译器（15 min）

`work\d01\hello.c`

输出你的学号、姓名拼音、专业，格式自定，要求有分隔线。

```text
=========================
  Student : ZHANG SAN
  ID      : 2024xxxxxx
  Major   : Integrated Circuits
=========================
```

**验收**
- [ ] 能编译运行
- [ ] 零警告
- [ ] 分隔线严格对齐（用 `%-19s` 这类宽度控制，不许手打空格凑）
- [ ] `printf` 里不出现中文

**提示**：两条 `|` 之间必须正好 30 列；`| Student : ` 占 11 列；补空格数 = 宽度 − `strlen(文字)`。

---

## 2) 1.2 sizeof 探针 ★（30 min）

`work\d01\sizeof_probe.c`

**先写下预测值**（写在注释里），再运行对照。打印这些类型的 `sizeof`：

`char` / `short` / `int` / `long` / `long long` / `float` / `double` / `int*` / `char*` / `double*` / `char[10]`

输出三列对齐：`type / predict / actual`。

**必须写进注释的两个答案**
- `long` 和 `int` 在你的机器上一样大吗？
- 为什么所有指针都是同一个字节数？值是多少？

**验收**
- [ ] 零警告
- [ ] 三列对齐
- [ ] 11 项都有 predict 和 actual
- [ ] 两个问题都有答案

**提示**：`sizeof` 返回 `size_t`，要写 `(int)sizeof(x)` 再用 `%d`。

---

## 3) 2.1 bitops 库 ★（40 min，P0）

`work\d02\bitops.c`

实现这 5 个函数（**全部用 `unsigned int`**），并在 `main` 里做自测：

```c
unsigned set_bit   (unsigned x, int n);   /* 把第 n 位置 1 */
unsigned clear_bit (unsigned x, int n);   /* 把第 n 位清 0 */
unsigned toggle_bit(unsigned x, int n);   /* 把第 n 位取反 */
int      test_bit  (unsigned x, int n);   /* 第 n 位是 1 返回 1，否则 0 */
int      popcount  (unsigned x);          /* 二进制里 1 的个数 */
```

**验收**
- [ ] `test_bit(set_bit(0, 7), 7) == 1`
- [ ] `popcount(0xFFFFFFFF) == 32`
- [ ] `popcount(0) == 0`
- [ ] `set_bit(x, 31)` 不崩、不对符号位出错
- [ ] 零警告

**提示**：`popcount` 先写笨办法（循环 32 次），再写 Brian Kernighan 法 `while (x) { x &= x - 1; n++; }`，并想清楚它为什么循环次数恰好等于 1 的个数。

---

## 4) 2.5 有符号 / 无符号陷阱（25 min，P0）

`work\d02\signed_trap.c`

写代码验证并解释这三件事，每条把"为什么"写进注释：

```c
unsigned a = 1;
int b = -1;
if (a > b) printf("1 > -1\n"); else printf("WTF\n");   /* 会走哪个分支？ */

char c = 200;  printf("%d\n", c);      /* 打印什么？你的 char 有符号吗？ */
printf("%u\n", -1);                    /* 打印 4294967295，为什么？ */
```

再补一个：

```c
for (unsigned i = 10; i >= 0; i--) { /* 会怎样？ */ }
```

**验收**
- [ ] 四段都跑过，现象记录在注释里
- [ ] 能用"整型提升 + 无符号转换"解释 `a > b`
- [ ] 知道自己的 `char` 是否有符号（用 `CHAR_MIN` 验证）

---

## 5) 1.5 scanf 的坑（20 min）

`work\d01\scanf_trap.c`

按下面这样写，运行，观察发生了什么：

```c
int n;
char name[32];
scanf("%d", &n);
fgets(name, sizeof(name), stdin);
printf("[%s]\n", name);
```

**要求**
- [ ] 记录现象：`name` 读到的是空的吗？为什么？
- [ ] 修复它（在 `scanf` 后加 `while (getchar() != '\n');`），并说清每一步在干嘛
- [ ] 把 `fgets` 读到的末尾 `'\n'` 去掉

---

## 6) 4.1 汉诺塔 ★（45 min，P0）

`work\d04\hanoi.c`

`int hanoi(int n, char from, char to, char via)`：打印每一步，**返回步数**。

```text
input : 3
output:
  Move disk 1: A -> C
  ...
  total moves = 7
```

**要求**
- [ ] 写 `expect_moves(n)` 算 `2^n - 1`，和不一致就打印 `MISMATCH`
- [ ] **用手画出 n=3 时的递归调用树**（这道题的图比代码重要）

**验收**
- [ ] `n=3` → 7 步；`n=4` → 15；`n=10` → 1023
- [ ] 每一步合法（大盘不压小盘）
- [ ] 零警告

---

## 7) 4.2 阶乘的两种写法（45 min）

`work\d04\factorial.c`

递归版 + 迭代版，n = 20 用 `unsigned long long`。n > 20 时打印 `too big`。

**要求**
- [ ] 两个版本对 n = 1…20 输出完全一致
- [ ] n > 20 不计算、不崩
- [ ] 表格输出：`n`、`fact_rec`、`fact_iter`、`一致?`
- [ ] 注释回答：`fact_rec(20)` 递归几层？为什么 21! 装不下 `unsigned long long`？

**验收**
- [ ] `20! = 2432902008176640000`
- [ ] 零警告，且用了 `%I64u`（不是 `%llu`——你这版 MinGW 会警告）

---

## 8) 3.1 埃氏筛素数 ★（50 min，时间紧可丢）

`work\d03\sieve.c`

求 100000 以内所有素数，输出**个数**和**最大的 10 个**。

```text
count = 9592
last 10: 99877 99881 99901 99907 99923 99929 99961 99971 99989 99991
```

**要求**：`int is_prime[N]` 或 `char` 数组做筛子；外层循环只到 `sqrt(N)`（写成 `i <= N / i`）；用 `clock()` 计时。

**验收**
- [ ] `count = 9592`
- [ ] 最后 10 个对得上
- [ ] 10 万以内跑在几十毫秒内（超过 1 秒说明写成朴素试除）

---

## 附录：2.x 的位运算速查（没有单独讲义，看这里）

| 目的 | 写法 | 说明 |
|---|---|---|
| 第 n 位置 1 | `x \| (1u << n)` | 用 `1u`，不要用 `1`（`1 << 31` 是有符号溢出） |
| 第 n 位清 0 | `x & ~(1u << n)` | `~` 要把那一位以外全变 1 |
| 第 n 位取反 | `x ^ (1u << n)` | 异或 1 会翻转 |
| 测试第 n 位 | `(x >> n) & 1u` | 结果是 0 或 1 |
| 清掉最低位的 1 | `x & (x - 1)` | 循环次数 = 1 的个数 |
| 只留最低位的 1 | `x & (unsigned)(-(int)x)` | 补码技巧 |
| 判断 2 的幂 | `x && !(x & (x - 1))` | 前面那个 `x &&` 是防 0 |

三个必须记住的陷阱：

1. **`1 << 31` 是未定义行为**（有符号左移溢出），写 `1u << 31`。
2. **`char c = 200;`** 在你这台机器上 `c` 是有符号的，存不下 200，会变成 **-56**。
3. **有符号和无符号比较时，有符号会被转成无符号**：`1 > -1` 会判成**假**，因为 `-1` 变成了 4294967295。
