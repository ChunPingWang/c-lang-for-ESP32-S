#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "led_strip.h"   // 由 ESP 元件管理員下載的 managed component
#include "lessons.h"

// 大多數 ESP32-S3 開發板的板載 RGB LED 接在 GPIO48（有些是 GPIO38）。
// 若燈不亮，可改成 38 再試。
#define RGB_GPIO 48

// 第 10 課：硬體範例 — 控制板載 RGB LED（WS2812）
//
// 前面 9 課都是純 C、把結果印到序列埠；這一課則是「C 程式直接控制硬體」：
// 透過 led_strip 驅動程式讓板子上的全彩 LED 依序亮紅、綠、藍（各 50% 亮度）。
void lesson_10_rgb(void)
{
    printf("\n===== Lesson 10: RGB 硬體範例 =====\n");

    // 描述這條燈條：在 RGB_GPIO 上有 1 顆可定址 LED
    led_strip_config_t strip_cfg = {
        .strip_gpio_num = RGB_GPIO,
        .max_leds = 1,
    };
    led_strip_rmt_config_t rmt_cfg = {
        .resolution_hz = 10 * 1000 * 1000,   // 10 MHz
    };

    led_strip_handle_t led;
    ESP_ERROR_CHECK(led_strip_new_rmt_device(&strip_cfg, &rmt_cfg, &led));

    // 跑 3 輪紅→綠→藍，讓後面「全部範例執行完畢」仍會印出來
    for (int round = 0; round < 3; round++) {
        led_strip_set_pixel(led, 0, 128, 0, 0);  // set_pixel(燈條, 索引, R, G, B) 0~255
        led_strip_refresh(led);                   // 把顏色送到 LED
        printf("50%%R\n");
        vTaskDelay(pdMS_TO_TICKS(400));

        led_strip_set_pixel(led, 0, 0, 128, 0);  // 綠 50%
        led_strip_refresh(led);
        printf("50%%G\n");
        vTaskDelay(pdMS_TO_TICKS(400));

        led_strip_set_pixel(led, 0, 0, 0, 128);  // 藍 50%
        led_strip_refresh(led);
        printf("50%%B\n");
        vTaskDelay(pdMS_TO_TICKS(400));
    }

    // 範例結束前把 LED 關掉
    led_strip_clear(led);
}
