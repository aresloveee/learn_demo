# LexFreqAnalyzer 技术说明文档

> **英文文章词频统计与分析系统 — 工程文档 v1.0**

---

## 一、项目概述

### 1.1 项目简介

**LexFreqAnalyzer** 是一款基于 C 语言（C99/C11 标准）开发的英文文章词频统计与分析工具。系统通过交互式命令行菜单提供 7 大核心功能，支持流式文件读取、智能分词、动态内存管理和结果导出。

### 1.2 设计目标

| 目标 | 说明 |
|------|------|
| **教学友好** | 代码注释完整，数据结构直观，适合 C 语言学习者阅读 |
| **实用可靠** | 流式处理大文件，不一次性加载全文到内存 |
| **跨平台** | 纯标准 C 库，不依赖平台特定 API（无 `system("pause")` 等） |
| **安全健壮** | 禁用危险函数，所有输入使用 `fgets()`，所有动态内存有对应释放 |

### 1.3 核心特性

- 状态机逐字符分词（支持连字符 `-` 和撇号 `'`）
- 动态数组 + `qsort()` 排序（缓存友好）
- 不区分大小写的单词统计与查询
- 完整 Help 帮助文档（菜单功能6）
- 全部异常分支友好提示，无静默失败

---

## 二、数据结构设计

### 2.1 核心结构体

```c
/* 单词条目：存储单个单词及其词频 */
typedef struct {
    char *word;      // 动态分配的字符串，统一小写存储
    int  count;      // 出现次数
} WordEntry;

/* 词库管理：以动态数组方式管理全部单词条目 */
typedef struct {
    WordEntry *entries;     // 动态数组指针
    int        total_words;   // 总词数（含重复）
    int        unique_words;  // 唯一词数（去重后）
    int        capacity;      // 当前数组容量
    int        is_sorted;     // 排序状态标记：0=未排序, 1=已按频次降序
} WordLibrary;
```

### 2.2 设计选择与理由

| 设计方案 | 选用理由 |
|----------|----------|
| **动态数组** | 支持 `qsort()` 快速排序，缓存友好，扩容逻辑简单（2倍扩容） |
| **独立堆分配字符串** | 每个 `word` 字段独立 `malloc`，不受数组扩容 `realloc` 影响 |
| **`is_sorted` 标记** | 避免重复排序；`addWord()` 写入数据时自动置 0 |
| **初始容量 64** | 适合多数普通文章，减少扩容次数 |
| **无全局变量** | 所有数据通过 `WordLibrary*` 指针传递，支持多实例 |

### 2.3 内存管理策略

```
initLibrary()  →  malloc(64 × sizeof(WordEntry))
                 ↓
addWord()      →  malloc(strlen(word)+1) 每个新单词独立分配
                 ↓ (容量不足时)
expandCapacity() → realloc(2× capacity)
                 ↓
freeLibrary()  →  for each entry: free(entry.word)
                 →  free(entries)
```

每次 `loadFile()` 调用时，先执行 `freeLibrary()` + `initLibrary()` 清空旧数据，确保无内存泄漏。

---

## 三、模块拆分与函数说明

### 3.1 文件组织（单文件架构）

```
LexFreqAnalyzer.c
├── 头文件包含         stdio.h, stdlib.h, string.h, ctype.h
├── 数据结构定义       WordEntry, WordLibrary
├── 阶段一：基础操作   initLibrary, expandCapacity, addWord, freeLibrary, toLowerString
├── 阶段二：文件读取   isWordChar, loadFile
├── 阶段三：排序显示   cmpByFrequency, sortByFrequency, displayAll, displayTopN
├── 阶段四：单词查询   searchWord
├── 阶段五：结果保存   saveToFile
├── 阶段六：帮助文档   showHelp
├── 阶段七：主菜单     readLine, waitEnter, main
└── 编译指令注释       gcc LexFreqAnalyzer.c -o LexFreqAnalyzer -Wall
```

### 3.2 全部函数一览

