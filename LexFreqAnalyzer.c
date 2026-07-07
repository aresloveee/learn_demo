
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* ============================================================
 *  核心数据结构定义
 * ============================================================ */

/* 单词条目：存储单个单词及其词频 */
typedef struct {
    char *word;      /* 动态分配的字符串，统一小写存储 */
    int  count;      /* 出现次数 */
} WordEntry;

/* 词库管理：以动态数组方式管理全部单词条目 */
typedef struct {
    WordEntry *entries;    /* 动态数组指针 */
    int        total_words;   /* 总词数（含重复） */
    int        unique_words;  /* 唯一词数（去重后） */
    int        capacity;      /* 当前数组容量 */
    int        is_sorted;     /* 标记是否已按频次降序排序：0=否,1=是 */
} WordLibrary;

/* ============================================================
 *  阶段一：基础操作函数
 * ============================================================ */

/**
 * toLowerString — 将字符串原地转为小写
 * @param str: 待转换的字符串（原地修改）
 * @return: 无
 * 核心逻辑：遍历每个字符，若为大写字母(A-Z)则转换
 */
static void toLowerString(char *str)
{
    if (str == NULL) return;
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] >= 'A' && str[i] <= 'Z') {
            str[i] = str[i] + ('a' - 'A');   /* 大写→小写 */
        }
    }
}

/**
 * initLibrary — 初始化空词库
 * @param lib: 指向WordLibrary的指针
 * @return: 无
 * 核心逻辑：分配初始容量(64)，各项计数器归零
 */
static void initLibrary(WordLibrary *lib)
{
    if (lib == NULL) return;

    lib->capacity     = 64;                          /* 初始容量64个单词 */
    lib->total_words  = 0;
    lib->unique_words = 0;
    lib->is_sorted    = 0;                           /* 初始未排序 */

    lib->entries = (WordEntry *)malloc(
        (size_t)lib->capacity * sizeof(WordEntry)
    );

    if (lib->entries == NULL) {
        fprintf(stderr, "[错误] 内存分配失败，无法初始化词库。\n");
        exit(EXIT_FAILURE);
    }
}

/**
 * expandCapacity — 数组容量翻倍扩容
 * @param lib: 指向WordLibrary的指针
 * @return: 无
 * 核心逻辑：realloc重新分配2倍容量内存
 */
static void expandCapacity(WordLibrary *lib)
{
    if (lib == NULL) return;

    int new_capacity = lib->capacity * 2;
    WordEntry *new_entries = (WordEntry *)realloc(
        lib->entries,
        (size_t)new_capacity * sizeof(WordEntry)
    );

    if (new_entries == NULL) {
        fprintf(stderr, "[错误] 内存扩容失败！当前容量=%d\n", lib->capacity);
        return;   /* 扩容失败不退出，保持原有数据 */
    }

    lib->entries  = new_entries;
    lib->capacity = new_capacity;
}

/**
 * addWord — 向词库中添加一个单词（自动去重）
 * @param lib:  指向WordLibrary的指针
 * @param word: 待添加的单词（可含大写，内部统一转小写）
 * @return: 无
 * 核心逻辑：
 *   1. 复制单词并转小写
 *   2. 顺序查找是否已存在→存在则count+1
 *   3. 不存在则追加到数组末尾（必要时扩容）
 *   4. 每添加一个单词，is_sorted置0（数据变更破坏排序状态）
 */
static void addWord(WordLibrary *lib, const char *word)
{
    if (lib == NULL || word == NULL) return;

    /* 1. 复制单词并转为小写 */
    char *lower_word = (char *)malloc(strlen(word) + 1);
    if (lower_word == NULL) {
        fprintf(stderr, "[错误] 内存分配失败，无法添加单词。\n");
        return;
    }
    strcpy(lower_word, word);
    toLowerString(lower_word);

    /* 2. 查找是否已存在 */
    for (int i = 0; i < lib->unique_words; i++) {
        if (strcmp(lib->entries[i].word, lower_word) == 0) {
            /* 已存在：计数+1，释放临时副本 */
            lib->entries[i].count++;
            lib->total_words++;
            free(lower_word);
            lib->is_sorted = 0;          /* 数据变更，排序失效 */
            return;
        }
    }

    /* 3. 不存在：检查是否需要扩容 */
    if (lib->unique_words >= lib->capacity) {
        expandCapacity(lib);
    }

    /* 4. 追加新条目 */
    lib->entries[lib->unique_words].word  = lower_word;  /* 直接接管内存 */
    lib->entries[lib->unique_words].count = 1;
    lib->unique_words++;
    lib->total_words++;
    lib->is_sorted = 0;                  /* 数据变更，排序失效 */
}

