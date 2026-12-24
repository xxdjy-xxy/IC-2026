# -*- coding: utf-8 -*-
"""生成第 3 课、第 4 课的讲义 DOCX（供离线阅读 / 打印）。"""

from docx import Document
from docx.shared import Pt, Cm, RGBColor
from docx.enum.text import WD_ALIGN_PARAGRAPH
from docx.enum.table import WD_TABLE_ALIGNMENT
from docx.oxml.ns import qn
from docx.oxml import OxmlElement

CN_FONT = "微软雅黑"
MONO_FONT = "Consolas"


# ---------------------------------------------------------------- helpers
def set_run_font(run, name=CN_FONT, size=None, bold=None, color=None):
    run.font.name = name
    run._element.rPr.rFonts.set(qn("w:eastAsia"), name)
    if size is not None:
        run.font.size = Pt(size)
    if bold is not None:
        run.font.bold = bold
    if color is not None:
        run.font.color.rgb = RGBColor(*color)


def shade_paragraph(paragraph, fill="F4F5F7"):
    pPr = paragraph._p.get_or_add_pPr()
    shd = OxmlElement("w:shd")
    shd.set(qn("w:val"), "clear")
    shd.set(qn("w:color"), "auto")
    shd.set(qn("w:fill"), fill)
    pPr.append(shd)


def new_document():
    doc = Document()
    section = doc.sections[0]
    section.page_width = Cm(21.0)
    section.page_height = Cm(29.7)
    section.top_margin = Cm(2.0)
    section.bottom_margin = Cm(2.0)
    section.left_margin = Cm(2.2)
    section.right_margin = Cm(2.2)

    style = doc.styles["Normal"]
    style.font.name = CN_FONT
    style.font.size = Pt(10.5)
    style.element.rPr.rFonts.set(qn("w:eastAsia"), CN_FONT)
    pf = style.paragraph_format
    pf.line_spacing = 1.45
    pf.space_after = Pt(4)
    return doc


def title_block(doc, main, sub):
    p = doc.add_paragraph()
    p.paragraph_format.space_after = Pt(2)
    set_run_font(p.add_run(main), size=19, bold=True, color=(0x1A, 0x1A, 0x1A))
    p2 = doc.add_paragraph()
    p2.paragraph_format.space_after = Pt(12)
    set_run_font(p2.add_run(sub), size=9.5, color=(0x77, 0x77, 0x77))
    # 分隔线
    pPr = p2._p.get_or_add_pPr()
    bdr = OxmlElement("w:pBdr")
    bottom = OxmlElement("w:bottom")
    bottom.set(qn("w:val"), "single")
    bottom.set(qn("w:sz"), "8")
    bottom.set(qn("w:color"), "BBBBBB")
    bdr.append(bottom)
    pPr.append(bdr)


def h1(doc, text):
    p = doc.add_paragraph()
    p.paragraph_format.space_before = Pt(14)
    p.paragraph_format.space_after = Pt(6)
    p.paragraph_format.keep_with_next = True
    set_run_font(p.add_run(text), size=13.5, bold=True, color=(0x0B, 0x4F, 0x9E))
    return p


def h2(doc, text):
    p = doc.add_paragraph()
    p.paragraph_format.space_before = Pt(8)
    p.paragraph_format.space_after = Pt(3)
    p.paragraph_format.keep_with_next = True
    set_run_font(p.add_run(text), size=11.5, bold=True, color=(0x1A, 0x1A, 0x1A))
    return p


def para(doc, text, bold_prefix=None):
    p = doc.add_paragraph()
    if bold_prefix:
        set_run_font(p.add_run(bold_prefix), bold=True)
    set_run_font(p.add_run(text))
    return p


def bullet(doc, text, bold_prefix=None):
    p = doc.add_paragraph(style="List Bullet")
    p.paragraph_format.space_after = Pt(2)
    p.paragraph_format.left_indent = Cm(0.75)
    if bold_prefix:
        set_run_font(p.add_run(bold_prefix), bold=True)
    set_run_font(p.add_run(text))
    return p


