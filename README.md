# C 語言教學（以 ESP32-S3 為執行環境）

本教學的**主角是 C 語言**。我們用一塊 **ESP32-S3** 開發板當作「執行環境」──
每一支範例程式都會真的燒錄進板子裡跑，透過 USB 序列埠把結果印回電腦。

> 📌 本文件中每一段「實際輸出」都是從這塊板子上**真正擷取**下來的，不是手寫假造的。

---

## 1. 事前準備（Prerequisites）

### 1.1 硬體

| 項目 | 說明 |
|------|------|
| 開發板 | ESP32-S3（雙核心 Xtensa LX7，內建 16 MB Flash、8 MB PSRAM） |
| USB 轉序列埠晶片 | QinHeng CH9102（`1a86:55d3`） |
| 傳輸線 | **能傳資料**的 USB 線（純充電線不行） |
| 電腦端序列埠 | `/dev/ttyACM0`，鮑率 **115200** |

### 1.2 作業系統與系統工具

本教學在 **Linux（Fedora）** 上完成。安裝 ESP-IDF 所需的系統套件：

```bash
# Fedora
sudo dnf install git wget flex bison gperf python3 cmake ninja-build ccache dfu-util libusb1
# Debian / Ubuntu 則用：
# sudo apt install git wget flex bison gperf python3 python3-venv cmake ninja-build ccache dfu-util libusb-1.0-0
```

### 1.3 C 編譯工具鏈與 SDK

ESP32-S3 的 C 程式用 **ESP-IDF**（Espressif 官方 C 語言 SDK）編譯。它會自動安裝
Xtensa 架構的 GCC 交叉編譯器。

```bash
mkdir -p ~/esp && cd ~/esp
git clone --recursive https://github.com/espressif/esp-idf.git
cd esp-idf
./install.sh esp32s3          # 下載 esp32s3 專用工具鏈（xtensa-esp32s3-elf-gcc）
```

本機實測安裝版本：**ESP-IDF v5.5.5**、工具鏈 **esp-14.2.0**、Python 3.14。

### 1.4 會用到的函式庫（Libraries / 標頭檔）

範例使用的都是**標準 C 函式庫**（由 ESP-IDF 內建的 newlib 提供），以及少數
ESP-IDF 專用標頭：

| 標頭檔 | 用途 | 出現在哪一課 |
|--------|------|--------------|
| `<stdio.h>` | `printf` 格式化輸出 | 全部 |
| `<stdlib.h>` | `malloc` / `free` 動態記憶體 | L09 |
| `<string.h>` | `strlen` 等字串函式 | L06 |
| `freertos/FreeRTOS.h`、`freertos/task.h` | `vTaskDelay` 延遲、讓出 CPU | main |
| `esp_heap_caps.h` | 查詢剩餘堆積記憶體 | L09 |
| `led_strip.h` | 板載 RGB LED（WS2812）驅動 | L10 |

> 前三個是你在 PC 上寫 C 也會用到的**標準函式庫**，語法完全相同。
> `freertos`、`esp_heap_caps` 是「跑在微控制器上」才需要的環境相關 API。
> `led_strip` 則是第三方元件，會由 ESP 元件管理員依 `main/idf_component.yml` 自動下載
> （第一次 `idf.py build` 需連網）。

### 1.5 權限設定（一次即可）

要免 `sudo` 存取序列埠，使用者需加入 `dialout` 群組（加完要重新登入）：

```bash
sudo usermod -aG dialout $USER
groups | grep dialout     # 確認有 dialout
```

---

## 2. 這塊板子的實測資訊

用 esptool 讀到的硬體資訊（供參考）：

| 項目 | 數值 |
|------|------|
| 晶片 | ESP32-S3 (QFN56) rev v0.2 |
| 功能 | Wi-Fi、藍牙 5 (LE)、雙核心 + LP core、240 MHz |
| PSRAM | 8 MB（內嵌） |
| Flash | 16 MB |
| MAC | `44:BD:8D:70:E1:04` |

---

## 3. 專案結構

