#include <stdio.h>
#include <string.h>

int main(void)
{
    /* 最多100个不重复单词，每个最长20字符，
       第二维开21，留一位给结束符 '\0' */
    char words[100][21];
    int counts[100] = {0};  /* 每个单词的出现次数 */
    int n = 0;              /* 已记录的不重复单词个数 */
    char buf[21];           /* 刚读入的单词 */

    /* %20s: 最多读20个字符，防止溢出；%s会自动跳过空格 */
    while (scanf("%20s", buf) == 1) {
        /* strcmp 返回0表示两串相等，取反就是"相等" */
        if (!strcmp(buf, "###")) /* 也可以写成 if (strcmp(buf, "###") == 0)， 一样的效果*/
            break;

        int found = 0;
        for (int i = 0; i < n; i++) {
            if (!strcmp(words[i], buf)) {
                counts[i]++;   /* 找到，次数加一 */
                found = 1;
                break;
            }
        }
        if (!found) {          /* 新单词，追加到末尾 */
            strcpy(words[n], buf);
            counts[n] = 1;
            n++;
        }
    }

    /* 输出：单词-个数，组间一个空格，末尾不加空格 */
    for (int i = 0; i < n; i++) {
        if (i > 0)
            printf(" ");
        printf("%s-%d", words[i], counts[i]);
    }
    printf("\n");
    return 0;
}