def numbered(doc, text, bold_prefix=None):
    p = doc.add_paragraph(style="List Number")
    p.paragraph_format.space_after = Pt(2)
    p.paragraph_format.left_indent = Cm(0.75)
    if bold_prefix:
        set_run_font(p.add_run(bold_prefix), bold=True)
    set_run_font(p.add_run(text))
    return p


def code(doc, text):
    p = doc.add_paragraph()
    pf = p.paragraph_format
    pf.left_indent = Cm(0.4)
    pf.space_before = Pt(4)
    pf.space_after = Pt(6)
    pf.line_spacing = 1.15
    lines = text.strip("\n").split("\n")
    for i, line in enumerate(lines):
        run = p.add_run(line)
        run.font.name = MONO_FONT
        run._element.rPr.rFonts.set(qn("w:eastAsia"), MONO_FONT)
        run.font.size = Pt(9)
        if i != len(lines) - 1:
            run.add_break()
    shade_paragraph(p)
    return p


def note(doc, text, label="注意"):
    p = doc.add_paragraph()
    pf = p.paragraph_format
    pf.left_indent = Cm(0.3)
    pf.space_before = Pt(4)
    pf.space_after = Pt(6)
    set_run_font(p.add_run(label + "　"), size=10, bold=True, color=(0xB0, 0x3A, 0x00))
    set_run_font(p.add_run(text), size=10)
    shade_paragraph(p, fill="FDF3E7")
    return p


def keep_table_together(t):
    """行内不断页（cantSplit）+ 除最后一行外都 keep_with_next，让整张表尽量不被拆开。"""
    rows = t.rows
    for idx, row in enumerate(rows):
        trPr = row._tr.get_or_add_trPr()
        cant = OxmlElement("w:cantSplit")
        trPr.append(cant)
        if idx < len(rows) - 1:
            for cell in row.cells:
                for p in cell.paragraphs:
                    p.paragraph_format.keep_with_next = True


def table(doc, header, rows, widths=None):
    t = doc.add_table(rows=1, cols=len(header))
    t.style = "Table Grid"
    t.alignment = WD_TABLE_ALIGNMENT.CENTER
    t.autofit = False

    tblPr = t._tbl.tblPr
    layout = OxmlElement("w:tblLayout")
    layout.set(qn("w:type"), "fixed")
    tblPr.append(layout)
    if widths:
        total_tw = int(sum(widths) * 567)
        tw = OxmlElement("w:tblW")
        tw.set(qn("w:w"), str(total_tw))
        tw.set(qn("w:type"), "dxa")
        tblPr.append(tw)

    hdr = t.rows[0].cells
    for i, h in enumerate(header):
        hdr[i].text = ""
        p = hdr[i].paragraphs[0]
        p.paragraph_format.space_after = Pt(2)
        set_run_font(p.add_run(h), size=9.5, bold=True)
        tcPr = hdr[i]._tc.get_or_add_tcPr()
        shd = OxmlElement("w:shd")
        shd.set(qn("w:val"), "clear")
        shd.set(qn("w:fill"), "E8EEF7")
        tcPr.append(shd)
    for row in rows:
        cells = t.add_row().cells
        for i, val in enumerate(row):
            cells[i].text = ""
            p = cells[i].paragraphs[0]
            p.paragraph_format.space_after = Pt(2)
            set_run_font(p.add_run(str(val)), size=9.5)
    if widths:
        grid = t._tbl.find(qn("w:tblGrid"))
        if grid is not None:
            for gc, w in zip(grid.findall(qn("w:gridCol")), widths):
                gc.set(qn("w:w"), str(int(w * 567)))
        for r in t.rows:
            for i, w in enumerate(widths):
                cell = r.cells[i]
                cell.width = Cm(w)
                tcPr = cell._tc.get_or_add_tcPr()
                tcW = tcPr.find(qn("w:tcW"))
                if tcW is None:
                    tcW = OxmlElement("w:tcW")
                    tcPr.append(tcW)
                tcW.set(qn("w:w"), str(int(w * 567)))
                tcW.set(qn("w:type"), "dxa")
    keep_table_together(t)
    doc.add_paragraph().paragraph_format.space_after = Pt(0)
    return t