/**
 * freeLibrary — 释放词库所有动态内存
 * @param lib: 指向WordLibrary的指针
 * @return: 无
 * 核心逻辑：先释放每个单词字符串，再释放数组本体
 */
static void freeLibrary(WordLibrary *lib)
{
    if (lib == NULL) return;

    if (lib->entries != NULL) {
        /* 释放每个单词的字符串内存 */
        for (int i = 0; i < lib->unique_words; i++) {
            if (lib->entries[i].word != NULL) {
                free(lib->entries[i].word);
                lib->entries[i].word = NULL;
            }
        }
        /* 释放数组本体 */
        free(lib->entries);
        lib->entries = NULL;
    }

    lib->capacity     = 0;
    lib->total_words  = 0;
    lib->unique_words = 0;
    lib->is_sorted    = 0;
}

/* ============================================================
 *  阶段二：文件读取与词频统计（功能1）
 * ============================================================ */

/**
 * isWordChar — 判断字符是否属于单词内部字符
 * @param ch: 待判断的字符
 * @return: 1=是单词字符, 0=不是
 * 规则：字母(a-z,A-Z)始终属于单词；连字符(-)视为单词内部字符；
 *       撇号(')视为单词内部字符（如don't、it's）
 */
static int isWordChar(int ch)
{
    if (isalpha(ch)) return 1;          /* 字母 */
    if (ch == '-')   return 1;          /* 连字符：state-of-the-art */
    if (ch == '\'')  return 1;          /* 撇号：don't、it's */
    return 0;
}

/**
 * loadFile — 读取文本文件并统计词频
 * @param lib:      指向WordLibrary的指针（加载前自动清空旧数据）
 * @param filename: 文件路径（支持相对路径和绝对路径）
 * @return: 1=成功, 0=失败
 * 核心逻辑：
 *   1. 打开文件（失败则提示）
 *   2. 状态机逐字符读取：
 *      - OUT状态(0)：不在单词内，遇到字母→进入IN_WORD并开始记录
 *      - IN_WORD状态(1)：在单词内，记录字符直到遇到非单词字符
 *   3. 单词校验：长度≥2 且 首字符为字母才加入词库
 *   4. 流式处理，不一次性加载整个文件
 */
static int loadFile(WordLibrary *lib, const char *filename)
{
    if (lib == NULL || filename == NULL) return 0;

    /* 1. 打开文件 */
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        fprintf(stderr, "[错误] 无法打开文件 \"%s\"，请检查路径是否正确。\n",
                filename);
        return 0;
    }

    /* 2. 清空旧词库数据 */
    freeLibrary(lib);
    initLibrary(lib);

    /* 单词缓冲区（堆上分配防溢出） */
    #define WORD_BUF_SIZE 256
    char word_buf[WORD_BUF_SIZE];
    int  buf_pos   = 0;          /* 缓冲区当前写入位置 */
    int  state     = 0;          /* 0=OUT(单词外), 1=IN_WORD(单词内) */
    int  ch;
    long char_count = 0;         /* 已读取字符数（调试用） */

    /* 3. 状态机逐字符处理 */
    while ((ch = fgetc(fp)) != EOF) {
        char_count++;

        if (state == 0) {
            /* ===== OUT状态：寻找单词起始 ===== */
            if (isalpha(ch)) {
                /* 遇到字母→进入IN_WORD状态，开始记录 */
                state   = 1;
                buf_pos = 0;
                if (buf_pos < WORD_BUF_SIZE - 1) {
                    word_buf[buf_pos++] = (char)ch;
                }
            }
            /* 非字母→继续跳过（标点、数字、空白等） */
        } else {
            /* ===== IN_WORD状态：持续记录单词字符 ===== */
            if (isWordChar(ch)) {
                /* 仍是单词内部字符→继续追加 */
                if (buf_pos < WORD_BUF_SIZE - 1) {
                    word_buf[buf_pos++] = (char)ch;
                }
            } else {
                /* 遇到分隔符→单词结束，处理该单词 */
                word_buf[buf_pos] = '\0';   /* 字符串终止符 */

                /* 校验规则：
                 *   - 长度≥2
                 *   - 首字符为字母（排除 'a 或 -abc 等异常）
                 *   - 不以连字符或撇号开头（state-of 类合法，但 -foo 不合法）
                 */
                if (buf_pos >= 2 && isalpha((unsigned char)word_buf[0])) {
                    addWord(lib, word_buf);
                }
                /* 回到OUT状态，继续扫描 */
                state   = 0;
                buf_pos = 0;
            }
        }
    }

    /* 4. 处理文件末尾可能残留的最后一个单词 */
    if (state == 1 && buf_pos >= 2
        && isalpha((unsigned char)word_buf[0])) {
        word_buf[buf_pos] = '\0';
        addWord(lib, word_buf);
    }

    fclose(fp);

    /* 5. 结果判定 */
    if (lib->unique_words == 0) {
        if (char_count == 0) {
            printf("[提示] 文件 \"%s\" 为空，未读取到任何内容。\n",
                   filename);
        } else {
            printf("[提示] 文件 \"%s\" 中未找到有效英文单词。\n",
                   filename);
        }
        return 1;   /* 不算失败，只是没有有效数据 */
    }

    printf("[成功] 已加载文件 \"%s\"\n", filename);
    printf("       总词数（含重复）：%d\n", lib->total_words);
    printf("       唯一词数（去重）：%d\n", lib->unique_words);
    return 1;
}

