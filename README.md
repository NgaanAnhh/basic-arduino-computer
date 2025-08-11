# Máy Tính Arduino Với Màn Hình LCD

## Giới thiệu
Dự án **Tạo máy tính Arduino với màn hình LCD** sử dụng **Arduino Uno R3**, **LCD 16x2** và **bàn phím ma trận 4x4** để thực hiện các phép toán cơ bản: cộng, trừ, nhân, chia. Hỗ trợ số âm, số thập phân và xử lý lỗi (ví dụ chia cho 0).

## Mục tiêu
- Thiết kế phần cứng và lập trình để vận hành máy tính cầm tay đơn giản.
- Học và áp dụng giao tiếp LCD, đọc bàn phím ma trận, xử lý phép toán trên Arduino.
- Tạo sản phẩm có thể mở rộng trong tương lai.

## Linh kiện
- Arduino Uno R3  
- Màn hình LCD 16x2  
- Bàn phím ma trận 4x4  
- Biến trở 10kΩ (điều chỉnh độ tương phản LCD)  
- Breadboard, dây jumper (~25 dây)  
- Cáp USB, pin 9V (tuỳ chọn)

## Sơ đồ kết nối

### 1) Kết nối màn hình LCD với Arduino Uno
| LCD | Arduino Uno | Ghi chú |
|---|---:|---|
| VSS | GND | |
| VDD | 5V | |
| V0 | **(giữa biến trở 10K)** | Điều chỉnh độ tương phản |
| RS | D2 | |
| RW | GND | |
| E | D3 | |
| D4 | D4 | |
| D5 | D5 | |
| D6 | D6 | |
| D7 | D7 | |
| BLA | 5V | Backlight + |
| BLK | GND | Backlight - |

### 2) **Kết nối biến trở 10K với Arduino Uno**  
| Chân biến trở 10K | Arduino Uno | Chú thích |
|---|---:|---|
| Chân 1 | 5V | Nối chân 1 của biến trở với 5V để cấp điện cho biến trở |
| Chân 2 (giữa) | V0 của LCD | Nối chân giữa của biến trở với V0 (điều chỉnh độ tương phản LCD) |
| Chân 3 | GND | Nối chân 3 của biến trở với GND |

> Lưu ý: xoay biến trở để điều chỉnh độ tương phản (khi màn hình trống/khó đọc thì chỉnh).

### 3) Kết nối bàn phím ma trận 4x4 với Arduino Uno
| Bàn phím 4x4 | Arduino Uno | Ghi chú |
|---|---:|---|
| Pin 1 | D11 | Cột/Hàng tuỳ cấu hình keymap |
| Pin 2 | D10 | |
| Pin 3 | D9 | |
| Pin 4 | D8 | |
| Pin 5 | A4 | |
| Pin 6 | A3 | |
| Pin 7 | A2 | |
| Pin 8 | A1 | |

> (Trong mã mẫu: `rowPins = {A1, A2, A3, A4}; colPins = {8,9,10,11};`)

## Nguyên lý hoạt động (tóm tắt)
- Người dùng nhập số/toán tử bằng bàn phím 4x4.
- Arduino đọc phím (thư viện Keypad), xử lý biểu thức (ưu tiên * / trước + -), hiển thị lên LCD (LiquidCrystal).
- Phím `*` dùng để thêm dấu thập phân/nhấn 2 lần để xóa.
- Phím `#` là phím “=”.
- Xử lý lỗi (chia cho 0 → hiển thị "Math Error").

## Hướng dẫn cài đặt
1. **Cài đặt Arduino IDE** từ [trang chính thức](https://www.arduino.cc/en/software).
2. **Thêm thư viện:**
   - LCD: `LiquidCrystal` hoặc `LiquidCrystal_I2C`.
   - Bàn phím: `Keypad`.
   - Cài qua **Sketch → Include Library → Manage Libraries**.
3. **Nạp chương trình:**
   - Mở file `BareMinimum.ino` trong Arduino IDE.
   - Chọn đúng **Board** (Arduino Uno) và **Port**.
   - Nhấn **Upload** để nạp chương trình vào Arduino.
  
## Thực nghiệm & Kết quả
- Đã kiểm thử: `25 + 2 = 27`, `3 / 2 = 1.5`, `3.14 * 2 = 6.28`, `10 / 0 = Math Error` — hoạt động đúng theo mong đợi.

