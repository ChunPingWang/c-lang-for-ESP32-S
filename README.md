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

> 前三個是你在 PC 上寫 C 也會用到的**標準函式庫**，語法完全相同。
> 後兩個是因為「跑在微控制器上」才需要的環境相關 API。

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
│   ├── lessons.h             # 所有課程函式的宣告
│   ├── main.c                # 進入點 app_main()，依序執行每一課
│   ├── l01_hello.c           # 第 1 課
│   ├── l02_arithmetic.c      # 第 2 課
│   ├── ...                   # 第 3~8 課
│   └── l09_memory.c          # 第 9 課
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

## 5. 課程與實測結果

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

---

## 6. 疑難排解

| 症狀 | 可能原因 / 解法 |
|------|-----------------|
| 找不到 `/dev/ttyACM0` | 換一條能傳資料的 USB 線；重插後用 `ls /dev/ttyACM*` 確認 |
| 開啟序列埠「Permission denied」 | 沒加入 `dialout` 群組（見 §1.5），加完要重新登入 |
| 畫面是亂碼 | 鮑率錯誤，請用 **115200** |
| `idf.py` 找不到指令 | 忘了先 `. ~/esp/esp-idf/export.sh` |
| 編譯出現找不到標頭檔 | 檢查 `main/CMakeLists.txt` 的 `SRCS` 是否列到該 `.c` 檔 |
| 一直重開機 / 看到 `Interrupt wdt timeout` | 程式長時間佔住 CPU，記得用 `vTaskDelay` 讓出 CPU |

---

## 7. 快速指令參考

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
