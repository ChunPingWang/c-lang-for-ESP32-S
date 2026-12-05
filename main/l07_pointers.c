#include <stdio.h>
#include "lessons.h"

// 用「指標」交換兩個變數的值（示範 pass-by-pointer）
static void swap(int *p, int *q)
{
    int tmp = *p;   // *p 代表 p 指向的值
    *p = *q;
    *q = tmp;
}

// 第 7 課：指標（取址 & 與解參考 *）
void lesson_07_pointers(void)
{
    printf("\n===== Lesson 07: 指標 =====\n");

    int value = 42;
    int *ptr = &value;        // & 取得 value 的記憶體位址

    printf("value      = %d\n", value);
    printf("*ptr       = %d  (透過指標讀值)\n", *ptr);

    *ptr = 100;               // 透過指標改值
    printf("改後 value = %d\n", value);

    int a = 1, b = 2;
    swap(&a, &b);             // 把位址傳進去，函式才能改到原變數
    printf("swap 後 a = %d, b = %d\n", a, b);
}