| 函数名 | 所属阶段 | 功能描述 | 入参 | 返回值 |
|--------|----------|----------|------|--------|
| `toLowerString` | 一 | 字符串原地转为小写 | `char *str` | void |
| `initLibrary` | 一 | 初始化空词库（分配初始容量64） | `WordLibrary *lib` | void |
| `expandCapacity` | 一 | 数组容量翻倍扩容（realloc） | `WordLibrary *lib` | void |
| `addWord` | 一 | 添加单词（自动去重/计数） | `WordLibrary *lib, const char *word` | void |
| `freeLibrary` | 一 | 释放所有动态内存 | `WordLibrary *lib` | void |
| `isWordChar` | 二 | 判断字符是否属于单词内部字符 | `int ch` | int (1/0) |
| `loadFile` | 二 | 流式读取文件并完成词频统计 | `WordLibrary *lib, const char *filename` | int (1/0) |
| `cmpByFrequency` | 三 | qsort 比较函数（按 count 降序） | `const void *a, *b` | int |
| `sortByFrequency` | 三 | 按频次降序排列（带排序状态检查） | `WordLibrary *lib` | void |
| `displayAll` | 三 | 显示完整词频结果 + 统计摘要 | `WordLibrary *lib` | void |
| `displayTopN` | 三 | 显示 TOP-N 高频单词 | `WordLibrary *lib, int n` | void |
| `searchWord` | 四 | 查找指定单词出现次数 | `WordLibrary *lib, const char *word` | void |
| `saveToFile` | 五 | 将统计结果导出到文件 | `WordLibrary *lib, const char *filename` | void |
| `showHelp` | 六 | 打印完整系统帮助文档 | 无 | void |
| `readLine` | 七 | 安全读取一行用户输入（fgets 封装） | `char *buf, int size` | char* |
| `waitEnter` | 七 | 等待用户按回车键继续 | 无 | void |
| `main` | 七 | 主菜单循环与流程控制 | 无 | int |

### 3.3 关键算法说明

#### 状态机分词（loadFile）

```
                  遇到字母
    ┌──────────────────────────────┐
    │                              ▼
┌───┴────┐                  ┌──────────┐
│  OUT   │                  │ IN_WORD  │
│ (状态0) │                  │ (状态1)  │
└───┬────┘                  └────┬─────┘
    │                            │
    │  遇到非字母 → 跳过          │  遇到非单词字符 → 输出单词
    │                            │
    └────────────────────────────┘
        遇到分隔符后回到 OUT
```

单词校验规则：
- 长度 ≥ 2
- 首字符必须为字母（`isalpha`）
- 内部合法字符：字母、`-`、`'`

---

## 四、编译与运行指南

### 4.1 编译命令

```bash
# 标准编译（推荐）
gcc LexFreqAnalyzer.c -o LexFreqAnalyzer -Wall -Wextra

# 严格编译（检查更多潜在问题）
gcc LexFreqAnalyzer.c -o LexFreqAnalyzer -Wall -Wextra -pedantic

# 优化编译
gcc LexFreqAnalyzer.c -o LexFreqAnalyzer -Wall -O2
```

### 4.2 运行命令

```bash
# Linux / macOS
./LexFreqAnalyzer

# Windows (CMD / PowerShell)
LexFreqAnalyzer.exe

# Windows (Git Bash / Cygwin)
./LexFreqAnalyzer.exe
```

### 4.3 编译器要求

- **GCC** 5.0+ 或 **Clang** 3.5+
- 标准：**C99** 或 **C11**
- 依赖：仅标准 C 库（`stdio.h`, `stdlib.h`, `string.h`, `ctype.h`）

### 4.4 使用流程

```
启动程序
    │
    ├─ 输入 1 → 输入文件路径 → 自动统计词频
    │
    ├─ 输入 2 → 显示所有单词（按频次降序）+ 统计摘要
    │
    ├─ 输入 3 → 输入 N → 显示 TOP-N 高频词
    │
    ├─ 输入 4 → 输入单词 → 返回出现次数
    │
    ├─ 输入 5 → 输入文件名 → 导出结果到文件
    │
    ├─ 输入 6 → 显示完整帮助文档
    │
    └─ 输入 7 → 释放内存，安全退出
```

---

## 五、测试用例与验证结果

### 5.1 测试文件1：简单短句

**输入文件内容：**
```
The quick brown fox jumps over the lazy dog. The dog barks!
```

**预期结果：**

| 单词 | 频次 |
|------|------|
| the | 3 |
| dog | 2 |
| quick, brown, fox, jumps, over, lazy, barks | 各1次 |

**验证结果：** ✅ 通过
- 总词数（含重复）：12
- 唯一词数（去重）：9
- `the`(The/the/The→统一小写) = 3次
- `dog` = 2次

### 5.2 测试文件2：特殊字符与缩写

**输入文件内容：**
```
state-of-the-art technology, don't you think it's amazing?
```

**预期结果：**
- `state-of-the-art`、`don't`、`it's` 识别为完整单词
- 标点 `,` `?` 被正确过滤

**验证结果：** ✅ 通过
- `state-of-the-art` = 1次（连字符单词完整保留）
- `don't` = 1次（撇号缩写正确识别）
- `it's` = 1次（撇号缩写正确识别）

### 5.3 边界测试3：纯数字/符号文件

