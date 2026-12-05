#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "lessons.h"

// ESP-IDF 的進入點（相當於一般 C 的 main）。
// 開機後會依序執行每一課的範例，輸出透過序列埠（115200）送到電腦。
void app_main(void)
{
    printf("\n######## C 語言教學 @ ESP32-S3 開始 ########\n");

    lesson_01_hello();
    lesson_02_arithmetic();
    lesson_03_conditionals();
    lesson_04_loops();
    lesson_05_functions();
    lesson_06_arrays_strings();
    lesson_07_pointers();
    lesson_08_structs();
    lesson_09_memory();
    lesson_10_rgb();

    printf("\n######## 全部範例執行完畢 ########\n");

    // 範例跑完後進入閒置迴圈；vTaskDelay 會把 CPU 讓給系統，
    // 避免觸發看門狗（interrupt watchdog）重開機。
    while (1) {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