/* ============================================================
 *  阶段三：排序与显示功能（功能2、3）
 * ============================================================ */

/**
 * cmpByFrequency — qsort比较函数，按词频降序排列
 * @param a: 指向WordEntry的指针
 * @param b: 指向WordEntry的指针
 * @return: >0表示a排在b前面（降序＝count大的在前）
 */
static int cmpByFrequency(const void *a, const void *b)
{
    const WordEntry *entry_a = (const WordEntry *)a;
    const WordEntry *entry_b = (const WordEntry *)b;
    /* 降序：b.count - a.count */
    return entry_b->count - entry_a->count;
}

/**
 * sortByFrequency — 按词频降序排列词库
 * @param lib: 指向WordLibrary的指针
 * @return: 无
 * 核心逻辑：调用qsort后置is_sorted=1，避免后续重复排序
 */
static void sortByFrequency(WordLibrary *lib)
{
    if (lib == NULL || lib->unique_words == 0) return;

    if (lib->is_sorted) return;   /* 已排序则跳过 */

    qsort(lib->entries,
          (size_t)lib->unique_words,
          sizeof(WordEntry),
          cmpByFrequency);

    lib->is_sorted = 1;
}

/**
 * displayAll — 显示完整词频结果（功能2）
 * @param lib: 指向WordLibrary的指针
 * @return: 无
 * 输出格式：
 *  排名. 单词 : X次
 *  末尾附带统计摘要（总词数、唯一词数）
 */
static void displayAll(WordLibrary *lib)
{
    if (lib == NULL || lib->unique_words == 0) {
        printf("[提示] 当前词库为空，请先执行功能1加载文件。\n");
        return;
    }

    /* 确保已排序 */
    sortByFrequency(lib);

    printf("\n");
    printf("========================================\n");
    printf("        完整词频统计结果（按频次降序）\n");
    printf("========================================\n\n");

    for (int i = 0; i < lib->unique_words; i++) {
        printf("  %4d.  %-20s : %d 次\n",
               i + 1,
               lib->entries[i].word,
               lib->entries[i].count);
    }

    /* 统计摘要 */
    printf("\n----------------------------------------\n");
    printf("  统计摘要\n");
    printf("----------------------------------------\n");
    printf("  总词数（含重复）：%d\n", lib->total_words);
    printf("  唯一词数（去重）：%d\n", lib->unique_words);
    printf("========================================\n\n");
}

/**
 * displayTopN — 显示TOP-N高频单词（功能3）
 * @param lib: 指向WordLibrary的指针
 * @param n:   用户指定的N值
 * @return: 无
 * 核心逻辑：若N>唯一词数，输出全部并给出提示
 */