```
c-lang-for-ESP32-S/
├── CMakeLists.txt            # 專案最上層建置檔
├── main/
│   ├── CMakeLists.txt        # 列出所有要編譯的 .c 檔
│   ├── idf_component.yml     # 宣告第三方相依元件（led_strip，第 10 課用）
│   ├── lessons.h             # 所有課程函式的宣告
│   ├── main.c                # 進入點 app_main()，依序執行每一課
│   ├── l01_hello.c           # 第 1 課
│   ├── l02_arithmetic.c      # 第 2 課
│   ├── ...                   # 第 3~9 課
│   └── l10_rgb.c             # 第 10 課（硬體範例）
└── README.md                 # 本文件
```

每一課都是一個獨立的 C 函式，`main.c` 的 `app_main()` 會把它們依序叫出來執行。

---

## 4. 編譯、燒錄、觀察輸出

```bash
# 1) 載入 ESP-IDF 環境（每開一個新 terminal 都要做一次）
. ~/esp/esp-idf/export.sh

# 2) 設定晶片型號（每個專案第一次做即可）
idf.py set-target esp32s3

# 3) 編譯 C 程式
idf.py build

# 4) 燒錄到板子，並開啟序列埠監看畫面（按 Ctrl+] 離開）
idf.py -p /dev/ttyACM0 flash monitor
```

`app_main()` 是 ESP-IDF 程式的進入點（相當於一般 C 的 `main`）：

```c
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "lessons.h"

void app_main(void)
{
    lesson_01_hello();
    lesson_02_arithmetic();
    // ... 依序執行到第 9 課

    // 範例跑完後進入閒置迴圈。vTaskDelay 會把 CPU 讓給系統，
    // 否則長時間佔住 CPU 會觸發看門狗（watchdog）重開機。
    while (1) {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
```

> **為什麼是 `vTaskDelay` 而不是一般的 `sleep`？**
> ESP32 上跑著一個小型即時作業系統 FreeRTOS。`vTaskDelay` 在等待時會把 CPU 讓給
> 其他工作（包含系統看門狗），避免當機重開。

---

## 5. 開發與除錯流程

### 5.1 開發循環（edit → build → flash → observe）

寫 C 程式在板子上跑，基本上就是這個反覆循環：

```
修改 .c 原始碼  →  idf.py build  →  idf.py flash  →  看序列埠輸出/板子行為  →  再修改
```

常用的 `idf.py` 指令：

| 指令 | 作用 |
|------|------|
| `idf.py build` | 編譯（只會重編有改動的檔案，很快） |
| `idf.py flash` | 燒錄 bootloader + 分割表 + app |
| `idf.py app-flash` | **只**燒 app（沒改分割表時更快） |
| `idf.py monitor` | 開啟序列埠監看（`Ctrl+]` 離開） |
| `idf.py flash monitor` | 燒錄後立刻監看（最常用） |
| `idf.py menuconfig` | 文字選單調整專案設定（例如 log 等級、Flash 大小） |
| `idf.py size` | 看韌體佔用的 Flash / RAM 大小 |
| `idf.py fullclean` | 清掉 build/ 重來（卡住時用） |

> 小技巧：`idf.py monitor` 畫面中按 **`Ctrl+T` 再按 `Ctrl+R`** 可重啟板子重新觀察開機流程。

### 5.2 用日誌除錯（printf 與 ESP_LOGx）

最直接的除錯法就是印出來。本教學用 `printf`；實務上建議用 ESP-IDF 的分級日誌，
可依等級過濾、附帶模組標籤與時間戳：

```c
#include "esp_log.h"
static const char *TAG = "MyApp";

ESP_LOGI(TAG, "資訊：目前數值 = %d", value);   // I=Info
ESP_LOGW(TAG, "警告：接近上限");               // W=Warn
ESP_LOGE(TAG, "錯誤：配置失敗");               // E=Error
```

日誌等級可用 `idf.py menuconfig` →「Component config → Log output」調整。

### 5.3 讀懂當機訊息（Guru Meditation / Backtrace）

ESP32 當機時會印出類似這樣的訊息（本板原廠韌體就曾因**看門狗逾時**當機）：

```
Guru Meditation Error: Core 0 panic'ed (Interrupt wdt timeout on CPU0)
Backtrace: 0x420fa067:0x3fcf4820 0x42002e77:0x3fcf4840 ...
```

- **用 `idf.py monitor` 觀看時，backtrace 會被自動解析成「檔案:行號」**，直接指出出事位置。
- 若只有一串位址，可用內建解碼器還原：
  ```bash
  idf.py monitor            # 最省事，會自動解析
  # 或手動：
  xtensa-esp32s3-elf-addr2line -pfiaC -e build/c_lang_esp32s.elf 0x420fa067
  ```
