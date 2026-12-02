# Bộ Đề & Tài Liệu Phỏng Vấn Embedded C / Firmware (Coding, Datasheet, Logic & Kiến Thức)

Tài liệu tổng hợp dành cho buổi phỏng vấn Embedded, bao gồm:
1. **Phần 1 — Bài tập Live-Coding ngắn gọn (3–10 phút/bài):**
   * Nhóm 1: Viết lại hàm bộ nhớ chuẩn (`memcpy`, `memmove`, `memcmp`).
   * Nhóm 2: Bitwise tốc độ cao.
   * Nhóm 3: Mảng & Con trỏ *In-place* (`O(1)` RAM).
   * Nhóm 4: **Đọc Datasheet & Cấu hình Thanh ghi Driver thực chiến** (`GPIO`, `UART1`, `TIM2`, bẫy `rc_w1` vs `rc_w0`).
   * Nhóm 5: **Thuật toán kiểu LeetCode cho Embedded & Câu đố Tư duy Logic (Brain-Teasers)**.
2. **Phần 2 — Kịch bản chọn đề Coding 15–20 phút gợi ý.**
3. **Phần 3 — Ngân hàng câu hỏi Kiến thức & Kinh nghiệm (C, MCU, RTOS, Ring Buffer, FOTA + 10 câu chuyên sâu về Ngắt, DMA, Watchdog, Stack, HardFault, Macro...)** kèm gợi ý trả lời trọng tâm.
4. **Phụ lục — Tham khảo bài coding challenge Embedded trên VOZ.**

---

## Phần 1: Các Bài Tập Live-Coding, Đọc Datasheet & Thuật Toán

```c
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <limits.h>
```

### 1. Nhóm Viết Lại Hàm Chuẩn `<string.h>` Bằng Con Trỏ

#### Bài 1.1: Viết lại `memcpy` (và câu hỏi tối ưu tốc độ)
* **Yêu cầu:** Copy `n` bytes từ `src` sang `dest` và trả về `dest`.
* **Điểm đánh giá / Bẫy:**
  * Không được cộng hoặc dereference trực tiếp con trỏ `void *` — phải ép sang `uint8_t *` và `const uint8_t *`.
  * *Câu hỏi mở rộng:* Làm sao tối ưu tốc độ `memcpy` trên MCU 32-bit? → Khi địa chỉ `dest` và `src` cùng chia hết cho 4 (*4-byte aligned*), copy từng khối `uint32_t` (4 bytes/lần), phần dư lẻ (`n % 4`) ở đầu/cuối mới copy theo từng `uint8_t`.

```c
void *my_memcpy(void *dest, const void *src, size_t n) {
    if (dest == NULL || src == NULL) {
        return dest;
    }
    uint8_t *d = (uint8_t *)dest;
    const uint8_t *s = (const uint8_t *)src;
    while (n--) {
        *d++ = *s++;
    }
    return dest;
}
```

#### Bài 1.2: Viết lại `memmove` (Xử lý vùng nhớ chồng lấp — *Overlapping Memory*)
* **Yêu cầu:** Copy `n` bytes từ `src` sang `dest` sao cho vẫn an toàn khi 2 vùng nhớ chồng lấp lên nhau trên cùng một mảng (ví dụ: `my_memmove(buf + 2, buf, 10)`).
* **Điểm đánh giá / Bẫy:**
  * Nếu `dest > src` và `dest < src + n`, việc copy xuôi từ đầu sẽ ghi đè làm hỏng dữ liệu nguồn chưa kịp đọc → bắt buộc phải copy **ngược từ cuối về đầu**.

```c
void *my_memmove(void *dest, const void *src, size_t n) {
    if (dest == NULL || src == NULL || dest == src || n == 0U) {
        return dest;
    }
    uint8_t *d = (uint8_t *)dest;
    const uint8_t *s = (const uint8_t *)src;

    if ((uintptr_t)d > (uintptr_t)s && (uintptr_t)d < (uintptr_t)s + n) {
        /* Chồng lấp và dest nằm sau src: copy ngược từ cuối về đầu */
        d += n;
        s += n;
        while (n--) {
            *--d = *--s;
        }
    } else {
        /* Copy xuôi bình thường */
        while (n--) {
            *d++ = *s++;
        }
    }
    return dest;
}
```

#### Bài 1.3: Viết lại `memcmp`
* **Yêu cầu:** So sánh `n` bytes giữa `s1` và `s2`, trả về `< 0`, `0`, hoặc `> 0`.
* **Điểm đánh giá / Bẫy:**
  * **Bẫy kinh điển:** Phải ép sang kiểu không dấu **`const uint8_t *` (`unsigned char`)**, tuyệt đối không ép sang `const char *` (nếu `char` có dấu, byte `0xFF` sẽ bị hiểu là `-1 < 0x01`, trả về dấu sai chuẩn C).

```c
int my_memcmp(const void *s1, const void *s2, size_t n) {
    const uint8_t *p1 = (const uint8_t *)s1;
    const uint8_t *p2 = (const uint8_t *)s2;
    while (n--) {
        if (*p1 != *p2) {
            return (int)(*p1) - (int)(*p2);
        }
        p1++;
        p2++;
    }
    return 0;
}
```

---

### 2. Nhóm Bitwise Tốc Độ Cao

#### Bài 2.1: Đảo Endianness 32-bit (Big-Endian ↔ Little-Endian)
* **Yêu cầu:** Đổi `0x12345678` thành `0x78563412` bằng phép dịch bit và mặt nạ bit.

```c
uint32_t swap_endian32(uint32_t val) {
    return ((val & 0x000000FFUL) << 24) |
           ((val & 0x0000FF00UL) << 8)  |
           ((val & 0x00FF0000UL) >> 8)  |
           ((val & 0xFF000000UL) >> 24);
}
```

#### Bài 2.2: Đếm số bit `1` & Kiểm tra lũy thừa của 2
* **Điểm đánh giá:**
  * Dùng thuật toán Brian Kernighan `n &= (n - 1)` xóa bit `1` thấp nhất sau mỗi vòng lặp thay vì luôn lặp đủ 32 vòng.
  * Kiểm tra lũy thừa của 2 phải nhớ điều kiện `n != 0`.

```c
uint8_t count_set_bits(uint32_t n) {
    uint8_t count = 0U;
    while (n != 0U) {
        n &= (n - 1U);
        count++;
    }
    return count;
}

bool is_power_of_two(uint32_t n) {
    return (n != 0U) && ((n & (n - 1U)) == 0U);
}
```

#### Bài 2.3: Đảo ngược thứ tự các bit trong 1 byte
* **Ứng dụng:** Ngoại vi phần cứng SPI chỉ hỗ trợ truyền MSB-first nhưng IC ngoại vi yêu cầu LSB-first.
* **Ví dụ:** `0b11010000` (`0xD0`) → `0b00001011` (`0x0B`).

```c
uint8_t reverse_byte(uint8_t b) {
    uint8_t res = 0U;
    for (uint8_t i = 0U; i < 8U; i++) {
        res = (uint8_t)((res << 1) | (b & 0x01U));
        b >>= 1;
    }
    return res;
}
```

#### Bài 2.4: Ghi giá trị vào một cụm Bitfield bất kỳ trên thanh ghi 32-bit
* **Yêu cầu:** Ghi `val` vào cụm `width` bit bắt đầu từ vị trí `pos` của `reg`.
* **Điểm đánh giá / Bẫy:**
  * Che `val & mask` để tránh `val` tràn sang các bit lân cận.
  * Tránh *Undefined Behavior* khi `width == 32` (`1UL << 32` trên kiểu 32-bit là UB trong C).

```c
uint32_t write_bitfield(uint32_t reg, uint8_t pos, uint8_t width, uint32_t val) {
    if (width == 0U || pos >= 32U || (pos + width) > 32U) {
        return reg;
    }
    uint32_t mask = (width == 32U) ? 0xFFFFFFFFUL : ((1UL << width) - 1UL);
    reg &= ~(mask << pos);
    reg |= ((val & mask) << pos);
    return reg;
}
```

---

### 3. Nhóm Mảng & Con Trỏ *In-place* (`O(1)` RAM)