static void displayTopN(WordLibrary *lib, int n)
{
    if (lib == NULL || lib->unique_words == 0) {
        printf("[提示] 当前词库为空，请先执行功能1加载文件。\n");
        return;
    }

    if (n <= 0) {
        printf("[提示] N必须为正整数，当前输入=%d\n", n);
        return;
    }

    /* 确保已排序 */
    sortByFrequency(lib);

    /* 若N超过实际唯一词数，截断为实际数量 */
    int show_count = (n < lib->unique_words) ? n : lib->unique_words;

    printf("\n");
    printf("========================================\n");
    printf("        TOP-%d 高频单词\n", n);
    printf("========================================\n\n");

    for (int i = 0; i < show_count; i++) {
        printf("  %4d.  %-20s : %d 次\n",
               i + 1,
               lib->entries[i].word,
               lib->entries[i].count);
    }

    if (n > lib->unique_words) {
        printf("\n  [注意] 您请求TOP-%d，但词库仅有%d个唯一单词，已显示全部。\n",
               n, lib->unique_words);
    }

    printf("========================================\n\n");
}

/* ============================================================
 *  阶段四：单词查询功能（功能4）
 * ============================================================ */

/**
 * searchWord — 查找指定单词的出现次数（不区分大小写）
 * @param lib:  指向WordLibrary的指针
 * @param word: 待查询的单词
 * @return: 无（结果直接输出到控制台）
 * 核心逻辑：
 *   1. 将查询词转为小写
 *   2. 顺序遍历词库查找匹配（单词量<10万时效率足够）
 *   3. 找到→输出次数；未找到→输出"未找到"
 */
static void searchWord(WordLibrary *lib, const char *word)
{
    if (lib == NULL || word == NULL) return;

    if (lib->unique_words == 0) {
        printf("[提示] 当前词库为空，请先执行功能1加载文件。\n");
        return;
    }

    /* 将查询词转为小写后比较 */
    char *lower_query = (char *)malloc(strlen(word) + 1);
    if (lower_query == NULL) {
        fprintf(stderr, "[错误] 内存分配失败。\n");
        return;
    }
    strcpy(lower_query, word);
    toLowerString(lower_query);

    /* 顺序查找 */
    for (int i = 0; i < lib->unique_words; i++) {
        if (strcmp(lib->entries[i].word, lower_query) == 0) {
            printf("\n  单词 \"%s\" 出现 %d 次\n\n",
                   lower_query, lib->entries[i].count);
            free(lower_query);
            return;
        }
    }

    /* 未找到 */
    printf("\n  未找到单词 \"%s\"\n\n", lower_query);
    free(lower_query);
}

/* ============================================================
 *  阶段五：结果保存功能（功能5）
 * ============================================================ */

/**
 * saveToFile — 将词频统计结果导出到指定文件
 * @param lib:      指向WordLibrary的指针
 * @param filename: 输出文件路径
 * @return: 无
 * 输出格式：
 *   文件头 = 统计摘要（总词数、唯一词数）
 *   正文 = "单词 : 次数" 每行一个，按频次降序
 */
static void saveToFile(WordLibrary *lib, const char *filename)
{
    if (lib == NULL || filename == NULL) return;

    if (lib->unique_words == 0) {
        printf("[提示] 当前词库为空，请先执行功能1加载文件。\n");
        return;
    }

    /* 确保已排序 */
    sortByFrequency(lib);

    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        fprintf(stderr, "[错误] 无法创建文件 \"%s\"，请检查路径或权限。\n",
                filename);
        return;
    }

    /* 写入文件头（统计摘要） */
    fprintf(fp, "========================================\n");
    fprintf(fp, "  LexFreqAnalyzer 词频统计结果\n");
    fprintf(fp, "========================================\n");
    fprintf(fp, "  总词数（含重复）：%d\n", lib->total_words);
    fprintf(fp, "  唯一词数（去重）：%d\n", lib->unique_words);
    fprintf(fp, "========================================\n\n");

    /* 逐行写入词频数据 */
    for (int i = 0; i < lib->unique_words; i++) {
        fprintf(fp, "  %-30s : %d\n",
                lib->entries[i].word,
                lib->entries[i].count);
    }

    fprintf(fp, "\n--- 文件生成完毕 ---\n");
    fclose(fp);

    printf("[成功] 词频统计结果已保存至 \"%s\"\n", filename);
}

/* ============================================================
 *  阶段六：帮助文档模块（功能6）
 * ============================================================ */

/**
 * showHelp — 打印完整系统帮助文档
 * 内容覆盖：简介、7大功能详解、分词规则、编译运行、异常处理
 */