- **常見原因**：長時間佔住 CPU（忘了 `vTaskDelay`）、存取空指標、陣列越界、堆疊溢位。
  本教學的 `app_main` 結尾用 `vTaskDelay` 讓出 CPU，就是為了避免看門狗逾時。

### 5.4 JTAG / GDB 單步除錯（進階，已實測）

ESP32-S3 **內建 USB-JTAG**，可做中斷點、單步、看變數、讀暫存器。

**步驟 0：接上原生 USB 埠**
內建 JTAG 走的是 S3 晶片自己的 USB（GPIO19/20），**不是**本教學燒錄用的那個序列埠。
要把板子上**另一個標示 USB / USB-JTAG 的 Type-C 埠**也接到電腦，接上後 `lsusb` 會多出：
```
Bus 003 Device 007: ID 303a:1001 Espressif USB JTAG/serial debug unit
```

**步驟 1：開放 USB 權限（一次即可）**
這個原生 USB 裝置預設屬 root、一般使用者不可寫，OpenOCD 會報
`libusb_open() failed with LIBUSB_ERROR_ACCESS`。加一條 udev 規則即可解決：
```bash
echo 'SUBSYSTEM=="usb", ATTRS{idVendor}=="303a", ATTRS{idProduct}=="1001", MODE="0666"' \
  | sudo tee /etc/udev/rules.d/99-esp32-jtag.rules
sudo udevadm control --reload-rules && sudo udevadm trigger
# 確認裝置變成 crw-rw-rw-（結尾有 rw）即可
```

**步驟 2：啟動 OpenOCD（開一個終端機）**
```bash
idf.py openocd      # 看到 "Listening on port 3333 for gdb connections" 代表連上了
```

**步驟 3：用 GDB 連上去設中斷點（另開一個終端機）**
```bash
idf.py gdb          # 會自動載入 build/c_lang_esp32s.elf 並連到 :3333
# GDB 內常用指令：
#   hb app_main     設硬體中斷點
#   c               繼續執行（會停在中斷點）
#   bt              看呼叫堆疊
#   n               單步（不進入函式）
#   p value         印變數
```

**本機實測結果**（已在這塊板子上成功執行）：命中 `app_main` 中斷點、印出呼叫堆疊、單步前進：
```
Thread 2 "main" hit Breakpoint 1, app_main () at .../main/main.c:10
10          printf("\n######## C 語言教學 @ ESP32-S3 開始 ########\n");
#0  app_main () at .../main/main.c:10
#1  0x42017c32 in main_task (args=0x0) at .../freertos/app_startup.c:215
#2  0x4037b4b0 in vPortTaskWrapper (...) at .../xtensa/port.c:143
$1 = 0x42009c7f          # PC 暫存器
# 單步兩次後：
13          lesson_02_arithmetic();
```

### 5.5 核心傾印（Core Dump）

可在 `menuconfig` 開啟 core dump，當機時把當下狀態存到 Flash，事後用
`idf.py coredump-info` / `coredump-debug` 分析，適合追查難重現的當機。

---

## 6. 課程與實測結果

以下每一課都附上「C 原始碼」與「實際在 ESP32-S3 上跑出來的輸出」。

### 第 1 課：Hello、基本型別與 printf

認識 `int`、`float`、`char`、字串，以及 `printf` 的格式符號
（`%d` 整數、`%f` 浮點、`%c` 字元、`%s` 字串）。

```c
int   age   = 25;        // 整數
float pi    = 3.14159f;  // 浮點數
char  grade = 'A';       // 字元（單引號）

printf("整數 age   = %d\n", age);
printf("浮點 pi    = %.2f\n", pi);   // .2 = 小數兩位
printf("字元 grade = %c\n", grade);
printf("字串        = %s\n", "C 語言");
```

**實際輸出：**
```
===== Lesson 01: Hello / 型別 =====
Hello, C on ESP32-S3!
整數 age   = 25
浮點 pi    = 3.14
字元 grade = A
字串        = C 語言
```

### 第 2 課：變數與算術運算子

`+ - * /` 以及取餘數 `%`。注意**整數相除會捨去小數**。

