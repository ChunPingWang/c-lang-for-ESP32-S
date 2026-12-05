#include <stdio.h>
#include "lessons.h"

// 第 2 課：變數與算術運算子（+ - * / %）
void lesson_02_arithmetic(void)
{
    printf("\n===== Lesson 02: 算術運算 =====\n");

    int a = 17;
    int b = 5;

    printf("a = %d, b = %d\n", a, b);
    printf("a + b = %d\n", a + b);
    printf("a - b = %d\n", a - b);
    printf("a * b = %d\n", a * b);
    printf("a / b = %d  (整數相除會捨去小數)\n", a / b);
    printf("a %% b = %d  (%% 是取餘數)\n", a % b);

    // 若要得到小數結果，需用浮點數相除
    printf("(float)a / b = %.2f\n", (float)a / b);
}