static void showHelp(void)
{
    printf("\n");
    printf("################################################################\n");
    printf("#                                                              #\n");
    printf("#      LexFreqAnalyzer — 英文文章词频统计与分析系统            #\n");
    printf("#                      帮助文档 (Help)                         #\n");
    printf("#                                                              #\n");
    printf("################################################################\n");
    printf("\n");

    /* 1. 系统简介 */
    printf("【一、系统简介】\n");
    printf("═══════════════════════════════════════════════════════════════\n");
    printf("  LexFreqAnalyzer 是一款基于C语言开发的英文文章词频统计工具。\n");
    printf("  本系统采用动态内存管理和流式文件读取，无需将整个文件加载到\n");
    printf("  内存中，可高效处理大规模英文文本。\n");
    printf("\n");
    printf("  核心能力：\n");
    printf("    • 智能分词（支持连字符、撇号等特殊构词）\n");
    printf("    • 快速统计（动态数组 + qsort排序）\n");
    printf("    • 多种输出（控制台显示 / 文件导出）\n");
    printf("    • 交互菜单（无需命令行参数）\n");
    printf("\n");

    /* 2. 功能详解 */
    printf("【二、菜单功能详解】\n");
    printf("═══════════════════════════════════════════════════════════════\n");
    printf("\n");
    printf("  1. 读取文件并统计词频\n");
    printf("     ─────────────────\n");
    printf("     输入一个文本文件路径（支持相对路径和绝对路径），程序将\n");
    printf("     逐字符读取文件内容，自动识别英文单词并统计出现次数。\n");
    printf("     若此前已加载过文件，新加载将自动清空旧数据。\n");
    printf("     示例：./sample.txt  或  C:/Users/Zhang/Desktop/essay.txt\n");
    printf("\n");
    printf("  2. 显示完整词频结果\n");
    printf("     ─────────────────\n");
    printf("     按词频从高到低排序，输出所有单词及其出现次数。\n");
    printf("     输出格式：排名. 单词 : X次\n");
    printf("     末尾附带统计摘要（总词数、唯一词数）。\n");
    printf("     前置条件：必须先执行功能1加载文件。\n");
    printf("\n");
    printf("  3. 显示TOP-N高频单词\n");
    printf("     ─────────────────\n");
    printf("     输入N值（正整数），输出出现次数最多的前N个单词。\n");
    printf("     若N大于唯一词总数，则显示全部并给出提示。\n");
    printf("\n");
    printf("  4. 查找指定单词出现次数\n");
    printf("     ─────────────────\n");
    printf("     输入一个英文单词，不区分大小写，返回其出现次数。\n");
    printf("     若单词不存在，提示\"未找到\"。\n");
    printf("     支持带连字符(-)和撇号(')的单词查询。\n");
    printf("\n");
    printf("  5. 将统计结果保存到文件\n");
    printf("     ─────────────────\n");
    printf("     将当前全部词频统计结果导出到用户指定的文本文件中。\n");
    printf("     文件头部包含统计摘要，正文按频次降序排列。\n");
    printf("\n");
    printf("  6. 查看帮助文档(Help)\n");
    printf("     ─────────────────\n");
    printf("     显示本帮助页面，包含完整的系统使用说明。\n");
    printf("\n");
    printf("  7. 退出系统\n");
    printf("     ─────────────────\n");
    printf("     释放所有动态分配的内存，安全退出程序。\n");
    printf("\n");

    /* 3. 分词规则 */
    printf("【三、单词分词识别规则】\n");
    printf("═══════════════════════════════════════════════════════════════\n");
    printf("  采用状态机逐字符处理，规则如下：\n");
    printf("\n");
    printf("  ✅ 有效单词条件：\n");
    printf("     • 必须以字母 (a-z, A-Z) 开头\n");
    printf("     • 长度至少为2个字符\n");
    printf("     • 单词内部可包含：字母、连字符(-)、撇号(')\n");
    printf("\n");
    printf("  ✅ 识别为完整单词的示例：\n");
    printf("     • hello、world、English           （纯字母）\n");
    printf("     • state-of-the-art                （含连字符的复合词）\n");
    printf("     • don't、it's、I'll               （含撇号的缩写）\n");
    printf("\n");
    printf("  ❌ 不会被识别为单词的情况：\n");
    printf("     • 纯数字：123、2024\n");
    printf("     • 单字母：a、I（长度<2，但 I 作为代词将被过滤）\n");
    printf("     • 数字开头的字符串：3D、4G\n");
    printf("     • 纯标点：!!!、???\n");
    printf("\n");
    printf("  分隔符：空格、换行、制表符、标点符号（. , ! ? ; : \" 等）\n");
    printf("\n");

    /* 4. 操作说明 */
    printf("【四、操作说明】\n");
    printf("═══════════════════════════════════════════════════════════════\n");
    printf("  • 文件路径：支持相对路径和绝对路径\n");
    printf("    - 相对路径：test.txt、./data/sample.txt\n");
    printf("    - 绝对路径：C:/Users/Zhang/Desktop/essay.txt\n");
    printf("  • 所有菜单输入使用数字键 1-7\n");
    printf("  • 每个功能执行完毕后按 Enter 键返回主菜单\n");
    printf("  • 功能2-5须在功能1执行后才可用\n");
    printf("\n");

    /* 5. 编译运行 */
    printf("【五、编译与运行】\n");
    printf("═══════════════════════════════════════════════════════════════\n");
    printf("  编译命令：\n");
    printf("    gcc LexFreqAnalyzer.c -o LexFreqAnalyzer -Wall -Wextra\n");
    printf("\n");
    printf("  运行命令：\n");
    printf("    Linux/macOS:  ./LexFreqAnalyzer\n");
    printf("    Windows:      LexFreqAnalyzer.exe\n");
    printf("\n");
    printf("  推荐编译器：GCC 5.0+ 或 Clang 3.5+\n");
    printf("  标准：C99/C11\n");
    printf("\n");

    /* 6. 异常处理 */
    printf("【六、异常处理与常见问题】\n");
    printf("═══════════════════════════════════════════════════════════════\n");
    printf("  问题                              | 原因与解决办法\n");
    printf("  ───────────────────────────────── | ───────────────────\n");
    printf("  无法打开文件                       | 检查路径是否正确，\n");
    printf("                                     | 文件是否存在且有读取权限\n");
    printf("  文件为空                           | 确认文件中有文本内容\n");
    printf("  未找到有效单词                     | 文件可能为纯数字/符号，\n");
    printf("                                     | 或非英文内容\n");
    printf("  内存分配失败                       | 系统内存不足，关闭其他\n");
    printf("                                     | 程序后重试\n");
    printf("  菜单输入无效选项                   | 请输入 1-7 之间的数字\n");
    printf("  N值输入非法                        | N必须为正整数（≥1）\n");
    printf("  查询单词未找到                     | 单词拼写是否正确？\n");
    printf("                                     | 是否满足分词规则？\n");
    printf("\n");
    printf("################################################################\n");
    printf("                        帮助文档结束\n");
    printf("################################################################\n");
    printf("\n");
}