```c
int a = 17, b = 5;
printf("a / b = %d\n", a / b);          // 整數相除 -> 3
printf("a %% b = %d\n", a % b);         // 取餘數 -> 2
printf("(float)a / b = %.2f\n", (float)a / b);  // 轉型後 -> 3.40
```

**實際輸出：**
```
===== Lesson 02: 算術運算 =====
a = 17, b = 5
a + b = 22
a - b = 12
a * b = 85
a / b = 3  (整數相除會捨去小數)
a % b = 2  (% 是取餘數)
(float)a / b = 3.40
```

### 第 3 課：條件判斷

`if / else if / else`，以及比較運算子與邏輯運算子 `&&`、`||`、`!`。

```c
int score = 72;
if (score >= 90)      printf("等第 A\n");
else if (score >= 60) printf("等第 C（及格）\n");
else                  printf("不及格\n");

if (temp > 28 && humidity > 70)  // && 代表「而且」
    printf("又熱又濕，建議開除濕機\n");
```

**實際輸出：**
```
===== Lesson 03: 條件判斷 =====
score = 72 -> 等第 C（及格）
又熱又濕，建議開除濕機
!(score == 100) = 1
```

### 第 4 課：迴圈

`for`、`while` 與 `break` / `continue`。

```c
for (int i = 1; i <= 5; i++) printf("%d ", i);   // 1 2 3 4 5

int sum = 0, n = 1;
while (n <= 10) { sum += n; n++; }               // 1+2+...+10 = 55

for (int i = 1; i <= 10; i++) {
    if (i % 2 == 0) continue;   // 跳過偶數
    if (i > 7) break;           // 超過 7 就離開
    printf("%d ", i);           // 1 3 5 7
}
```

**實際輸出：**
```
===== Lesson 04: 迴圈 =====
for  : 1 2 3 4 5 
while: 1..10 總和 = 55
skip : 1 3 5 7 
```

### 第 5 課：函式

自訂函式、參數、回傳值，以及**遞迴**（函式呼叫自己）。

```c
static int add(int x, int y) { return x + y; }

static int factorial(int n) {
    if (n <= 1) return 1;            // 終止條件
    return n * factorial(n - 1);     // 呼叫自己
}
```

**實際輸出：**
```
===== Lesson 05: 函式 =====
add(3, 4)     = 7
factorial(5)  = 120
add(10, add(20, 30)) = 60
```

### 第 6 課：陣列與字串

陣列索引從 0 開始；字串是以 `'\0'` 結尾的 `char` 陣列。

```c
int data[5] = {10, 20, 30, 40, 50};
int sum = 0;
for (int i = 0; i < 5; i++) sum += data[i];   // 總和 150

char name[] = "ESP32-S3";
printf("長度 = %d\n", (int)strlen(name));      // 8
```

**實際輸出：**
```
===== Lesson 06: 陣列與字串 =====
陣列總和 = 150
data[0] = 10, data[4] = 50
字串 = ESP32-S3
長度 strlen = 8
```

### 第 7 課：指標

`&` 取得變數位址，`*` 解參考（存取指標指向的值）。用指標可讓函式修改到原變數。

```c
int value = 42;
int *ptr = &value;     // ptr 指向 value
*ptr = 100;            // 透過指標改值 -> value 變成 100

static void swap(int *p, int *q) {   // 傳位址進來才改得到原變數
    int tmp = *p; *p = *q; *q = tmp;
}
```

**實際輸出：**
```
===== Lesson 07: 指標 =====
value      = 42
*ptr       = 42  (透過指標讀值)
改後 value = 100
swap 後 a = 2, b = 1
```

### 第 8 課：結構（struct）

把多個相關欄位包成一個資料型別。

```c
typedef struct {
    const char *name;
    float       temperature;
    int         humidity;
} SensorReading;

SensorReading r = { .name = "客廳", .temperature = 26.5f, .humidity = 55 };
printf("溫度 = %.1f 度\n", r.temperature);   // 用 . 存取欄位
r.temperature += 1.0f;                        // 修改欄位
```

**實際輸出：**
```
===== Lesson 08: 結構 struct =====
地點 = 客廳
溫度 = 26.5 度
濕度 = 55 %
升溫後 = 27.5 度
```

### 第 9 課：記憶體管理（動態配置）