#### Bài 3.1: Đảo ngược mảng & Xoay mảng sang phải `k` bước tại chỗ bằng Con trỏ
* **Yêu cầu:** Dùng 2 con trỏ `*left` và `*right`, không cấp phát mảng phụ (`O(1)` RAM).

```c
void reverse_array(uint8_t *arr, size_t len) {
    if (arr == NULL || len < 2U) {
        return;
    }
    uint8_t *left = arr;
    uint8_t *right = arr + len - 1U;
    while (left < right) {
        uint8_t tmp = *left;
        *left++ = *right;
        *right-- = tmp;
    }
}

/* Mở rộng: Xoay mảng sang phải k phần tử không tốn thêm RAM */
void rotate_right(uint8_t *arr, size_t len, size_t k) {
    if (arr == NULL || len < 2U) {
        return;
    }
    k %= len;
    if (k == 0U) {
        return;
    }
    reverse_array(arr, len);
    reverse_array(arr, k);
    reverse_array(arr + k, len - k);
}
```

#### Bài 3.2: Lọc bỏ byte rác trực tiếp trên Buffer nhận UART bằng 2 con trỏ
* **Yêu cầu:** Xóa mọi phần tử có giá trị bằng `target` ngay trên mảng `buf` trong `O(n)` thời gian, trả về độ dài mới.

```c
size_t remove_target_bytes(uint8_t *buf, size_t len, uint8_t target) {
    if (buf == NULL) {
        return 0U;
    }
    uint8_t *write_ptr = buf;
    const uint8_t *read_ptr = buf;
    const uint8_t *end_ptr = buf + len;

    while (read_ptr < end_ptr) {
        if (*read_ptr != target) {
            *write_ptr++ = *read_ptr;
        }
        read_ptr++;
    }
    return (size_t)(write_ptr - buf);
}
```

#### Bài 3.3: Ghép mảng 6 bytes Big-Endian từ cảm biến I2C sang 3 trục `int16_t`
* **Yêu cầu:** Chuyển mảng `[XH, XL, YH, YL, ZH, ZL]` thành `int16_t out_xyz[3]`.
* **Điểm đánh giá / Bẫy:** Không ép thẳng `(const int16_t *)raw` vì sai Endianness trên MCU Little-Endian và dễ dính lỗi *Unaligned Memory Access*. Ép từng byte sang `uint16_t` trước khi dịch bit.

```c
void parse_accel_xyz(const uint8_t raw[6], int16_t out_xyz[3]) {
    if (raw == NULL || out_xyz == NULL) {
        return;
    }
    for (size_t i = 0U; i < 3U; i++) {
        uint16_t hi = (uint16_t)raw[2U * i];
        uint16_t lo = (uint16_t)raw[2U * i + 1U];
        out_xyz[i] = (int16_t)((hi << 8) | lo);
    }
}
```

---

### 4. Nhóm Đọc Datasheet & Cấu Hình Thanh Ghi Driver Thực Chiến

#### Bài 4.1: Ánh xạ `struct` thanh ghi GPIO & Viết hàm `gpio_set_mode`
* **Đề bài:** Địa chỉ nền `GPIOA` là `0x40020000`. Thanh ghi `MODER` ở offset `0x00` (mỗi chân `0..15` chiếm 2 bit cấu hình `mode` từ `0..3`), `IDR` ở offset `0x10` (chỉ đọc), `ODR` ở offset `0x14`. Hãy khai báo `struct` ánh xạ thanh ghi và viết hàm `gpio_set_mode`.
* **Điểm đánh giá / Bẫy:**
  * Dùng `volatile` cho mọi thanh ghi (và `const volatile` cho thanh ghi chỉ đọc `IDR`).
  * Phải chèn `RESERVED[3]` lấp khoảng trống từ offset `0x04` đến `0x0C`.
  * Đọc thanh ghi ra biến tạm `tmp`, sửa trên `tmp`, rồi ghi lại một lần duy nhất vào `port->MODER` để tránh xung nhiễu trạng thái trung gian trên chân GPIO.

```c
#define GPIOA_BASE  (0x40020000UL)

typedef struct {
    volatile uint32_t       MODER;        /* Offset 0x00: Mode register (RW) */
    uint32_t                RESERVED[3];  /* Offset 0x04 - 0x0C */
    const volatile uint32_t IDR;          /* Offset 0x10: Input data register (RO) */
    volatile uint32_t       ODR;          /* Offset 0x14: Output data register (RW) */
} GPIO_TypeDef;

#define GPIOA       ((GPIO_TypeDef *)GPIOA_BASE)

int gpio_set_mode(GPIO_TypeDef *port, uint8_t pin, uint8_t mode) {
    if (port == NULL || pin >= 16U || mode > 3U) {
        return -1;
    }
    uint8_t shift = pin * 2U;
    uint32_t tmp = port->MODER;
    tmp &= ~(0x3UL << shift);
    tmp |= ((uint32_t)mode << shift);
    port->MODER = tmp;
    return 0;
}
```

#### Bài 4.2: Sửa lỗi xóa cờ ngắt Driver — Bẫy thanh ghi *Write-1-to-Clear (`rc_w1`)*
* **Đề bài (2 phút đọc code):** Thanh ghi trạng thái `UART->ISR` có cơ chế **`rc_w1`** (ghi `1` vào bit nào thì xóa cờ bit đó, ghi `0` không ảnh hưởng). Tại sao dòng code xóa cờ ngắt bit 5 dưới đây bị lỗi nghiêm trọng?
  ```c
  UART->ISR |= (1UL << 5); /* SAI! */
  ```
* **Đáp án:**
  * Phép `|=` sẽ **đọc toàn bộ `UART->ISR`** ra trước; nếu lúc đó các bit cờ ngắt khác (ví dụ bit 6, bit 7) cũng đang bằng `1`, lệnh ghi lại sẽ ghi số `1` vào cả các bit đó → **làm mất cờ ngắt khác chưa kịp xử lý**.
  * **Cách sửa đúng:** Ghi trực tiếp bằng dấu `=`, không đọc-sửa-ghi:
    ```c
    UART->ISR = (1UL << 5); /* ĐÚNG */
    ```

---

#### Bài 4.3 (Thực chiến đọc Datasheet 1): Cấu hình ngoại vi `UART1` (`115200 8-N-1` + Ngắt RX)

**Trích xuất Datasheet cung cấp cho ứng viên:**
* **Xung nhịp bus:** `f_PCLK = 16 MHz`. Thanh ghi cấp xung `RCC_APB2ENR` tại địa chỉ `0x40023844` — **Bit 4 (`UART1EN`)**: `0` = Clock disabled, `1` = Clock enabled.
* **Địa chỉ nền `UART1`:** `0x40011000` (tất cả thanh ghi 32-bit):

| Thanh ghi | Offset | Giá trị Reset | Mô tả các Bit quan trọng |
| :--- | :--- | :--- | :--- |
| `UART_SR` | `0x00` | `0x000000C0` | **Bit 7 (`TXE`, `r`):** `1` = Thanh ghi truyền trống, sẵn sàng nhận byte mới.<br>**Bit 5 (`RXNE`, `rc_w0`):** `1` = Đã nhận được dữ liệu trong `UART_DR`. |
| `UART_DR` | `0x04` | `0xXXXXXXXX` | **Bit `[8:0]` (`DR`, `rw`):** Thanh ghi dữ liệu truyền/nhận. |
| `UART_BRR` | `0x08` | `0x00000000` | **Bit `[15:4]` (`DIV_Mantissa[11:0]`, `rw`):** Phần nguyên của `UARTDIV`.<br>**Bit `[3:0]` (`DIV_Fraction[3:0]`, `rw`):** Phần lẻ của `UARTDIV * 16` (làm tròn số nguyên gần nhất).<br>*Công thức:* `UARTDIV = f_PCLK / (16 * Baudrate)`. |
| `UART_CR1` | `0x0C` | `0x00000000` | **Bit 13 (`UE`, `rw`):** UART Enable (`0` = Tắt, `1` = Bật).<br>**Bit 12 (`M`, `rw`):** Word length (`0` = 8 data bits, `1` = 9 data bits).<br>**Bit 10 (`PCE`, `rw`):** Parity control (`0` = No parity, `1` = Parity enabled).<br>**Bit 5 (`RXNEIE`, `rw`):** RXNE Interrupt Enable (`1` = Bật ngắt nhận).<br>**Bit 3 (`TE`, `rw`):** Transmitter Enable (`1` = Bật bộ truyền).<br>**Bit 2 (`RE`, `rw`):** Receiver Enable (`1` = Bật bộ nhận). |

