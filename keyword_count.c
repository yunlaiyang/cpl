/*
 * 题目：输入一系列社交媒体话题关键词，关键词之间用逗号隔开（一个或多个逗号），
 *       用 "END" 表示输入结束。统计出现过哪些关键词以及各自出现的次数，
 *       区分大小写。假定：不重复的关键词不超过 50 个，每个关键词长度在 15 以内。
 *       输出格式：关键词1=次数 关键词2=次数 ...（按首次出现的先后顺序）
 *       样例输入：food, travel,,food,,fashionEND
 *       样例输出：food=2 travel=1 fashion=1
 *
 * 思路（流式处理）：
 *   不把整行输入存进一个大缓冲区，而是用 getchar() 一个字符一个字符地读，
 *   把字符攒进一个小缓冲区 tok，攒出一个完整的关键词就立刻登记计数。
 *   这样内存里永远只有"当前这一个词"，输入再长也不会溢出。
 *   （如果把整行读进 char line[10000]，输入超过 9999 字符就会被截断出错，
 *     而题目并没有限制关键词重复的次数，输入长度理论上没有上限。）
 *
 * 两个容易踩的坑：
 *   1. END 可以直接粘在最后一个关键词后面（样例里 fashionEND 没有逗号分隔），
 *      所以最后一个词要把尾巴上的 "END" 剥掉再登记。
 *   2. 不能用 strstr 全文搜索 "END" 来截断，因为关键词本身可能含有 "END"
 *      （比如 WEEKEND、TREND），那样会把词误切。END 只出现在整行的最末尾。
 */

#include <stdio.h>   /* getchar, printf */
#include <string.h>  /* strcmp, strcpy, strlen */
#include <ctype.h>   /* isspace：判断字符是不是空白（空格、制表符等） */

/* 登记表：words[i] 是第 i 个不重复的关键词，counts[i] 是它出现的次数。
 * n 表示目前已经登记了多少个不重复的关键词。
 * 题目保证不重复关键词不超过 50 个，所以数组开 50 是有依据的。
 * 每个词长在 15 以内，这里开 64 留足余量。
 * 它们定义在函数外面（文件作用域），main 和 add_word 都能访问。 */
static char words[50][64];
static int counts[50];
static int n = 0;

/*
 * add_word：登记一个关键词。
 *   static 表示这个函数只在本文件内可见，是辅助函数的好习惯。
 *   void 表示不返回任何值。
 *   const char *w 是指向关键词字符串的指针，const 表示承诺不修改它。
 * 逻辑：先在登记表里找这个词，找到就把它的计数加一；
 *       没找到说明是新词，追加到登记表末尾，计数从 1 开始。
 *       追加到末尾保证了输出顺序就是首次出现的先后顺序。
 */
static void add_word(const char *w)
{
    /* 空字符串直接忽略：连续逗号、逗号前后的空格都会产生"空词" */
    if (*w == '\0')
        return;

    /* 在已登记的词里逐个查找。strcmp 比较两个字符串，
     * 相等时返回 0；它区分大小写，所以 "AI" 和 "ai" 是两个词。 */
    for (int i = 0; i < n; i++) {
        if (strcmp(words[i], w) == 0) {
            counts[i]++;    /* 找到了：次数加一 */
            return;         /* 登记完毕，直接返回 */
        }
    }

    /* 没找到：新词，追加到登记表末尾（下标 n 处） */
    strcpy(words[n], w);    /* 把词复制进登记表 */
    counts[n] = 1;          /* 第一次出现，次数为 1 */
    n++;                    /* 不重复的词多了一个 */
}

int main(void)
{
    char tok[64];   /* 当前正在攒的关键词的缓冲区 */
    int len = 0;    /* tok 里已经攒了几个字符 */
    int c;          /* getchar() 读到的字符，用 int 是因为还要能表示 EOF */

    /*
     * 主循环：逐字符读取，直到文件结束（EOF）或换行（输入只有一行）。
     * getchar() 每次返回下一个字符的编码，读完时返回 EOF（-1）。
     */
    while ((c = getchar()) != EOF && c != '\n') {

        if (c == ',') {
            /*
             * 遇到逗号：当前词攒完了，结算它。
             * 先在末尾补上字符串结束符 '\0'，tok 才成为合法的 C 字符串。
             */
            tok[len] = '\0';

            /* 去掉词尾的空格（比如 "food ,travel" 里 food 后面的空格）：
             * 只要最后一个字符是空白，就把 len 减一，相当于截掉它。 */
            while (len > 0 && isspace((unsigned char)tok[len - 1]))
                tok[--len] = '\0';

            add_word(tok);  /* 登记这个词（空词会被 add_word 忽略，
                               所以连续逗号不用特殊处理） */
            len = 0;        /* 清空缓冲区，开始攒下一个词 */

        } else if (isspace(c) && len == 0) {
            /*
             * 还没开始攒词就遇到空格（比如逗号后面的空格）：直接跳过。
             * 注意条件 len == 0：如果词已经攒了一半，空格是词的一部分，
             * 会走下面的分支被存进去。
             */
            continue;

        } else if (len < (int)sizeof(tok) - 1) {
            /*
             * 普通字符：存进缓冲区。
             * 判断 len 上限是为了防止缓冲区溢出：
             * 最多存 63 个字符，最后一个位置留给 '\0'。
             * 题目保证词长在 15 以内，正常不会触发这个上限。
             */
            tok[len++] = (char)c;
        }
    }

    /*
     * 循环结束（读到换行或 EOF）：tok 里是最后一个词，
     * 它后面没有逗号，所以要在这里单独结算。
     * 顺序：先去尾空格，再剥 END，再去一次尾空格。
     * （比如 "travel END"：去尾空格后是 "travel END"，
     *   剥掉 END 变成 "travel "，还要再去掉那个空格。）
     */
    tok[len] = '\0';
    while (len > 0 && isspace((unsigned char)tok[len - 1]))
        tok[--len] = '\0';

    /* 如果最后三个字符是 "END"，就把它们截掉。
     * strcmp(tok + len - 3, "END") 是拿 tok 的最后三个字符和 "END" 比较。
     * 例如 tok 是 "fashionEND"，截掉后变成 "fashion"；
     * tok 是 "WEEKEND"（词本身加粘连的 END 其实是 "WEEKENDEND"），
     * 截掉最后三个字符后正好剩下 "WEEKEND"，不会误伤。 */
    if (len >= 3 && strcmp(tok + len - 3, "END") == 0) {
        len -= 3;
        tok[len] = '\0';
        while (len > 0 && isspace((unsigned char)tok[len - 1]))
            tok[--len] = '\0';
    }
    add_word(tok);  /* 登记最后一个词（如果输入只有 END，
                       这里 tok 是空字符串，会被忽略） */

    /*
     * 输出：按登记顺序（即首次出现顺序）逐个打印 "词=次数"，
     * 组与组之间用一个空格分隔，最后一组后面没有空格，最后换行。
     * 技巧：除了第一个，每组打印前先打印一个空格，
     * 这样空格只出现在组与组之间，不会多出尾随空格。
     */
    for (int i = 0; i < n; i++) {
        if (i > 0)
            printf(" ");
        printf("%s=%d", words[i], counts[i]);
    }
    printf("\n");

    return 0;
}
