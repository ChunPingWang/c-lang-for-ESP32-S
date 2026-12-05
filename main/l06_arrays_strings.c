#include <stdio.h>
#include <string.h>
#include "lessons.h"

// 第 6 課：陣列與字串
void lesson_06_arrays_strings(void)
{
    printf("\n===== Lesson 06: 陣列與字串 =====\n");

    // 整數陣列
    int data[5] = {10, 20, 30, 40, 50};
    int sum = 0;
    for (int i = 0; i < 5; i++) {
        sum += data[i];           // 用索引存取元素，索引從 0 開始
    }
    printf("陣列總和 = %d\n", sum);
    printf("data[0] = %d, data[4] = %d\n", data[0], data[4]);

    // 字串其實是以 '\0' 結尾的 char 陣列
    char name[] = "ESP32-S3";
    printf("字串 = %s\n", name);
    printf("長度 strlen = %d\n", (int)strlen(name));
}