用 `malloc` 向「堆積（heap）」借記憶體，用完一定要 `free` 還回去，否則會
**記憶體洩漏**。在微控制器上記憶體有限，這點特別重要。本課還用 ESP-IDF 的
`heap_caps_get_free_size()` 觀察配置前後剩餘記憶體的變化。

```c
#include <stdlib.h>
#include "esp_heap_caps.h"

size_t before = heap_caps_get_free_size(MALLOC_CAP_DEFAULT);

int *arr = (int *)malloc(100 * sizeof(int));   // 借 100 個 int
if (arr == NULL) { printf("配置失敗！\n"); return; }  // 一定要檢查
for (int i = 0; i < 100; i++) arr[i] = i * i;

free(arr);     // 用完歸還
arr = NULL;    // 良好習慣：避免變成野指標
```

**實際輸出：**（注意 free 之後記憶體完全還原）
```
===== Lesson 09: 記憶體管理 =====
配置前剩餘堆積 = 387980 bytes
arr[10] = 100, arr[99] = 9801
配置後剩餘堆積 = 387576 bytes (少了約 404)
free 之後剩餘堆積 = 387980 bytes
```

### 第 10 課：RGB 硬體範例（控制板載 LED）

前面 9 課都是純 C、把結果印到序列埠；這一課讓 **C 程式直接控制硬體**：透過
`led_strip` 驅動板上的全彩 LED（WS2812，接在 GPIO48），依序亮紅、綠、藍（各 50% 亮度）。

這也示範了如何使用**第三方元件**：在 `main/idf_component.yml` 宣告
`espressif/led_strip: ^3.0.0` 後，`idf.py build` 會自動下載到 `managed_components/`。

```c
#include "led_strip.h"
#define RGB_GPIO 48    // 板載 RGB LED 腳位（有些板子是 38）

led_strip_config_t strip_cfg = { .strip_gpio_num = RGB_GPIO, .max_leds = 1 };
led_strip_rmt_config_t rmt_cfg = { .resolution_hz = 10 * 1000 * 1000 };

led_strip_handle_t led;
ESP_ERROR_CHECK(led_strip_new_rmt_device(&strip_cfg, &rmt_cfg, &led));

led_strip_set_pixel(led, 0, 128, 0, 0);  // set_pixel(燈條, 索引, R, G, B)，0~255
led_strip_refresh(led);                   // 把顏色送到 LED
```

**實際輸出：**（同時板上 LED 會亮紅→綠→藍，共 3 輪）
```
===== Lesson 10: RGB 硬體範例 =====
50%R
50%G
50%B
50%R
50%G
50%B
50%R
50%G
50%B
```

---

## 7. 疑難排解

| 症狀 | 可能原因 / 解法 |
|------|-----------------|
| 找不到 `/dev/ttyACM0` | 換一條能傳資料的 USB 線；重插後用 `ls /dev/ttyACM*` 確認 |
| 開啟序列埠「Permission denied」 | 沒加入 `dialout` 群組（見 §1.5），加完要重新登入 |
| 畫面是亂碼 | 鮑率錯誤，請用 **115200** |
| `idf.py` 找不到指令 | 忘了先 `. ~/esp/esp-idf/export.sh` |
| 編譯出現找不到標頭檔 | 檢查 `main/CMakeLists.txt` 的 `SRCS` 是否列到該 `.c` 檔 |
| 一直重開機 / 看到 `Interrupt wdt timeout` | 程式長時間佔住 CPU，記得用 `vTaskDelay` 讓出 CPU |
| JTAG `LIBUSB_ERROR_ACCESS` | 原生 USB 裝置權限不足，加 §5.4 步驟 1 的 udev 規則（`MODE="0666"`） |
| `esp_usb_jtag: could not find or open device` | 沒接原生 USB 埠，或 `lsusb` 看不到 `303a:1001`（見 §5.4 步驟 0） |

---

## 8. 快速指令參考

```bash
# 環境
. ~/esp/esp-idf/export.sh        # 載入 SDK（每個 terminal 一次）
idf.py set-target esp32s3        # 設定晶片（每個專案一次）

# 編譯 / 燒錄 / 監看
idf.py build
idf.py -p /dev/ttyACM0 flash monitor   # Ctrl+] 離開

# 看板子資訊
.venv/bin/esptool --port /dev/ttyACM0 chip-id
```

祝學習愉快！🚀