def deliver_tail(doc, footer_text):
    p = doc.add_paragraph()
    p.paragraph_format.space_before = Pt(16)
    set_run_font(p.add_run(footer_text), size=8.5, color=(0x88, 0x88, 0x88))


# ---------------------------------------------------------------- 第 3 课
def build_lesson3(path):
    doc = new_document()
    title_block(
        doc,
        "第 3 课　递归：让函数调用它自己",
        "C 语言 · 集成电路 · 每天 2 小时　|　2026-10-27　|　配套代码：c-bootcamp\\work\\d04\\",
    )

    h1(doc, "本课收获")
    numbered(doc, "知道函数被调用时内存里发生了什么（栈帧），并由此解释\"值传递\"")
    numbered(doc, "能写出递归的三要素，并说出\"忘了基准情形\"会怎样")
    numbered(doc, "能手写汉诺塔，并解释为什么 3 行代码能解决 2ⁿ−1 步的问题")
    numbered(doc, "会在递归和迭代之间做选择，知道递归的代价")

    h1(doc, "一、函数调用时，内存里发生了什么")
    para(doc, "调用一个函数，系统在栈（stack）上给它开一块空间，叫栈帧，里面放三样东西：")
    bullet(doc, "传进来的参数——是一份副本，不是原件", "参数：")
    bullet(doc, "执行完回到哪一行", "返回地址：")
    bullet(doc, "这个函数自己的局部变量", "局部变量：")
    para(doc, "所以下面这段代码打印的是 1，不是 99：")
    code(doc, """
void f(int x) { x = 99; }        /* 改的是副本 */

int main(void) {
    int a = 1;
    f(a);
    printf("%d\\n", a);           /* 输出 1 */
}
""")
    note(doc, "\"值传递\"的真相不是\"传值不传地址\"这么玄，而是：函数拿到的是栈上另开的一份副本。")

    h2(doc, "递归 = 同一个函数在栈上被开了很多份")
    para(doc,
         "每一份有自己的参数、自己的局部变量，互不干扰。这是理解递归的关键——"
         "不是\"跳回函数开头\"，而是\"又建了一张新的栈帧\"。")

    h1(doc, "二、递归的三要素")
    table(doc,
          ["要素", "含义", "缺了会怎样"],
          [
              ["基准情形", "什么情况下不再调用自己，直接返回", "死递归 → 栈溢出 → 崩溃"],
              ["缩小规模", "每次调用，参数必须更接近基准情形", "同上，永远到不了底"],
              ["组合", "用子问题的结果拼出本层答案", "逻辑错，或者干脆没写返回"],
          ],
          widths=[2.6, 7.6, 6.4])
    para(doc, "阶乘是最干净的例子：")
    code(doc, """
unsigned long long fact(int n)
{
    if (n <= 1) return 1;                          /* ① 基准情形 */
    return (unsigned long long)n * fact(n - 1);    /* ② 规模减 1   ③ 乘起来 */
}
""")
    para(doc, "递归本身不神秘，它只是把\"从 1 乘到 n\"换成了\"n 乘以 (从 1 乘到 n−1)\"。")

    h1(doc, "三、汉诺塔：把 n−1 个盘子当成一个整体")
    para(doc, "规则：三根柱子 A、B、C，n 个盘子从 A 全部搬到 C，一次一个，大盘不能压小盘。")
    para(doc, "递归的全部智慧就在这三步：")
    table(doc,
          ["步骤", "动作"],
          [
              ["第 1 步", "把上面 n−1 个从 A 搬到 B（借助 C）← 规模更小、形状一样的问题"],
              ["第 2 步", "把最大的那一个从 A 搬到 C ← 一步搞定"],
              ["第 3 步", "把 n−1 个从 B 搬到 C（借助 A）← 又是同样的问题"],
          ],
          widths=[2.2, 14.4])
    code(doc, """
void hanoi(int n, char from, char to, char via)
{
    if (n == 0) return;                            /* 基准情形：没盘子可搬了 */
    hanoi(n - 1, from, via, to);                   /* ① n-1 个 从 from 到 via */
    printf("disk %d : %c -> %c\\n", n, from, to);   /* ② 最大那个 */
    hanoi(n - 1, via, to, from);                   /* ③ n-1 个 从 via 到 to */
}
""")
    para(doc,
         "为什么这么短：你不需要在脑子里跟踪每一步，只要相信 hanoi(n-1, ...) 一定能正确搬完——"
         "这叫递归假设。不信它，你就会手工展开每一层，然后晕掉。")
    h2(doc, "步数：每加一个盘子，翻一倍")
    table(doc,
          ["盘子数 n", "3", "4", "10", "20", "64"],
          [["步数 2ⁿ−1", "7", "15", "1023", "1048575", "约 1.8×10¹⁹"]],
          widths=[3.4, 2.2, 2.2, 2.6, 3.0, 3.2])
    para(doc, "T(n) = 2·T(n−1) + 1，解出来就是 2ⁿ−1。这就是 64 个盘子要搬 5845 亿年的原因。")

    h1(doc, "四、递归 vs 迭代：什么时候用哪个")
    table(doc,
          ["", "递归", "迭代（循环）"],
          [
              ["代码", "短，贴合数学定义", "稍长，但每一步都显式"],
              ["代价", "每层占一个栈帧", "几乎零开销"],
              ["风险", "层数深了栈溢出", "不会"],
              ["适合", "天然分治：汉诺塔、树、快排", "线性累加、查找、绝大多数日常任务"],
          ],
          widths=[2.6, 6.6, 7.4])
    note(doc,
         "朴素递归算斐波那契 fib(n)=fib(n-1)+fib(n-2)，会重复计算同一个子问题，"
         "fib(35) 要调用约 3000 万次。下一课专门讲这件事。")
    para(doc, "选法只有一句：问题能不能分成两个更小的同类问题？能就用递归，不能就用循环。")

    h1(doc, "五、常见坑")
    table(doc,
          ["现象", "真正的原因", "怎么改"],
          [
              ["程序直接崩，无输出", "没有基准情形，或规模没缩小", "检查 if (n == 0) return; 和参数是否在变小"],
              ["control reaches end of non-void function", "分支之外没写 return", "每个出口都要有返回值"],
              ["汉诺塔步数对但顺序错", "三个参数传反了", "念一遍\"从 from 到 to，借助 via\"再对参数"],
              ["20! 结果是 0 或负数", "用 int 存了", "返回类型必须是 unsigned long long"],
              ["打印 64 位整数报警告", "用了 %llu", "这套 MinGW 上写 %I64u"],
          ],
          widths=[4.6, 5.4, 6.6])

    h1(doc, "六、配套练习")
    table(doc,
          ["类型", "内容", "验收"],
          [
              ["OJ", "1014 阶乘求和", "AC"],
              ["OJ", "1022 筛选N以内的素数", "AC"],
              ["底层", "4.1 汉诺塔 → work\\d04\\hanoi.c", "n=3→7 步，n=10→1023 步"],
              ["底层", "4.2 阶乘两种写法 → work\\d04\\factorial.c", "20! = 2432902008176640000"],
          ],
          widths=[2.0, 9.6, 5.0])
    para(doc, "4.1 必须做的一件事：用手画出 n=3 的递归调用树。这张图比代码重要。")

    deliver_tail(doc, "C 语言 30 天计划 · 第 3 课　|　讲义随排期更新，以 schedule-1.5h.md 为准")
    doc.save(path)


