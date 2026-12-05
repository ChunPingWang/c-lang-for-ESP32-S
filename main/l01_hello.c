#include <stdio.h>
#include "lessons.h"

// 第 1 課：第一支 C 程式、基本資料型別與 printf 格式化輸出
void lesson_01_hello(void)
{
    printf("\n===== Lesson 01: Hello / 型別 =====\n");

    int   age   = 25;        // 整數
    float pi    = 3.14159f;  // 浮點數
    char  grade = 'A';       // 字元（單引號）

    printf("Hello, C on ESP32-S3!\n");
    printf("整數 age   = %d\n", age);     // %d 印整數
    printf("浮點 pi    = %.2f\n", pi);    // %.2f 取小數兩位
    printf("字元 grade = %c\n", grade);   // %c 印字元
    printf("字串        = %s\n", "C 語言"); // %s 印字串
}