/* ============================================================
 *  阶段七：主菜单与交互流程
 * ============================================================ */

/**
 * readLine — 安全读取一行用户输入（fgets封装）
 * @param buf:  接收缓冲区
 * @param size: 缓冲区大小
 * @return: 读取成功返回buf，失败返回NULL
 * 说明：自动去除末尾换行符，过长输入截断并清空残留
 */
static char *readLine(char *buf, int size)
{
    if (buf == NULL || size <= 0) return NULL;

    if (fgets(buf, size, stdin) == NULL) return NULL;

    /* 查找换行符并移除 */
    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
    } else {
        /* 输入过长，清空stdin残留 */
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
            /* 丢弃残留字符 */;
        }
    }

    return buf;
}

/**
 * waitEnter — 等待用户按回车键继续
 * 跨平台实现（不依赖 system("pause")）
 * 说明：fgets/readLine 已处理输入缓冲区清理，此处仅需一次阻塞等待
 */
static void waitEnter(void)
{
    printf("\n[按 Enter 键返回主菜单...]");
    getchar();
}

/**
 * main — 程序主入口：交互式菜单循环
 * 编译：gcc LexFreqAnalyzer.c -o LexFreqAnalyzer -Wall -Wextra
 * 运行：./LexFreqAnalyzer
 */