> **Lưu ý trong Datasheet:** *"Không được thay đổi `UART_BRR` và các bit cấu hình khung truyền (`M`, `PCE`) khi `UE = 1`. Stop bits mặc định ở `UART_CR2` đã là 1 Stop bit sau Reset."*

* **Yêu cầu đề bài:**
  1. Tính giá trị nạp vào `UART_BRR` cho Baudrate = `115200 bps` với `f_PCLK = 16 MHz`.
  2. Định nghĩa `UART_TypeDef` và viết hàm `void uart1_init_115200_8N1(void)` bật truyền/nhận + ngắt nhận, kèm hàm `int uart1_send_byte(uint8_t data, uint32_t timeout)`.
* **Điểm đánh giá / Bẫy:**
  * **Bẫy 1 (Quên bật Clock RCC):** Nếu chưa set bit 4 của `RCC_APB2ENR` mà đã ghi vào `UART1`, mọi thao tác ghi đều vô hiệu!
  * **Bẫy 2 (Tính `BRR` & không dùng `float`):** `UARTDIV = 16000000 / (16 * 115200) = 8.68055` → `Mantissa = 8`, `Fraction = round(0.68055 * 16) = round(10.89) = 11 (0xB)` → `BRR = (8 << 4) | 11 = 0x008B`. *(Điểm cộng lớn nếu biết công thức số nguyên làm tròn tổng quát `(f_pclk + baud / 2U) / baud` không cần FPU!).*
  * **Bẫy 3 (Trình tự bật `UE`):** Phải xóa `UE = 0` trước, cấu hình xong `BRR` và `CR1`, rồi mới set `UE = 1` ở bước cuối cùng.

```c
#define RCC_APB2ENR     (*(volatile uint32_t *)0x40023844UL)
#define UART1_BASE      (0x40011000UL)

typedef struct {
    volatile uint32_t SR;   /* Offset 0x00 */
    volatile uint32_t DR;   /* Offset 0x04 */
    volatile uint32_t BRR;  /* Offset 0x08 */
    volatile uint32_t CR1;  /* Offset 0x0C */
} UART_TypeDef;

#define UART1           ((UART_TypeDef *)UART1_BASE)

void uart1_init_115200_8N1(void) {
    /* 1. Bật xung nhịp cho UART1 và đọc nháp đảm bảo clock ổn định */
    RCC_APB2ENR |= (1UL << 4);
    (void)RCC_APB2ENR;

    /* 2. Tắt UART (UE = 0) trước khi cấu hình theo yêu cầu Datasheet */
    UART1->CR1 &= ~(1UL << 13);

    /* 3. Cấu hình Baudrate = 115200 với f_PCLK = 16 MHz -> BRR = 0x008B */
    const uint32_t f_pclk = 16000000UL;
    const uint32_t baud   = 115200UL;
    UART1->BRR = (f_pclk + (baud / 2UL)) / baud; /* = (8 << 4) | 11 = 0x8B */

    /* 4. Khung truyền 8-N-1 (M = 0, PCE = 0), bật RXNEIE (bit 5), TE (bit 3), RE (bit 2) */
    uint32_t cr1 = UART1->CR1;
    cr1 &= ~((1UL << 12) | (1UL << 10));
    cr1 |= (1UL << 5) | (1UL << 3) | (1UL << 2);
    UART1->CR1 = cr1;

    /* 5. Bật UART (UE = 1) sau cùng */
    UART1->CR1 |= (1UL << 13);
}

int uart1_send_byte(uint8_t data, uint32_t timeout) {
    while ((UART1->SR & (1UL << 7)) == 0U) { /* Chờ cờ TXE (bit 7) == 1 */
        if (timeout-- == 0U) {
            return -1; /* Lỗi timeout */
        }
    }
    UART1->DR = (uint32_t)data;
    return 0;
}
```

---

#### Bài 4.4 (Thực chiến đọc Datasheet 2): Cấu hình `TIM2` (16-bit Timer) tạo ngắt định kỳ `1 ms`

**Trích xuất Datasheet cung cấp cho ứng viên:**
* **Xung nhịp đầu vào Timer:** `f_TIM_CLK = 72 MHz` (giả sử Clock cho `TIM2` đã được bật sẵn).
* **Địa chỉ nền `TIM2`:** `0x40000000` (bộ đếm **16-bit**, nhưng các thanh ghi nằm cách nhau theo biên 32-bit):

| Thanh ghi | Offset | Mô tả các Bit & Công thức |
| :--- | :--- | :--- |
| `TIM_CR1` | `0x00` | **Bit 7 (`ARPE`, `rw`):** Auto-reload preload enable (`1` = `TIM_ARR` được đệm).<br>**Bit 4 (`DIR`, `rw`):** Direction (`0` = Đếm lên *Upcounter*, `1` = Đếm xuống).<br>**Bit 0 (`CEN`, `rw`):** Counter enable (`1` = Bắt đầu đếm). |
| `TIM_DIER` | `0x0C` | **Bit 0 (`UIE`, `rw`):** Update interrupt enable (`1` = Cho phép ngắt khi tràn). *(Chú ý nhảy offset từ `0x00` sang `0x0C`!)* |
| `TIM_SR` | `0x10` | **Bit 0 (`UIF`, `rc_w0`):** Update interrupt flag. Phần cứng lên `1` khi tràn; phần mềm xóa bằng cách **ghi `0`** (ghi `1` giữ nguyên không đổi). |
| `TIM_EGR` | `0x14` | **Bit 0 (`UG`, `w`):** Update generation (`1` = Nạp ngay `PSC` và `ARR` vào thanh ghi shadow và đặt lại bộ đếm; thao tác này cũng làm bật cờ `UIF`). |
| `TIM_CNT` | `0x24` | **Bit `[15:0]` (`CNT`, `rw`):** Giá trị đếm hiện tại (`0..65535`). *(Chú ý nhảy offset từ `0x14` sang `0x24`!)* |
| `TIM_PSC` | `0x28` | **Bit `[15:0]` (`PSC`, `rw`):** Hệ số chia tần (`0..65535`). Công thức: `f_CK_CNT = f_TIM_CLK / (PSC + 1)`. |
| `TIM_ARR` | `0x2C` | **Bit `[15:0]` (`ARR`, `rw`):** Giá trị tự nạp lại (`0..65535`). Chu kỳ tràn: `T_update = (ARR + 1) / f_CK_CNT`. |

* **Yêu cầu đề bài:**
  1. Khai báo `TIM_TypeDef` khớp chính xác từng địa chỉ offset của bảng trên.
  2. Viết hàm `void tim2_init_1ms_tick(void)` tạo ngắt định kỳ đúng **`1 ms` (`1 kHz`)** từ `72 MHz` và hàm ngắt `void TIM2_IRQHandler(void)` tăng biến `g_tick_ms`.
* **Điểm đánh giá / Bẫy:**
  * **Bẫy 1 (Tính sai kích thước mảng `RESERVED`):** Giữa `0x00` và `0x0C` thiếu `0x04, 0x08` → `RESERVED0[2]`. Giữa `0x14` và `0x24` thiếu `0x18, 0x1C, 0x20` → `RESERVED1[3]`.
  * **Bẫy 2 (Tràn thanh ghi 16-bit & Quên trừ `1`):** Nếu đặt `PSC = 0` và `ARR = 72000 - 1` thì `71999 > 65535` → **tràn thanh ghi 16-bit!** Cách chia chuẩn: `PSC = 72 - 1 = 71` (`f_CK_CNT = 1 MHz`) và `ARR = 1000 - 1 = 999` (`1000 us = 1 ms`).
  * **Bẫy 3 (Cờ `rc_w0` ngược hoàn toàn với `rc_w1`):** Để xóa `UIF` mà không làm mất các cờ khác trên `TIM_SR`, phải ghi `TIM2->SR = ~(1UL << 0);` (ghi `0` vào bit 0, ghi `1` vào tất cả các bit còn lại!).