# ---------------------------------------------------------------- 第 4 课
def build_lesson4(path):
    doc = new_document()
    title_block(
        doc,
        "第 4 课　递归的代价：从 fib 到 gcd",
        "C 语言 · 集成电路 · 每天 2 小时　|　2026-10-28　|　配套代码：c-bootcamp\\work\\d04\\",
    )

    h1(doc, "本课收获")
    numbered(doc, "算得出朴素递归 fib 到底调用了多少次，并解释\"为什么会指数爆炸\"")
    numbered(doc, "会用记忆化和递推两种办法把它降到 O(n)")
    numbered(doc, "分得清\"递归深度\"和\"调用次数\"——这是两个完全不同的东西")
    numbered(doc, "会写欧几里得算法（递归 / 迭代两版），知道 lcm 怎么算不会溢出")

    h1(doc, "一、朴素 fib 为什么慢得离谱")
    code(doc, """
int fib(int n) { return n < 2 ? n : fib(n - 1) + fib(n - 2); }
""")
    para(doc, "它慢的原因只有一个：同一个子问题被重复算了很多遍。画出 fib(5) 的调用树就能看到：")
    code(doc, """
                    fib(5)
              fib(4)        fib(3)
          fib(3)  fib(2)  fib(2)  fib(1)
      fib(2) fib(1) ...
""")
    para(doc, "fib(3) 被算了 2 次，fib(2) 被算了 3 次。n 每加 1，调用次数几乎翻倍——这就是指数爆炸。")
    h2(doc, "调用次数可以算出来")
    para(doc, "记 C(n) 为算 fib(n) 的总调用次数，有 C(n) = C(n−1) + C(n−2) + 1，解得 C(n) = 2·F(n+1) − 1。")
    table(doc,
          ["n", "20", "25", "30", "35", "40"],
          [
              ["调用次数", "约 2.2 万", "约 24 万", "约 269 万", "约 2986 万", "约 3.3 亿"],
              ["耗时（参考）", "瞬间", "瞬间", "几秒", "十几秒", "好几分钟"],
          ],
          widths=[3.0, 2.6, 2.6, 2.8, 2.8, 2.8])
    note(doc,
         "最容易搞混的一点：fib(35) 的递归深度只有 35 层，栈完全撑得住；"
         "爆掉的不是栈，是时间。深度和调用次数是两个概念。",
         label="重点")

    h1(doc, "二、三条出路")
    table(doc,
          ["办法", "做法", "复杂度", "适用"],
          [
              ["记忆化", "自顶向下递归 + 数组缓存已算过的值", "时间 O(n)，空间 O(n)", "递归天然好写，又不想慢"],
              ["递推", "自底向上循环，用前两项推下一项", "时间 O(n)，空间 O(1)", "有明确递推式时首选"],
              ["尾递归", "把递归改写成尾调用", "语言不保证优化", "C 里不要指望，了解即可"],
          ],
          widths=[2.4, 6.4, 3.9, 3.9])

    h1(doc, "三、记忆化怎么写")
    code(doc, """
/* 用 -1 表示\"还没算过\"，不能用 0 —— 因为 fib(0) 的结果正好是 0 */
static long long memo[100];

long long fib_memo(int n)
{
    if (n < 2) return n;
    if (memo[n] != -1) return memo[n];      /* 算过就直接拿 */
    memo[n] = fib_memo(n - 1) + fib_memo(n - 2);
    return memo[n];
}

/* 初始化 */
for (int i = 0; i < 100; i++) memo[i] = -1;
""")
    note(doc,
         "为什么初始化成 −1 而不是 0：如果初始值用 0，你就分不清\"这个值是真的 0\""
         "和\"这个值还没算\"，fib(0)=0 会被反复重算，记忆化直接失效。")

    h2(doc, "递推版（最快，也最短）")
    code(doc, """
long long fib_iter(int n)
{
    long long a = 0, b = 1;      /* a = fib(0), b = fib(1) */
    for (int i = 0; i < n; i++) {
        long long t = a + b;
        a = b;
        b = t;
    }
    return a;
}
""")
    para(doc, "三行核心代码，O(n) 时间、O(1) 空间、没有栈溢出风险。")

    h1(doc, "四、欧几里得算法：gcd 与 lcm")
    para(doc, "求最大公约数，2000 年前的办法：gcd(a, b) = gcd(b, a % b)，直到 b 为 0。")
    code(doc, """
/* 递归版 */
int gcd_rec(int a, int b)
{
    if (b == 0) return a;
    return gcd_rec(b, a % b);
}

/* 迭代版（工程上更常用，没有栈风险） */
int gcd_iter(int a, int b)
{
    while (b != 0) {
        int t = a % b;
        a = b;
        b = t;
    }
    return a;
}
""")
    h2(doc, "lcm 的溢出陷阱")
    para(doc, "最小公倍数 lcm(a,b) = a / gcd(a,b) * b。看起来也可以写成 a * b / gcd，但那会溢出。")
    table(doc,
          ["写法", "结果", "问题"],
          [
              ["a * b / gcd(a, b)", "可能错", "a*b 先算，两个大数一乘就超出 int / long long"],
              ["a / gcd(a, b) * b", "正确", "先除后乘，中间结果不会超过最终结果"],
          ],
          widths=[5.6, 2.4, 8.6])
    note(doc, "这条规则要背：先除后乘。整数乘法的溢出，是单片机里最常见的\"算错了但不报错\"。")

    h1(doc, "五、递归到底什么时候用")
    table(doc,
          ["判据", "满足就用递归", "不满足就用循环"],
          [
              ["能分治", "问题能拆成两个更小的同类问题", "只是一个线性累加"],
              ["规模递减", "每次递归明显更小，且很快到基准", "参数几乎不变"],
              ["基准明确", "一眼能说出什么时候停", "说不清边界在哪"],
          ],
          widths=[2.8, 6.9, 6.9])
    para(doc, "汉诺塔、树的遍历、归并/快排 → 递归；求和、阶乘、求 gcd、找最值 → 循环。")

    h1(doc, "六、配套练习")
    table(doc,
          ["类型", "内容", "验收"],
          [
              ["OJ", "1004 母牛的故事（递推）", "AC"],
              ["OJ", "1027 自定义函数处理最大公约数与最小公倍数", "AC"],
              ["底层", "4.3 fib 三连 → work\\d04\\fib.c", "三个版本 fib(35) 耗时差 100 倍以上"],
              ["底层", "4.4 gcd / lcm → work\\d04\\gcd.c", "递归版与迭代版结果一致；lcm 用先除后乘"],
          ],
          widths=[2.0, 9.6, 5.0])
    para(doc, "4.3 的必答问题：fib(35) 三个版本各花多少毫秒？为什么差距这么大？")

    deliver_tail(doc, "C 语言 30 天计划 · 第 4 课　|　讲义随排期更新，以 schedule-1.5h.md 为准")
    doc.save(path)