**输入文件内容：**
```
123 456 789 !!! @@@ a I 3D 4G go
```

**预期结果：**
- `a`（长度<2）→ 过滤
- `I`（长度<2）→ 过滤
- `3D`、`4G`（数字开头）→ 过滤
- `go` → 有效

**验证结果：** ✅ 通过（仅 `go` 被识别，总词数=1）

### 5.4 边界测试4：空文件

**输入：** 仅有换行符的空文件

**验证结果：** ✅ 通过
- 程序输出：`[提示] 文件 "xxx" 中未找到有效英文单词。`

### 5.5 菜单异常输入测试

| 测试场景 | 输入 | 预期 | 结果 |
|----------|------|------|------|
| 未加载文件执行功能2 | 直接输入 2 | 提示先加载文件 | ✅ |
| 无效菜单选项 | 输入 8 / abc | 提示无效选项 | ✅ |
| N值非法 | 输入 0 / -5 / abc | 提示必须为正整数 | ✅ |
| 查询不存在的单词 | xyzzy | 输出"未找到" | ✅ |
| 文件不存在 | 不存在的路径 | 提示无法打开文件 | ✅ |

### 5.6 内存管理测试

```
流程：initLibrary → loadFile(大文件) → displayAll → freeLibrary
使用 DrMemory / Valgrind 检测：
  - 0 字节内存泄漏
  - 0 次非法内存访问
```

---

## 六、扩展预留

### 6.1 可能的扩展方向

| 扩展项 | 说明 | 难度 |
|--------|------|------|
| **多文件批量统计** | 支持一次加载多个文件并合并统计 | 低 |
| **按字母序排序** | 新增 `sortByAlphabet()` 函数，支持字典序输出 | 低 |
| **二分查找优化** | 若已按字母排序，将 `searchWord` 从 O(n) 优化到 O(log n) | 低 |
| **停用词过滤** | 内置常见停用词表（the/a/is/of 等），支持开关过滤 | 中 |
| **词频占比/百分比** | 显示每个单词占总词数的百分比 | 低 |
| **导出 CSV/JSON** | 增加结构化数据格式导出 | 中 |
| **短语/NGram 统计** | 支持 2-gram、3-gram 短语识别与统计 | 高 |
| **GUI 前端** | 使用 GTK+/Qt 包装为桌面应用 | 高 |

### 6.2 扩展实现建议

新增功能时遵循现有架构模式：
1. 新函数使用 `static` 限定文件作用域
2. 数据通过 `WordLibrary *` 指针传递（禁止全局变量）
3. 所有用户输入使用 `fgets()` 封装
4. 异常分支全部给出友好提示
5. 新增菜单选项时更新 `showHelp()` 和 main 中的校验范围（1-N）

### 6.3 性能参考

| 文件规模 | 唯一词数 | 加载耗时（参考） | 内存占用（参考） |
|----------|----------|------------------|------------------|
| 1 KB | ~100 | < 1 ms | ~10 KB |
| 100 KB | ~3,000 | ~10 ms | ~300 KB |
| 1 MB | ~10,000 | ~100 ms | ~1 MB |
| 10 MB | ~50,000 | ~1 s | ~5 MB |

> 注：以上为估算值，实际性能取决于硬件和文本特征。

---

## 附录 A：代码质量清单

| 检查项 | 状态 |
|--------|------|
| 所有 `malloc`/`calloc` 有对应 `free` | ✅ |
| 字符串操作使用 `strncpy` 或安全的 `strcpy` + `\0` | ✅ |
| 文件采用流式逐字符读取（非全量加载） | ✅ |
| 每个函数头部有中文注释（功能/入参/返回值/逻辑） | ✅ |
| 变量命名清晰有意义（除 `i`/`ch` 等惯例外） | ✅ |
| 关键逻辑行有单行注释 | ✅ |
| 禁止全局变量（全部通过结构体指针传递） | ✅ |
| 禁止 `gets()`、`scanf("%s")` 等不安全函数 | ✅ |
| 禁止 `system("pause")` / `system("cls")` | ✅ |
| 单词字符串独立动态分配 | ✅ |
| 所有异常分支有友好提示 | ✅ |

## 附录 B：项目文件清单

| 文件名 | 说明 |
|--------|------|
| `LexFreqAnalyzer.c` | 完整 C 源码（890行，单文件） |
| `LexFreqAnalyzer_技术说明文档.md` | 本技术文档 |
| `LexFreqAnalyzer.exe` | 编译产物（GCC 生成） |

---

> **文档版本：** v1.0  
> **最后更新：** 2026-07-06  
> **配套源码：** LexFreqAnalyzer.c（890行，`gcc -Wall -Wextra -pedantic` 零警告）