```c
#define TIM2_BASE       (0x40000000UL)

typedef struct {
    volatile uint32_t CR1;          /* Offset 0x00 */
    uint32_t          RESERVED0[2]; /* Offset 0x04, 0x08 */
    volatile uint32_t DIER;         /* Offset 0x0C */
    volatile uint32_t SR;           /* Offset 0x10 */
    volatile uint32_t EGR;          /* Offset 0x14 */
    uint32_t          RESERVED1[3]; /* Offset 0x18, 0x1C, 0x20 */
    volatile uint32_t CNT;          /* Offset 0x24 */
    volatile uint32_t PSC;          /* Offset 0x28 */
    volatile uint32_t ARR;          /* Offset 0x2C */
} TIM_TypeDef;

#define TIM2            ((TIM_TypeDef *)TIM2_BASE)

volatile uint32_t g_tick_ms = 0U;

void tim2_init_1ms_tick(void) {
    /* 1. Dừng bộ đếm trước khi cấu hình */
    TIM2->CR1 &= ~(1UL << 0);

    /* 2. f_CK_CNT = 72 MHz / (71 + 1) = 1 MHz; T = (999 + 1) / 1 MHz = 1 ms */
    TIM2->PSC = 72UL - 1UL;
    TIM2->ARR = 1000UL - 1UL;

    /* 3. Kích hoạt UG nạp ngay PSC/ARR vào shadow register, sau đó xóa cờ UIF (rc_w0) */
    TIM2->EGR = (1UL << 0);
    TIM2->SR  = ~(1UL << 0);

    /* 4. Bật ngắt Update (UIE = 1) */
    TIM2->DIER |= (1UL << 0);

    /* 5. Đếm lên (DIR = 0), bật ARPE (bit 7) và bật bộ đếm CEN (bit 0) */
    uint32_t cr1 = TIM2->CR1;
    cr1 &= ~(1UL << 4);
    cr1 |= (1UL << 7) | (1UL << 0);
    TIM2->CR1 = cr1;
}

void TIM2_IRQHandler(void) {
    if ((TIM2->SR & (1UL << 0)) != 0U) {
        TIM2->SR = ~(1UL << 0); /* Xóa cờ UIF theo chuẩn rc_w0 (ghi 0 để xóa) */
        g_tick_ms++;
    }
}
```

---

### 5. Nhóm Thuật Toán Kiểu LeetCode Cho Embedded & Câu Đố Tư Duy Logic

#### 5.1. Các bài thuật toán kiểu LeetCode (Code 5–10 phút, tối ưu `O(1)` RAM)

##### Bài 5.1.1 (LeetCode #136 — *Single Number*): Tìm phần tử duy nhất xuất hiện 1 lần
* **Đề bài:** Cho mảng số nguyên không rỗng, mọi phần tử đều xuất hiện đúng 2 lần ngoại trừ duy nhất 1 phần tử xuất hiện 1 lần. Tìm phần tử đó trong `O(n)` thời gian và `O(1)` RAM.
* **Ý tưởng:** Dùng tính chất phép XOR: `a ^ a = 0`, `a ^ 0 = a`, phép XOR có tính giao hoán và kết hợp → hai số giống nhau tự triệt tiêu về `0`.

```c
int32_t find_single_number(const int32_t *nums, size_t len) {
    int32_t res = 0;
    for (size_t i = 0U; i < len; i++) {
        res ^= nums[i];
    }
    return res;
}
```

##### Bài 5.1.2 (LeetCode #268 — *Missing Number*): Tìm số bị thiếu trong dãy `0..n` không tràn số
* **Đề bài:** Cho mảng `nums` có `n` phần tử đôi một khác nhau lấy từ đoạn `[0, n]`. Tìm số duy nhất bị thiếu.
* **Điểm ăn điểm / Bẫy:** Nếu cộng tổng công thức `n * (n + 1) / 2` trên kiểu nguyên hẹp (như `uint16_t`) sẽ dễ bị **tràn số (*integer overflow*)**. Dùng XOR giữa toàn bộ chỉ số `0..n` và các phần tử mảng vừa `O(n)`, `O(1)` RAM, vừa **không bao giờ tràn số**.

```c
uint32_t find_missing_number(const uint32_t *nums, uint32_t n) {
    uint32_t xor_all = n;
    for (uint32_t i = 0U; i < n; i++) {
        xor_all ^= i ^ nums[i];
    }
    return xor_all;
}
```

##### Bài 5.1.3 (LeetCode #8 biến thể thực tế — `my_atoi`): Chuyển chuỗi AT-Command sang `int32_t` an toàn
* **Đề bài:** Viết hàm `bool my_atoi(const char *str, int32_t *out)` đọc chuỗi số nguyên (bỏ khoảng trắng đầu, hỗ trợ dấu `+`/`-`, trả về `false` nếu có ký tự rác hoặc bị tràn ngoài `[INT32_MIN, INT32_MAX]`).
* **Ứng dụng:** Parse dữ liệu văn bản từ module SIM 4G / GPS / BLE mà không dùng `atoi()` chuẩn (vì `atoi()` chuẩn không báo lỗi khi chuỗi sai hoặc tràn số!).

```c
bool my_atoi(const char *str, int32_t *out) {
    if (str == NULL || out == NULL) {
        return false;
    }
    while (*str == ' ' || *str == '\t') {
        str++;
    }
    bool is_neg = false;
    if (*str == '-' || *str == '+') {
        is_neg = (*str == '-');
        str++;
    }
    if (*str < '0' || *str > '9') {
        return false; /* Chuỗi không chứa chữ số nào */
    }

    uint32_t acc = 0U;
    uint32_t limit = is_neg ? 2147483648UL : 2147483647UL;

    while (*str >= '0' && *str <= '9') {
        uint32_t digit = (uint32_t)(*str - '0');
        if (acc > (limit - digit) / 10U) {
            return false; /* Tràn kiểu int32_t */
        }
        acc = acc * 10U + digit;
        str++;
    }
    if (*str != '\0') {
        return false; /* Có ký tự lạ ở đuôi */
    }

    *out = is_neg ? ((acc == 2147483648UL) ? INT32_MIN : -(int32_t)acc)
                  : (int32_t)acc;
    return true;
}
```

##### Bài 5.1.4 (LeetCode #20 — *Valid Parentheses*): Kiểm tra dấu ngoặc hợp lệ bằng Stack tĩnh
* **Đề bài:** Cho chuỗi chỉ gồm `'('`, `')'`, `'{'`, `'}'`, `'['`, `']'` (độ dài tối đa 64). Kiểm tra đóng mở ngoặc đúng thứ tự mà **không dùng `malloc`**.

```c
bool is_valid_brackets(const char *s) {
    if (s == NULL) {
        return false;
    }
    char stack[64];
    size_t top = 0U;

    for (; *s != '\0'; s++) {
        char c = *s;
        if (c == '(' || c == '{' || c == '[') {
            if (top >= sizeof(stack)) {
                return false; /* Tràn stack tĩnh */
            }
            stack[top++] = c;
        } else {
            if (top == 0U) {
                return false;
            }
            char open = stack[--top];
            if ((c == ')' && open != '(') ||
                (c == '}' && open != '{') ||
                (c == ']' && open != '[')) {
                return false;
            }
        }
    }
    return (top == 0U);
}
```

##### Bài 5.1.5 (LeetCode #141 — *Linked List Cycle*): Phát hiện vòng lặp vô hạn bằng 2 con trỏ Rùa & Thỏ
* **Đề bài:** Kiểm tra danh sách liên kết đơn quản lý Software Timer có bị nối vòng (*cycle*) hay không với **`O(1)` RAM**.

```c
typedef struct ListNode {
    int32_t val;
    struct ListNode *next;
} ListNode;

bool has_cycle(const ListNode *head) {
    const ListNode *slow = head;
    const ListNode *fast = head;
    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) {
            return true;
        }
    }
    return false;
}
```

##### Bài 5.1.6 (*Sliding Window*): Bộ lọc trung bình trượt (*Moving Average*) cho ADC cảm biến trong `O(1)`
* **Đề bài:** Tính giá trị trung bình của `WINDOW_SIZE = 8` mẫu ADC 12-bit gần nhất mỗi khi có mẫu mới, không được dùng vòng `for` cộng lại cả 8 phần tử mỗi lần gọi.
* **Ý tưởng:** Giữ biến tổng chạy `running_sum`: trừ đi mẫu cũ nhất vừa bị ghi đè trong Ring Buffer và cộng mẫu mới vào, sau đó dịch phải `>> 3` (chia 8 bằng phép dịch bit cực nhanh!).

