# IC-2026 环境说明

## 装在哪

| 东西 | 路径 | 怎么打开 |
|---|---|---|
| VS Code | `D:\Apps\VSCode\Code.exe` | 桌面「VS Code」 |
| LTspice 26.1.1 | `D:\Apps\LTspice\LTspice.exe` | 桌面「LTspice」 |
| MSYS2 (gcc/gdb/make/git/cmake) | `D:\Apps\msys64\` | 已加入用户 PATH |
| 本学习目录 | `D:\IC-2026\` | 桌面「IC-2026 学习目录」 |

编译器：`D:\Apps\msys64\ucrt64\bin\gcc.exe` (GCC 16.2.0)
调试器：`D:\Apps\msys64\ucrt64\bin\gdb.exe`  (GDB 18.1)
版本管理：`git 2.56.0`

## 怎么编译一个 C 文件

打开 **新的** PowerShell 或 Windows Terminal（PATH 需要新窗口才生效）：

```powershell
cd D:\IC-2026\01-c\ch01
gcc -Wall -Wextra -g -std=c17 -o hello.exe hello.c
.\hello.exe
```

`-Wall -Wextra` 是必须的：从第一天起就要求零警告。

## 在 VS Code 里

1. 打开文件夹 `D:\IC-2026`
2. 打开任意 `.c` 文件
3. 按 `Ctrl+Shift+B` → 自动编译当前文件
4. 按 `F5` → 编译并启动 gdb 调试

## 目录约定

```
00-plan      计划、周记、复盘
01-c         C 语言练习（按章 ch01..ch11）
02-circuit   LTspice 仿真 (.asc) + 报告
03-notes     笔记库
04-reports   阶段报告
05-fpga      FPGA（寒假开始）
06-ai        AI 辅线
```

## LTspice 快速上手（Day 1 用）

1. 打开 LTspice → `File > New Schematic`
2. 按 `R` 放电阻，`G` 放地，`V` 放电压源，`W` 连线
3. `Simulate > Edit Simulation Cmd` → 选 `.op`（直流工作点）
4. 按 `Run`（跑步小人）
5. 鼠标悬停在导线上，看电压/电流

常用指令：`.op` 直流工作点 / `.dc` 直流扫描 / `.tran` 瞬态 / `.ac` 交流小信号

## 注意

- PATH 是用户级环境变量，**已经生效于新开的终端**；如果你开着旧终端，关掉重开。
- 不要往 `C:\Program Files` 装东西——本机非管理员。
- 以后装新东西，一律 `D:\Apps\<软件名>`。
## 如果终端里说「gcc 不是内部或外部命令」

已在 `%LOCALAPPDATA%\Microsoft\WindowsApps\` 放了 gcc / g++ / gdb / make / cmake / git 的 shim，
这个目录永远在 PATH 里，所以**任何新终端**都应该能直接用。

还有两个更省事的入口：

- 双击 `D:\IC-2026\dev.cmd` —— 直接打开一个配好环境的终端（推荐日常用这个）
- 双击 `D:\IC-2026\build.cmd 01-c\ch01\hello.c` —— 编译指定文件

验证三秒：新开一个 cmd，敲 `gcc --version`，出现 `gcc.exe (Rev6, Built by MSYS2 project) 16.2.0` 就对了。