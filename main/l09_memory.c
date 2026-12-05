#include <stdio.h>
#include <stdlib.h>   // malloc / free
#include <string.h>
#include "esp_heap_caps.h"   // ESP-IDF：查詢剩餘記憶體
#include "lessons.h"

// 第 9 課：記憶體管理（動態配置 malloc / free）
//
// 在微控制器上記憶體很寶貴：用 malloc 向「堆積（heap）」借記憶體，
// 用完一定要用 free 還回去，否則會造成記憶體洩漏（memory leak）。
void lesson_09_memory(void)
{
    printf("\n===== Lesson 09: 記憶體管理 =====\n");

    // 配置前的剩餘堆積
    size_t before = heap_caps_get_free_size(MALLOC_CAP_DEFAULT);
    printf("配置前剩餘堆積 = %u bytes\n", (unsigned)before);

    // 動態配置一個可容納 100 個 int 的陣列
    int n = 100;
    int *arr = (int *)malloc(n * sizeof(int));
    if (arr == NULL) {                 // 一定要檢查是否配置成功
        printf("配置失敗！\n");
        return;
    }

    // 使用這塊記憶體
    for (int i = 0; i < n; i++) {
        arr[i] = i * i;                // 存入平方數
    }
    printf("arr[10] = %d, arr[99] = %d\n", arr[10], arr[99]);

    size_t during = heap_caps_get_free_size(MALLOC_CAP_DEFAULT);
    printf("配置後剩餘堆積 = %u bytes (少了約 %u)\n",
           (unsigned)during, (unsigned)(before - during));

    // 用完歸還，避免記憶體洩漏
    free(arr);
    arr = NULL;                        // 良好習慣：避免變成野指標

    size_t after = heap_caps_get_free_size(MALLOC_CAP_DEFAULT);
    printf("free 之後剩餘堆積 = %u bytes\n", (unsigned)after);
}