# ---------------------------------------------------------------- 第 5 课
def build_lesson5(path):
    doc = new_document()
    title_block(
        doc,
        "第 5 课　怎么做题：从手算到代码",
        "C 语言 · 集成电路 · 方法论课（卡住时翻回来对照）　|　2026-10-29",
    )

    h1(doc, "本课收获")
    numbered(doc, "知道\"看懂代码\"和\"会写代码\"之间缺的是什么")
    numbered(doc, "会用五步法把任何一道题拆成可写的代码")
    numbered(doc, "会用三个信号找出\"重复动作\"，从而写出循环")
    numbered(doc, "卡住时能判断自己断在哪一步，而不是干瞪眼")

    h1(doc, "一、你缺的不是语法，是流程")
    para(doc, "\"能看懂代码、也懂知识点，但不知道从哪下手\"——这不是笨，是没人教过流程。")
    table(doc,
          ["能力", "怎么练出来的", "你现在"],
          [
              ["读懂代码", "看书、看视频、看别人的代码", "已经有了"],
              ["写出代码", "从题目出发，自己把过程拆成步骤", "缺这一步"],
          ],
          widths=[3.6, 10.0, 3.0])
    note(doc,
         "把\"看懂\"变成\"会写\"的桥只有一座：先在纸上用手算把过程演一遍，再把它翻译成代码。"
         "凡是跳过手算直接写代码的人，都会在\"不知道循环写几层\"上卡住。")

    h1(doc, "二、五步法（每道题都走，别跳）")
    table(doc,
          ["步骤", "做什么", "产出"],
          [
              ["1 抄样例", "把题目给的输入样例、输出样例逐字符抄下来", "知道输出到底长什么样（空格？换行？）"],
              ["2 手算一遍", "用纸笔把 N=10 的情况一步一步算出来，写成\"动作清单\"", "一张带动作的记录表"],
              ["3 找重复", "在动作清单里圈出\"同一句话换个数字再做一遍\"", "循环的轮廓"],
              ["4 找记忆", "手算时你脑子里记着什么？那就是变量/数组", "变量表"],
              ["5 先小后大", "先让最小例子（N=10）对上，再放大到 N=100000", "能跑的代码"],
          ],
          widths=[2.4, 8.2, 6.0])

    h1(doc, "三、第 2 步最重要：手算要写成\"动作清单\"")
    para(doc, "错误的手算：\"2、3、5、7、11、13、17、19 是素数\"。这是结果，不是过程，没用。")
    para(doc, "正确的手算（以筛素数 N=20 为例），写成你手上做了什么：")
    table(doc,
          ["#", "我做了什么", "具体"],
          [
              ["动作 1", "2 还活着 → 划掉它的倍数", "4、6、8、10、12、14、16、18、20（每次加 2）"],
              ["动作 2", "3 还活着 → 划掉它的倍数", "9、12、15、18（每次加 3）"],
              ["动作 3", "4 已经死了 → 什么都不做", "—"],
              ["动作 4", "5 还活着 → 划掉它的倍数", "25 > 20，停（每次加 5）"],
              ["动作 5", "6 已经死了 → 什么都不做", "—"],
          ],
          widths=[2.2, 6.4, 8.0])

    h1(doc, "四、怎么找\"重复动作\"：三个信号")
    table(doc,
          ["信号", "例子", "说明"],
          [
              ["心里说\"以此类推\"", "4、6、8……20", "后面不用再想，说明规律出现了"],
              ["出现\"每次加几\"", "每次 +2、每次 +i", "步长就是循环的增量"],
              ["同一句话换个数字再做一遍", "划 2 的倍数、划 3 的倍数、划 5 的倍数", "把数字换成字母 i，循环就出来了"],
          ],
          widths=[4.6, 6.2, 5.8])
    para(doc, "套用上面三个信号，筛素数的那句话是：")
    code(doc, """
如果 i 还活着:
    从 i*i 开始，每次加 i，把它们全部划掉
""")
    note(doc,
         "反过来判断：如果你写不出\"以此类推\"，说明样例算得太小或太随意，"
         "回去把 N=10 改成 N=20，把每一步都写下来，规律一定自己浮出来。")

    h2(doc, "为什么会有两层循环")
    para(doc, "因为重复里面还套着重复——这不是硬想出来的，是手算里本来就有的：")
    bullet(doc, "i 从 2 走到 sqrt(N)，\"轮到谁\"", "外层重复：")
    bullet(doc, "i 的倍数一个个划掉，\"每次加 i\"", "内层重复：")
    bullet(doc, "跳过已经被划掉的 i", "那个 if：")

    h1(doc, "五、案例 B：汉诺塔——不靠手算，靠\"降一级\"")
    para(doc, "汉诺塔看不出循环，因为它不是一个\"数数\"的过程。它靠的是另一招：降一级。")
    table(doc,
          ["盘子数", "怎么做到的", "用到了什么"],
          [
              ["n = 1", "直接搬过去", "你天生会"],
              ["n = 2", "上面 1 个当\"一个整体\"搬到 B → 大的搬 C → 整体搬 C", "\"搬一个\"这个动作"],
              ["n = 3", "上面 2 个当\"一个整体\"搬到 B → 大的搬 C → 整体搬 C", "n=2 的做法"],
          ],
          widths=[2.2, 9.4, 5.0])
    note(doc,
         "递归成立的全部理由：我不需要会\"搬 3 个\"，我只需要会\"搬 2 个\"；"
         "\"搬 2 个\"又只需要会\"搬 1 个\"——而 1 个我天生会。"
         "所以代码里只写\"怎么用 n−1 解决 n\"，不写\"每一步具体怎么走\"。",
         label="关键")

    h1(doc, "六、案例 C：阶乘求和——两个初值陷阱")
    table(doc,
          ["要算什么", "初值", "循环体", "单位元"],
          [
              ["累加 1+2+…+n", "sum = 0", "sum += i", "加法的单位元是 0"],
              ["累乘 1×2×…×n", "a = 1", "a *= i", "乘法的单位元是 1"],
          ],
          widths=[5.2, 2.6, 3.0, 5.8])
    note(doc, "看到 += 写 0，看到 *= 写 1。写成 a=0 再连乘，结果永远是 0。")

    h1(doc, "七、卡住时，先判断断在哪一步")
    table(doc,
          ["症状", "断在哪", "回去做什么"],
          [
              ["完全不知道从哪开始", "第 2 步没做", "拿纸手算 N=10，写动作清单"],
              ["知道大概但写不出循环", "第 3 步：没找到重复", "用三个信号扫一遍动作清单"],
              ["循环写出来了，但不知道要存什么", "第 4 步：没找记忆", "问自己\"手算时我脑子里记着什么\""],
              ["代码能跑，答案不对", "第 5 步：样例太小", "用小数据手工对每一步"],
              ["一看就懂，一写就懵", "缺少自己写的次数", "关掉答案，从空白重写一遍"],
          ],
          widths=[6.0, 4.6, 6.0])

    h1(doc, "八、写代码时的三条硬规则")
    numbered(doc, "先把伪代码用中文写出来（读入什么、循环几次、输出什么），再翻译成 C。")
    numbered(doc, "一次只让一个部分对：先算对结果，再考虑输出格式。")
    numbered(doc, "卡 25 分钟就停下来：要么看提示，要么换题，别在一道上耗一晚上。")

    h1(doc, "九、配套练习")
    table(doc,
          ["题目", "练什么", "验收"],
          [
              ["1022 筛选N以内的素数", "五步法全流程（手算 → 循环 → 数组）", "AC"],
              ["4.1 汉诺塔（只摆不写）", "降一级的思路", "纸面能摆出 n=1/2/3 的步骤"],
              ["1014 阶乘求和（已完成）", "两个初值陷阱", "AC"],
          ],
          widths=[6.4, 6.6, 3.6])

    deliver_tail(doc, "C 语言 30 天计划 · 第 5 课（方法论）　|　卡住时翻回本文对照")
    doc.save(path)


if __name__ == "__main__":
    import os
    import sys

    out_dir = os.path.dirname(os.path.abspath(__file__))
    targets = sys.argv[1:] or ["3", "4", "5"]
    built = []
    for t in targets:
        if t == "3":
            p = os.path.join(out_dir, "第03课_递归入门.docx")
            build_lesson3(p)
            built.append(p)
        elif t == "4":
            p = os.path.join(out_dir, "第04课_递归的代价与gcd.docx")
            build_lesson4(p)
            built.append(p)
        elif t == "5":
            p = os.path.join(out_dir, "第05课_怎么做题.docx")
            build_lesson5(p)
            built.append(p)
    print("OK")
    for p in built:
        print(p)
