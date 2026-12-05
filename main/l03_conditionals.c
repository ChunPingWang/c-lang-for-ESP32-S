#include <stdio.h>
#include "lessons.h"

// 第 3 課：條件判斷 if / else if / else 與比較、邏輯運算子
void lesson_03_conditionals(void)
{
    printf("\n===== Lesson 03: 條件判斷 =====\n");

    int score = 72;
    printf("score = %d -> ", score);

    if (score >= 90) {
        printf("等第 A\n");
    } else if (score >= 60) {
        printf("等第 C（及格）\n");
    } else {
        printf("不及格\n");
    }

    // 邏輯運算子：&&（且）、||（或）、!（非）
    int temp = 30;
    int humidity = 80;
    if (temp > 28 && humidity > 70) {
        printf("又熱又濕，建議開除濕機\n");
    }
    printf("!(score == 100) = %d\n", !(score == 100));
}
