#include <stdio.h>
#include "lessons.h"

// 自訂函式：回傳兩數之和
static int add(int x, int y)
{
    return x + y;
}

// 遞迴函式：計算 n! （n 階乘）
static int factorial(int n)
{
    if (n <= 1) return 1;          // 終止條件
    return n * factorial(n - 1);   // 呼叫自己
}

// 第 5 課：函式的定義、參數、回傳值與遞迴
void lesson_05_functions(void)
{
    printf("\n===== Lesson 05: 函式 =====\n");

    printf("add(3, 4)     = %d\n", add(3, 4));
    printf("factorial(5)  = %d\n", factorial(5));
    printf("add(10, add(20, 30)) = %d\n", add(10, add(20, 30)));
}
