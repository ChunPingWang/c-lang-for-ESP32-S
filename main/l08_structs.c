#include <stdio.h>
#include "lessons.h"

// 定義一個結構：代表一次感測器讀值
typedef struct {
    const char *name;
    float       temperature;
    int         humidity;
} SensorReading;

// 第 8 課：結構 struct
void lesson_08_structs(void)
{
    printf("\n===== Lesson 08: 結構 struct =====\n");

    // 建立並初始化結構
    SensorReading r = {
        .name = "客廳",
        .temperature = 26.5f,
        .humidity = 55,
    };

    // 用 . 存取欄位
    printf("地點 = %s\n", r.name);
    printf("溫度 = %.1f 度\n", r.temperature);
    printf("濕度 = %d %%\n", r.humidity);

    // 修改欄位
    r.temperature += 1.0f;
    printf("升溫後 = %.1f 度\n", r.temperature);
}