```c
#define MA_SHIFT    (3U)
#define MA_SIZE     (1U << MA_SHIFT) /* 8 mẫu */

typedef struct {
    uint16_t buf[MA_SIZE];
    uint32_t sum;
    uint8_t  idx;
    uint8_t  count;
} moving_avg_t;

uint16_t moving_avg_update(moving_avg_t *f, uint16_t new_sample) {
    if (f->count < MA_SIZE) {
        f->buf[f->idx] = new_sample;
        f->sum += new_sample;
        f->count++;
        f->idx = (f->idx + 1U) & (MA_SIZE - 1U);
        return (uint16_t)(f->sum / f->count);
    }
    f->sum -= f->buf[f->idx];
    f->buf[f->idx] = new_sample;
    f->sum += new_sample;
    f->idx = (f->idx + 1U) & (MA_SIZE - 1U);
    return (uint16_t)(f->sum >> MA_SHIFT); /* Chia 8 bằng dịch bit */
}
```

---

#### 5.2. Các Câu Hỏi Tư Duy Logic (Brain-Teasers Hay Hỏi Khi Phỏng Vấn)

1. **Bài toán 8 viên bi và chiếc cân hai đĩa:**
   * *Đề bài:* Có 8 viên bi giống hệt nhau về hình dáng, trong đó có 1 viên nặng hơn 7 viên còn lại. Dùng cân thăng bằng hai đĩa **ít nhất bao nhiêu lần** để chắc chắn tìm được viên nặng hơn?
   * *Đáp án:* **2 lần** (nhiều ứng viên chia `4 - 4` mất 3 lần). Cách tối ưu là chia làm 3 nhóm **`3 - 3 - 2`**:
     * **Lần cân 1:** Đặt 3 viên lên đĩa trái, 3 viên lên đĩa phải.
     * Nếu **cân bằng** → viên nặng nằm trong 2 viên bên ngoài → cân lần 2 giữa 2 viên đó là ra.
     * Nếu **lệch** → lấy 3 viên ở bên đĩa nặng hơn đem chia `1 - 1 - 1`, cân 2 viên bất kỳ ở lần 2 là xác định được ngay.

2. **Bài toán 3 công tắc và 3 bóng đèn sợi đốt trong phòng kín:**
   * *Đề bài:* Ngoài hành lang có 3 công tắc điều khiển 3 bóng đèn sợi đốt trong một phòng kín không nhìn xuyên vào được. Từ trạng thái tắt hết, bạn chỉ được mở cửa bước vào phòng **đúng 1 lần**. Làm sao biết công tắc nào nối với bóng đèn nào?
   * *Đáp án:* Tận dụng **2 đại lượng vật lý (Ánh sáng + Nhiệt độ)**:
     * Bật **Công tắc 1** giữ trong 5 phút cho bóng nóng lên, sau đó **tắt Công tắc 1** và **bật Công tắc 2** rồi mở cửa bước vào ngay:
     * Bóng đang **sáng** → nối với **Công tắc 2**.
     * Bóng đang **tắt nhưng sờ thấy nóng** → nối với **Công tắc 1**.
     * Bóng đang **tắt và nguội lạnh** → nối với **Công tắc 3**.

3. **Bài toán 2 sợi dây cháy không đều đo đúng 45 phút:**
   * *Đề bài:* Có 2 sợi dây và 1 chiếc bật lửa. Biết mỗi sợi nếu đốt hết từ đầu này sang đầu kia mất đúng **60 phút**, nhưng tốc độ cháy dọc theo sợi dây **nhanh chậm không đều nhau** (nên không thể cắt đôi dây). Làm sao căn được đúng **45 phút**?
   * *Đáp án:*
     * Tại `t = 0`: Đốt đồng thời **cả 2 đầu của Sợi 1** và **1 đầu của Sợi 2**.
     * Khi Sợi 1 cháy hết hoàn toàn, chắc chắn đã trôi qua đúng **30 phút** (dù cháy không đều, hai ngọn lửa tiến vào nhau vẫn tiêu thụ hết sợi dây trong nửa thời gian). Lúc đó Sợi 2 cũng còn lại đúng 30 phút cháy nữa.
     * Ngay khoảnh khắc Sợi 1 vừa tắt (`t = 30`), châm lửa đốt nốt **đầu còn lại của Sợi 2** → Sợi 2 cháy từ hai đầu sẽ hết trong **15 phút** nữa (`30 + 15 = 45 phút`).

4. **Bài toán 4 người qua cầu ban đêm trong 17 phút:**
   * *Đề bài:* 4 người cần qua cầu hẹp trong đêm với **1 chiếc đèn pin duy nhất**. Mỗi lượt tối đa 2 người đi cùng nhau (đi theo tốc độ người chậm hơn) và phải có người cầm đèn quay lại nếu bên kia còn người. Thời gian qua cầu của 4 người lần lượt là **1 phút, 2 phút, 5 phút và 10 phút**. Làm sao tất cả qua cầu trong đúng **17 phút**?
   * *Đáp án:* *(Bẫy tham lam là cứ cho người `1 phút` cầm đèn dẫn từng người qua: `10 + 1 + 5 + 1 + 2 = 19 phút` — thất bại!)* Phải ghép 2 người chậm nhất (`5` và `10`) đi cùng một lượt:
     1. `1` và `2` cùng qua cầu → mất **2 phút**.
     2. `1` cầm đèn quay về → mất **1 phút** *(tổng: 3 phút)*.
     3. `5` và `10` cùng qua cầu → mất **10 phút** *(tổng: 13 phút)*.
     4. `2` (đang đợi sẵn bên kia) cầm đèn quay về → mất **2 phút** *(tổng: 15 phút)*.
     5. `1` và `2` cùng qua cầu lần cuối → mất **2 phút** *(tổng: **17 phút**)*.

---

## Phần 2: Gợi Ý Tổ Hợp Đề Coding 15–20 Phút Trong Phỏng Vấn

* **Đề số 1 (Thiên về Driver / MCU Bare-metal):**
  1. Khởi động Bitwise (3 phút): Bài **2.4** (`write_bitfield`).
  2. Con trỏ & Bộ nhớ (5 phút): Bài **1.2** (`my_memmove`).
  3. Đọc Datasheet thực chiến (10 phút): Bài **4.3** (`UART1` 115200 8-N-1) hoặc Bài **4.4** (`TIM2` 1 ms tick).
* **Đề số 2 (Thiên về Thuật toán C, Middleware & Tư duy Logic):**
  1. LeetCode Bitwise (3 phút): Bài **5.1.1** hoặc **5.1.2** (XOR tìm số thiếu).
  2. Chuỗi / Con trỏ thực tế (8 phút): Bài **5.1.3** (`my_atoi` chống tràn) hoặc Bài **3.2** (Lọc buffer 2 con trỏ).
  3. Hỏi miệng Logic cuối buổi (4 phút): Câu **Logic 1** (8 viên bi) hoặc **Logic 3** (2 sợi dây 45 phút).

---

## Phần 3: Ngân Hàng Câu Hỏi Kiến Thức & Kinh Nghiệm (Kèm Ý Chính Đáp Án)

### 3.1. Lập trình C
1. **`struct` là gì? Kích thước `struct` tính như thế nào? Padding trong `struct` là gì?**
   * `struct` gom nhóm nhiều biến khác kiểu dữ liệu vào các vùng nhớ liên tiếp riêng biệt.
   * Kích thước `sizeof(struct)` = tổng kích thước các trường + các byte **padding** do trình biên dịch chèn vào để căn chỉnh địa chỉ (*data alignment*) theo bội số của kiểu thành viên lớn nhất (hoặc word size của CPU), giúp CPU đọc bộ nhớ trong 1 chu kỳ bus và tránh lỗi *Unaligned Access*.
2. **`union` là gì? `struct` khác gì với `union`?**
   * Trong `union`, tất cả các thành viên **dùng chung một vùng nhớ bắt đầu từ cùng địa chỉ**, kích thước `sizeof(union)` bằng kích thước thành viên lớn nhất (cộng alignment). Tại một thời điểm chỉ một thành viên mang giá trị độc lập hoặc dùng để chuyển đổi góc nhìn dữ liệu (ví dụ `uint8_t raw[4]` ↔ `uint32_t word`).
