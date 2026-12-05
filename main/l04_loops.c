#include <stdio.h>
#include "lessons.h"

// 第 4 課：迴圈 for / while / do-while 與 break、continue
void lesson_04_loops(void)
{
    printf("\n===== Lesson 04: 迴圈 =====\n");

    // for 迴圈：印 1~5
    printf("for  : ");
    for (int i = 1; i <= 5; i++) {
        printf("%d ", i);
    }
    printf("\n");

    // while 迴圈：計算 1+2+...+10
    int sum = 0, n = 1;
    while (n <= 10) {
        sum += n;   // sum = sum + n
        n++;
    }
    printf("while: 1..10 總和 = %d\n", sum);

    // break 與 continue
    printf("skip : ");
    for (int i = 1; i <= 10; i++) {
        if (i % 2 == 0) continue; // 跳過偶數
        if (i > 7) break;         // 超過 7 就離開
        printf("%d ", i);
    }
    printf("\n");
}