int main(void)
{
    WordLibrary lib;
    int  is_loaded = 0;           /* 标记是否已成功加载文件 */
    char input[512];              /* 通用输入缓冲区 */
    int  choice;

    initLibrary(&lib);

    /* ===== 主菜单循环 ===== */
    while (1) {
        printf("\n");
        printf("========================================\n");
        printf("  英文文章词频统计与分析系统\n");
        printf("========================================\n");
        printf("  1. 读取文件并统计词频\n");
        printf("  2. 显示完整词频结果\n");
        printf("  3. 显示TOP-N高频单词\n");
        printf("  4. 查找指定单词出现次数\n");
        printf("  5. 将统计结果保存到文件\n");
        printf("  6. 查看帮助文档(Help)\n");
        printf("  7. 退出系统\n");
        printf("========================================\n");
        printf("请选择功能(1-7)：");

        /* 读取用户选择 */
        if (readLine(input, (int)sizeof(input)) == NULL) {
            printf("\n[提示] 读取输入失败，程序退出。\n");
            break;
        }

        /* 校验输入：必须为1-7的数字 */
        if (strlen(input) != 1 || input[0] < '1' || input[0] > '7') {
            printf("\n[错误] 无效选项 \"%s\"，请输入 1-7 之间的数字。\n",
                   input);
            waitEnter();
            continue;
        }

        choice = input[0] - '0';   /* 字符转数字 */

        /* ===== 功能1：读取文件并统计词频 ===== */
        if (choice == 1) {
            printf("\n请输入文件路径：");
            if (readLine(input, (int)sizeof(input)) == NULL) continue;

            /* 去除首尾空格（简单处理） */
            if (strlen(input) == 0) {
                printf("[提示] 文件路径不能为空。\n");
                waitEnter();
                continue;
            }

            if (loadFile(&lib, input)) {
                is_loaded = 1;
            } else {
                is_loaded = 0;
            }
            waitEnter();
            continue;
        }

        /* ===== 功能2：显示完整词频 ===== */
        if (choice == 2) {
            if (!is_loaded) {
                printf("\n[提示] 请先执行功能1加载文件！\n");
            } else {
                displayAll(&lib);
            }
            waitEnter();
            continue;
        }

        /* ===== 功能3：显示TOP-N ===== */
        if (choice == 3) {
            if (!is_loaded) {
                printf("\n[提示] 请先执行功能1加载文件！\n");
                waitEnter();
                continue;
            }

            printf("\n请输入N值（正整数）：");
            if (readLine(input, (int)sizeof(input)) == NULL) continue;

            /* 校验N为正整数 */
            int n = 0;
            int valid = 1;
            for (int i = 0; input[i] != '\0'; i++) {
                if (input[i] < '0' || input[i] > '9') {
                    valid = 0;
                    break;
                }
                n = n * 10 + (input[i] - '0');
                if (n > 1000000) {   /* 防止溢出 */
                    valid = 0;
                    break;
                }
            }
            if (!valid || n <= 0) {
                printf("\n[错误] \"%s\" 不是有效的正整数，请重新输入。\n",
                       input);
            } else {
                displayTopN(&lib, n);
            }
            waitEnter();
            continue;
        }

        /* ===== 功能4：查找指定单词 ===== */
        if (choice == 4) {
            if (!is_loaded) {
                printf("\n[提示] 请先执行功能1加载文件！\n");
                waitEnter();
                continue;
            }

            printf("\n请输入要查询的单词：");
            if (readLine(input, (int)sizeof(input)) == NULL) continue;

            if (strlen(input) == 0) {
                printf("[提示] 查询单词不能为空。\n");
            } else {
                searchWord(&lib, input);
            }
            waitEnter();
            continue;
        }

        /* ===== 功能5：保存结果到文件 ===== */
        if (choice == 5) {
            if (!is_loaded) {
                printf("\n[提示] 请先执行功能1加载文件！\n");
                waitEnter();
                continue;
            }

            printf("\n请输入保存的文件名：");
            if (readLine(input, (int)sizeof(input)) == NULL) continue;

            if (strlen(input) == 0) {
                printf("[提示] 文件名不能为空。\n");
            } else {
                saveToFile(&lib, input);
            }
            waitEnter();
            continue;
        }

        /* ===== 功能6：帮助文档 ===== */
        if (choice == 6) {
            showHelp();
            waitEnter();
            continue;
        }

        /* ===== 功能7：退出系统 ===== */
        if (choice == 7) {
            freeLibrary(&lib);
            printf("\n========================================\n");
            printf("  感谢使用 LexFreqAnalyzer！再见！\n");
            printf("========================================\n\n");
            break;
        }
    }

    return 0;
}