3. **Con trỏ là gì & các tình huống thử thách code con trỏ:**
   * **Con trỏ trong tham số hàm:** Cho phép hàm thay đổi dữ liệu gốc bên ngoài hoặc truyền `struct`/mảng lớn không tốn chi phí copy lên Stack. Muốn thay đổi chính địa chỉ con trỏ truyền vào (như cấp phát bộ nhớ) phải dùng **con trỏ cấp 2 (`T **`)**.
   * **Trả về con trỏ trỏ tới biến `local` trong hàm:** Gây **Undefined Behavior (*Dangling Pointer*)** vì biến local nằm trên Stack sẽ bị thu hồi/ghi đè sau khi hàm kết thúc. Khắc phục bằng biến `static`, truyền buffer từ ngoài vào, hoặc cấp phát động.
   * **Truy cập vùng nhớ địa chỉ HEX:** Ép kiểu `*(volatile uint32_t *)0x40020000UL`. Cần `volatile` để trình biên dịch không tối ưu bỏ qua lệnh đọc/ghi phần cứng.
   * **Ép kiểu con trỏ truy cập bộ nhớ:** Phụ thuộc vào **Endianness** (Little-Endian vs Big-Endian) và **Alignment** của kiến trúc MCU.
   * **Con trỏ hàm (`Function Pointer`):** Lưu địa chỉ hàm trong vùng `.text`, dùng làm **Callback** (ngắt/sự kiện bất đồng bộ), **State Machine**, bảng điều phối lệnh (**Jump Table**), hoặc nhảy từ Bootloader sang Application.
4. **Từ khóa `volatile` để làm gì?**
   * Báo cho trình biên dịch biết giá trị biến có thể thay đổi bất cứ lúc nào từ bên ngoài luồng code hiện tại (thanh ghi phần cứng, biến dùng chung với ISR, biến chia sẻ giữa nhiều RTOS thread/DMA), buộc CPU luôn đọc/ghi trực tiếp từ bộ nhớ thật thay vì cache trong thanh ghi.
5. **Từ khóa `static` để làm gì?**
   * **Với biến trong hàm (`local static`):** Cấp phát ở `.data`/`.bss` thay vì Stack, giữ nguyên giá trị giữa các lần gọi hàm nhưng phạm vi truy cập chỉ trong hàm đó.
   * **Với biến toàn cục hoặc hàm (`file scope static`):** Giới hạn phạm vi liên kết nội bộ (*internal linkage*) chỉ bên trong file `.c` hiện tại, ẩn đi với các file `.c` khác (đóng gói module, tránh đụng độ tên khi Link).
6. **Memory Layout của một chương trình C:**
   * **`.text` (Code/Flash):** Mã máy thực thi và hằng số `const` (`.rodata`).
   * **`.data` (RAM, nạp giá trị đầu từ Flash lúc khởi động):** Biến toàn cục / `static` có khởi tạo khác `0`.
   * **`.bss` (RAM, xóa về `0` lúc startup):** Biến toàn cục / `static` chưa khởi tạo hoặc khởi tạo bằng `0`.
   * **Heap (RAM, tăng lên địa chỉ cao):** Cấp phát động (`malloc`, `calloc`, `free`).
   * **Stack (RAM, thường phát triển xuống địa chỉ thấp):** Biến cục bộ, tham số hàm, địa chỉ trả về (*return address*), ngữ cảnh thanh ghi.
7. **Quy trình 4 bước Build chương trình C & bước thêm thư viện `libabc`:**
   * **Bước 1 — Preprocessing (Tiền xử lý):** Xử lý `#include`, `#define`, `#ifdef` → tạo file `.i`.
   * **Bước 2 — Compilation (Biên dịch):** Dịch C sang hợp ngữ Assembly theo kiến trúc đích → tạo file `.s`.
   * **Bước 3 — Assembly:** Dịch Assembly sang mã máy nhị phân từng module → tạo Object file (`.o` / `.obj`).
   * **Bước 4 — Linking (Liên kết):** Gom các file `.o` và **liên kết thư viện ngoài như `libabc` (`-labc`)**, phân giải địa chỉ hàm/biến theo Linker Script → tạo file thực thi/nạp (`.elf`, `.bin`, `.hex`). *(Vậy add `libabc` nằm ở bước **Linking**, trong khi `#include "abc.h"` nằm ở bước **Preprocessing**).*

---

### 3.2. Embedded MCU & RTOS
1. **I2C và SPI gồm bao nhiêu dây giao tiếp?**
   * **I2C:** 2 dây (`SDA` — dữ liệu hai chiều, `SCL` — xung nhịp; cấu trúc *open-drain* cần điện trở kéo lên *pull-up*).
   * **SPI:** Tiêu chuẩn 4 dây (`MOSI`, `MISO`, `SCLK`, và `CS`/`SS` cho mỗi Slave).
2. **Số địa chỉ tối đa trong mạng I2C:**
   * Chuẩn **7-bit address:** Lý thuyết `2^7 = 128` địa chỉ (`0x00`–`0x7F`), trừ đi **16 địa chỉ đặc biệt dự trữ** (`0x00`–`0x07` và `0x78`–`0x7F`), còn tối đa **112 thiết bị** khả dụng (ngoài ra thực tế còn bị giới hạn bởi điện dung đường dây bus tối đa ~400 pF). Chuẩn mở rộng **10-bit address** hỗ trợ tới **1024 địa chỉ**.
3. **Khác biệt chính giữa I2C và SPI:**
   * **Chế độ truyền:** I2C là bán song công (*Half-duplex*), SPI là song công toàn phần (*Full-duplex*).
   * **Tốc độ:** SPI nhanh hơn nhiều (vài chục MHz), I2C chậm hơn (Standard 100 kbps, Fast 400 kbps, Fast+ 1 Mbps, High-speed 3.4 Mbps).
   * **Cơ chế chọn Slave & xác nhận:** I2C định danh bằng địa chỉ phần mềm trên khung truyền và có bit **ACK/NACK** xác nhận mỗi byte; SPI chọn Slave bằng chân cứng `CS` riêng và không có ACK phần cứng mặc định.
   * **Đa Master:** I2C hỗ trợ *Multi-master* có phân xử xung đột bus (*bus arbitration*); SPI thường dùng 1 Master.
4. **Khác biệt giữa UART và I2C:**
   * **Đồng bộ xung nhịp:** UART là **bất đồng bộ (*Asynchronous*)** không có dây Clock chung (2 đầu phải thống nhất trước Baudrate, dùng bit Start/Stop); I2C là **đồng bộ (*Synchronous*)** theo xung `SCL` do Master cấp.
   * **Mô hình kết nối:** UART là kết nối điểm-nối-điểm **1-1** (`TX` chéo sang `RX`, *Full-duplex*); I2C là mạng **Multi-drop bus** nhiều thiết bị chung 2 dây (*Half-duplex*).
5. **Hàm `blocking` và `non-blocking`:**
   * **Blocking (Polling):** Giữ chặt CPU trong vòng lặp chờ đến khi ngoại vi xử lý xong hoặc hết timeout mới trả về → dễ viết nhưng lãng phí CPU, gây trễ các tác vụ khác.
   * **Non-blocking (Interrupt / DMA):** Chỉ kích hoạt truyền/nhận rồi trả quyền điều khiển ngay cho CPU làm việc khác; khi hoàn tất, phần cứng sinh ngắt (ISR) hoặc DMA gọi **Callback** / bắn cờ sự kiện.
6. **RTOS & Các cách trao đổi dữ liệu giữa 2 Thread trong RTOS:**
   * **Message Queue:** An toàn nhất để truyền bản tin/dữ liệu (copy theo giá trị hoặc truyền con trỏ vùng nhớ cố định) giữa các thread hoặc từ ISR vào thread.
   * **Stream Buffer / Message Buffer / Ring Buffer** kết hợp Semaphore.
   * **Shared Memory (Biến toàn cục dùng chung) được bảo vệ bởi Mutex** (tránh *Race Condition* và có *Priority Inheritance* chống đảo ngược độ ưu tiên).
   * *(Đồng bộ tín hiệu không mang dữ liệu lớn: Binary/Counting Semaphore, Event Groups, Task Notification).*

---

### 3.3. Kinh Nghiệm C, Ring Buffer & FOTA
1. **Ứng dụng và lưu ý khi sử dụng Ring Buffer (Circular Buffer):**
   * **Ứng dụng:** Đệm dữ liệu bất đồng bộ tốc độ cao giữa **Ngắt nhận/truyền (UART/USB/CAN ISR)** và vòng lặp xử lý chính hoặc RTOS Task (mô hình *Producer–Consumer* FIFO kích thước cố định, không cấp phát động).
   * **Các lưu ý sống còn:**
     * Phân biệt rõ trạng thái **Full** và **Empty** khi `head == tail` (chừa trống 1 ô hoặc dùng kích thước `2^N` với chỉ số không dấu).
     * Khai báo `volatile` cho chỉ số `head` và `tail`.
     * Tránh **Race Condition**: Trong `push`, phải **ghi byte vào mảng trước khi cập nhật `head`**; không dùng chung biến đếm `count++`/`count--` giữa ISR và Main nếu không khóa ngắt (vì phép tăng/giảm biến không nguyên tử).
     * Xử lý tràn đệm (*Buffer Overflow*): quyết định rõ chính sách bỏ byte mới đến hay ghi đè byte cũ nhất và bật cờ báo lỗi.
2. **FOTA (Firmware Over-The-Air) — Các câu hỏi xoáy sâu:**
   * **Kiến trúc chuẩn (Dual-Bank / A-B Partition + Custom Bootloader):** Flash chia thành `Bootloader`, `Slot A`, `Slot B` (hoặc `Active App` + `Download Staging Slot` trên Flash trong/ngoài) và vùng `Metadata/Boot Flag`.
   * **Nếu update firmware thất bại thì sao? Làm sao đảm bảo lỗi thì hệ thống vẫn chạy bình thường?**
     * Không bao giờ xóa/ghi đè trực tiếp lên phân vùng Firmware đang chạy! Bản mới được tải vào phân vùng phụ (`Slot B`).
     * Chỉ khi tải đủ dung lượng và kiểm tra **CRC32 / SHA-256** khớp hoàn toàn mới đánh cờ `PENDING_TEST`.
     * Khi reboot, Bootloader bật **Hardware Watchdog** và nhảy thử vào Firmware mới (giới hạn `retry_count`, ví dụ 3 lần). Firmware mới khởi tạo thành công phải chủ động ghi cờ `CONFIRMED_VALID` (Self-test/Health-check pass). Nếu Firmware mới bị treo/crash làm Watchdog reset quá số lần cho phép hoặc mất điện giữa chừng khi đang tải/swap, Bootloader tự động **Rollback** về bản cũ ở `Slot A`.
   * **Update Bootloader bằng cách nào?**
     * Thông thường giữ **First-stage Bootloader (Immutable Root Boot)** thật nhỏ, tối giản và khóa ghi (*Write-protect*) cố định ở đầu Flash để không bao giờ bị "brick"; nó có thể xác thực và cập nhật **Second-stage Bootloader**, hoặc dùng một ứng dụng phụ (*RAM/App Updater*) nạp bản Bootloader mới vào vùng tạm, kiểm tra chữ ký + CRC rồi copy nguyên tử kèm backup sector.
   * **Các lỗi thường gặp khi update firmware:**
     * Mất nguồn đột ngột hoặc rớt kết nối mạng khi đang xóa/ghi Flash.
     * Hỏng dữ liệu trên đường truyền, ghi lệch địa chỉ (*Flash alignment* — phải ghi theo bội 4/8/16 bytes tùy MCU) hoặc quên xóa sector trước khi ghi.
     * Quên tắt ngắt / quên dời bảng Vector ngắt (`SCB->VTOR`) trước khi nhảy từ Bootloader sang App, hoặc Watchdog reset ngay trong lúc xóa sector Flash tốn nhiều thời gian (quên feed Watchdog).
     * Nhầm phiên bản phần cứng (*HW revision mismatch*) hoặc tràn kích thước phân vùng Flash.
   * **Làm thế nào tăng tính bảo mật cho FOTA từ xa?**
     * **Đường truyền:** Dùng giao thức mã hóa **TLS / MQTTS / HTTPS** có xác thực hai chiều (*Mutual Authentication*).
     * **Xác thực nguồn gốc & toàn vẹn (Chống firmware giả mạo):** Ký số bản firmware ở Server bằng khóa bí mật (**ECDSA** hoặc **RSA** trên mã băm **SHA-256**); Bootloader giữ Public Key trong vùng nhớ chống ghi để xác thực chữ ký trước khi cho phép chạy (**Secure Boot**).
     * **Bảo mật nội dung file `.bin` (Chống dịch ngược):** Mã hóa ảnh firmware bằng **AES-128/256** (giải mã trên MCU khi nạp).
     * **Chống hạ cấp (*Anti-rollback*):** Lưu số `security_version` đơn điệu tăng để chặn kẻ tấn công nạp lại bản firmware cũ có lỗ hổng bảo mật.

---

### 3.4. Bổ Sung 10 Câu Hỏi Phỏng Vấn Chuyên Sâu (Ngắt, DMA, Watchdog, Stack, Con trỏ `const`, HardFault)

1. **Điều gì xảy ra bên dưới phần cứng khi có Ngắt (Interrupt)? Tại sao không được gọi `malloc()`, `printf()`, hay `delay()` trong ISR?**
   * **Phần cứng:** Hoàn thành lệnh máy hiện tại → tự động đẩy ngữ cảnh thanh ghi (`R0–R3`, `R12`, `LR`, `PC`, `xPSR` trên ARM Cortex-M) lên Stack → tra địa chỉ hàm ISR trong **Vector Table** → nhảy vào thực thi ISR → khi gặp `BX LR` (`EXC_RETURN`) thì khôi phục ngữ cảnh từ Stack và quay về chỗ cũ.
   * **Cấm trong ISR:** `delay()`/`blocking` làm tăng *Interrupt Latency* chặn các ngắt khác; `malloc()`/`printf()` thường **không reentrant** (dùng khóa hoặc cấu trúc toàn cục nội bộ — nếu hàm chính đang chạy dở `malloc()` mà bị ngắt nhảy vào gọi tiếp `malloc()` sẽ làm hỏng Heap hoặc gây Deadlock!).

2. **Phân biệt *Preemption Priority* và *Sub-priority* trong bộ điều khiển ngắt (NVIC):**
   * **Preemption Priority:** Quyết định quyền **ngắt lồng nhau (*Nested Interrupt*)** — ngắt có Preemption Priority cao hơn (số nhỏ hơn trên ARM) được phép chen ngang ngắt đang chạy.
   * **Sub-priority:** Chỉ dùng để phân xử xem ngắt nào được phục vụ trước khi **2 ngắt có cùng Preemption Priority xảy ra đồng thời**; nó **không** thể chen ngang một ngắt cùng Preemption Priority đang chạy dở.

3. **DMA (*Direct Memory Access*) là gì? Chuyện gì xảy ra nếu truyền địa chỉ biến `local` vào hàm `uart_send_dma()` bất đồng bộ?**
   * **DMA:** Bộ điều khiển phần cứng tự vận chuyển dữ liệu trực tiếp giữa Ngoại vi ↔ RAM (hoặc RAM ↔ RAM) mà không cần CPU can thiệp từng byte, chỉ sinh ngắt báo khi truyền xong nửa gói hoặc cả gói.
   * **Bẫy biến `local`:** `uart_send_dma(local_buf, len)` trả về ngay lập tức trong khi DMA vẫn đang đọc dần từ địa chỉ của `local_buf`. Khi hàm thoát, vùng Stack đó bị hàm khác ghi đè → **DMA gửi đi dữ liệu rác!** Buffer cho DMA bắt buộc phải là biến toàn cục, `static`, hoặc vùng nhớ sống đủ lâu đến khi có callback hoàn tất *(và trên MCU có D-Cache như Cortex-M7 phải `Clean/Invalidate Cache` hoặc đặt ở vùng non-cacheable)*.

4. **Watchdog Timer hoạt động thế nào? Có nên đặt lệnh `feed_watchdog()` trong ngắt Timer định kỳ không?**
   * **Cơ chế:** Bộ đếm độc lập (thường chạy bằng xung nội LSI riêng); nếu phần mềm không "cho ăn" (*reload/kick*) trước khi đếm hết thời gian quy định, Watchdog sẽ ép reset toàn bộ MCU để cứu hệ thống khỏi treo cứng.
   * **Tuyệt đối KHÔNG đặt trong ngắt Timer:** Vì khi vòng lặp `main` hoặc các RTOS Task đã bị treo cứng (*deadlock* / lặp vô tận), ngắt phần cứng Timer vẫn tiếp tục nổ đều đặn và tự động *feed watchdog* → hệ thống chết lâm sàng nhưng không bao giờ được reset! Cách chuẩn là chỉ feed ở cuối vòng lặp chính hoặc qua một *Supervisor Task* kiểm tra cờ *heartbeat* của tất cả các Task quan trọng.

5. **Làm thế nào phát hiện và đo lường Tràn Stack (*Stack Overflow*) trên MCU không có MMU?**
   * **Dấu hiệu:** MCU nhảy vào `HardFault_Handler`, hoặc các biến toàn cục ở `.bss`/`.data` nằm sát ranh giới dưới của vùng Stack đột nhiên bị đổi giá trị vô lý.
   * **Cách kiểm soát & đo lường:**
     * **Stack Painting / Watermarking:** Lúc khởi động, lấp đầy toàn bộ vùng RAM của Stack bằng một mẫu cố định (ví dụ `0xDEADBEEF` hoặc `0xA5A5A5A5`). Sau khi chạy tải nặng nhất, kiểm tra từ đáy Stack lên xem còn bao nhiêu byte giữ nguyên giá trị mẫu để biết mức đỉnh tiêu thụ (*High-water mark*).
     * Bật cơ chế kiểm tra tràn Stack của RTOS (`configCHECK_FOR_STACK_OVERFLOW` trong FreeRTOS), đặt **MPU (Memory Protection Unit)** chặn vùng bảo vệ cuối Stack, hoặc xếp đặt vùng Stack nằm ngay ở đầu địa chỉ RAM thấp nhất trong Linker Script để nếu tràn xuống dưới địa chỉ nền RAM sẽ kích hoạt BusFault/HardFault ngay lập tức thay vì âm thầm ghi đè `.bss`/`.data`!

6. **Phân biệt `#define` Macro và `static inline` function — Bẫy *Side-Effect* kinh điển:**
   * Xét `#define SQR(x) (x * x)` và `#define MAX(a, b) ((a) > (b) ? (a) : (b))`:
     * Gọi `SQR(a + 1)` bung thành `(a + 1 * a + 1)` → sai thứ tự ưu tiên toán tử (phải bọc `((x) * (x))`).
     * Ngay cả khi bọc ngoặc kỹ, gọi `MAX(i++, j)` sẽ bung thành `((i++) > (j) ? (i++) : (j))` → biến `i` bị **tăng 2 lần** (*double evaluation side-effect*)!
   * **`static inline` function:** Có kiểm tra kiểu dữ liệu (*type-checking*) lúc biên dịch, chỉ tính giá trị đối số đúng **1 lần**, dễ đặt breakpoint debug, mà trình biên dịch vẫn tối ưu chèn mã trực tiếp không tốn chi phí gọi hàm.

7. **Phân biệt 3 cách kết hợp `const` với Con trỏ (và vị trí lưu trong bộ nhớ):**
   * `const uint8_t *p` (hoặc `uint8_t const *p`): *Pointer to constant data* — con trỏ `p` trỏ đi chỗ khác được, nhưng **không được sửa nội dung `*p`** qua nó.
   * `uint8_t * const p`: *Constant pointer* — địa chỉ lưu trong `p` **cố định không đổi được**, nhưng **sửa được nội dung `*p`**.
   * `const uint8_t * const p`: Cả địa chỉ con trỏ `p` lẫn dữ liệu `*p` đều không được sửa (nếu khai báo toàn cục, cả bảng dữ liệu lẫn biến con trỏ đều có thể đặt gọn trong vùng **Flash `.rodata`**, tốn `0 byte` RAM!).

8. **Phép tăng `counter++` trong C có phải là thao tác nguyên tử (*Atomic*) không? Bảo vệ *Critical Section* thế nào?**
   * **Không nguyên tử!** Ở mức mã máy RISC (như ARM), `counter++` trên biến trong RAM luôn gồm **3 lệnh tách rời**: `LDR` (đọc từ RAM vào thanh ghi) → `ADD` (cộng 1) → `STR` (ghi trả về RAM). Nếu một ngắt (hoặc Task ưu tiên cao hơn) xen vào đúng giữa `LDR` và `STR` và cũng sửa `counter`, kết quả sẽ bị mất lần đếm (*Race Condition*).
   * **Cách bảo vệ:** Giữa Main và ISR thì tạm tắt ngắt trong vài chu kỳ lệnh (`__disable_irq()` / lưu và khôi phục `PRIMASK`) hoặc dùng lệnh phần cứng nguyên tử (`LDREX`/`STREX` — `<stdatomic.h>`); giữa 2 RTOS Task thì dùng Mutex hoặc `taskENTER_CRITICAL()`.

9. **Tại sao các hệ thống nhúng chạy dài hạn (Automotive / MISRA-C / Medical) hạn chế hoặc cấm `malloc`/`free`?**
   * **Phân mảnh bộ nhớ ngoài (*Heap Fragmentation*):** Sau hàng nghìn lần cấp phát/giải phóng các khối kích thước khác nhau, vùng trống trên Heap bị băm vụn thành nhiều mảnh nhỏ rời rạc → dù tổng RAM trống còn nhiều nhưng vẫn trả về `NULL` khi xin một khối liên tiếp vừa phải, làm hệ thống đột ngột lỗi sau vài tuần chạy liên tục.
   * Ngoài ra thời gian thực thi của `malloc`/`free` **không tất định (*non-deterministic*)**, vi phạm ràng buộc thời gian thực cứng (*Hard Real-Time*). Giải pháp chuẩn là cấp phát tĩnh hoặc dùng **Fixed-size Block Memory Pool** (`O(1)` và không bao giờ phân mảnh ngoài).

10. **Nguyên nhân phổ biến gây *HardFault* trên ARM Cortex-M và cách tìm dòng code gây lỗi:**
    * **Nguyên nhân hay gặp:** Dereference con trỏ `NULL` hoặc con trỏ rác ngoài dải địa chỉ hợp lệ; ghi vào vùng nhớ chỉ đọc (Flash); tràn Stack làm hỏng địa chỉ trả về `LR`/`PC`; truy cập lệch địa chỉ (*Unaligned Access* với lệnh `LDRD`/`LDM` hoặc trên Cortex-M0); gọi con trỏ hàm có bit `0` bằng `0` (trên Cortex-M bắt buộc chạy tập lệnh Thumb nên địa chỉ hàm phải có `LSB = 1`); chia cho `0` (khi bật `DIV_0_TRP`).
    * **Cách debug:** Đọc thanh ghi trạng thái lỗi `SCB->CFSR` (`UFSR`, `BFSR`, `MMFSR`), `SCB->HFSR`, và địa chỉ gây lỗi tại `SCB->BFAR` / `SCB->MMFAR`; đồng thời kiểm tra `MSP`/`PSP` dựa vào `LR` (`EXC_RETURN`) để lấy khung 8 thanh ghi phần cứng vừa đẩy lên Stack — giá trị **`PC` lưu trên Stack Frame** chính là địa chỉ lệnh vừa gây ra *HardFault* (tra trong file `.map` hoặc `addr2line` / Disassembly là ra ngay dòng code C).

---

## Phụ Lục: Câu Hỏi Phỏng Vấn Embedded Từ Bài Viết VOZ (`page-4`, Post `#73`)

Nguồn: `[Tổng hợp] Kể về những bài coding challenge khi phỏng vấn IT` (thành viên `papuros` — thời gian làm bài 1 giờ):
1. Các câu hỏi lý thuyết & thực hành C: `bitwise operator`, `function pointer`, v.v.
2. Thiết kế một danh sách liên kết (`linked-list`) kèm hàm thêm và xóa phần tử.
3. Viết hàm vẽ hình kim cương bằng dấu `*` theo kích thước lẻ `n` (ví dụ `n = 1`, `n = 3`).
