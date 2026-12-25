# Arduino Sumo Robot (V3 - Heavyweight 2kg)

Robot Sumo tự hành điều khiển bằng Arduino Uno R3, tối ưu cho lối đánh ép lực (high-torque) với động cơ giảm tốc GA25 160 RPM, thân xe nặng ~2 kg và thuật toán né biên ưu tiên tuyệt đối để chống tự rơi khỏi đài.

![Ảnh tổng thể robot](media/robot_front.jpg)

## 1. Cấu hình phần cứng (BOM)
- **Vi điều khiển:** Arduino Uno R3
- **Động cơ:** GA25 DC Geared Motor – 160 RPM (mô-men xoắn cao)
- **Mạch điều khiển động cơ:** IBT-2 (BTS7960 43A) *(cập nhật lại nếu bạn đang lắp driver khác)*
- **Cảm biến phát hiện đối thủ:** Siêu âm HC-SR04 (gắn lùi vào trong mũi xe để tránh vùng mù cự ly gần dưới 2 cm)
- **Cảm biến dò vạch:** 2x cảm biến hồng ngoại IR (Active-HIGH: sân đen = `LOW`, vạch trắng = `HIGH`)
- **Nút nhấn & Hiển thị:** 1x nút nhấn Start (`INPUT_PULLUP`), LED onboard chân `13`
- **Khối lượng tổng thể:** ~2 kg
- **Nguồn cấp & Bánh xe:** *(Điền thông số pin LiPo và đường kính bánh xe thực tế của bạn vào đây)*

## 2. Sơ đồ chân kết nối (Pinout)

| Linh kiện | Chân module | Chân Arduino Uno | Ghi chú |
| :--- | :--- | :--- | :--- |
| Motor Trái - Tiến | `L_FWD` | `D5` | PWM |
| Motor Trái - Lùi | `L_BWD` | `D6` | PWM |
| Motor Phải - Tiến | `R_FWD` | `D11` | PWM |
| Motor Phải - Lùi | `R_BWD` | `D10` | PWM |
| Siêu âm HC-SR04 | `TRIG` / `ECHO` | `D7` / `D8` | Tầm quét tối đa `60 cm` |
| Dò line Trái | `OUT` | `A5` | Active-HIGH |
| Dò line Phải | `OUT` | `A0` | Active-HIGH |
| Nút bắt đầu | `BTN_START` | `D2` | Kéo trở nội `INPUT_PULLUP` |
| LED báo trạng thái | `LED_BOARD` | `D13` | Nháy đếm ngược 5 giây |

### Sơ đồ khối kết nối

```mermaid
flowchart LR
  subgraph MCU["Arduino Uno R3"]
    D5["D5 (PWM)"]
    D6["D6 (PWM)"]
    D11["D11 (PWM)"]
    D10["D10 (PWM)"]
    D7["D7 (TRIG)"]
    D8["D8 (ECHO)"]
    A5["A5"]
    A0["A0"]
    D2["D2 (INPUT_PULLUP)"]
    D13["D13 (LED)"]
  end

  ML["Driver Motor Trái (L_FWD / L_BWD)"]
  MR["Driver Motor Phải (R_FWD / R_BWD)"]
  US["HC-SR04 (Max 60 cm)"]
  LL["IR Line Trái (Active-HIGH)"]
  LR["IR Line Phải (Active-HIGH)"]
  BTN["Nút nhấn Start"]
  LED["LED trạng thái"]

  D5 --> ML
  D6 --> ML
  D11 --> MR
  D10 --> MR
  D7 --> US
  US --> D8
  LL --> A5
  LR --> A0
  BTN --> D2
  D13 --> LED
```

## 3. Thuật toán chiến đấu (State Machine V3)
Chương trình chạy không chặn (`non-blocking`) bằng `millis()` trong pha chiến đấu, gồm 3 trạng thái:
1. **`WAIT`:** Dừng toàn bộ động cơ, chờ nhấn nút tại chân `D2`.
2. **`COUNTDOWN`:** Nháy LED `D13` 10 nhịp (tổng 5 giây) trước khi xuất phát theo luật thi đấu.
3. **`COMBAT`:** Xử lý theo thứ tự ưu tiên **Né vạch trắng (Số 1) → Tấn công mục tiêu (Số 2) → Xoay tìm địch (Số 3)**.

### Các cơ chế tối ưu thực chiến
- **Tách riêng 2 kịch bản né vạch:**
  - *Chạm vạch khi đang húc địch:* Áp dụng lực hãm lớn do quán tính xe 2 kg (`ATTACK_EVADE_BWD_TIME = 500 ms`, xoay `400 ms` ở tốc độ `220`).
  - *Chạm vạch khi đang xoay tìm:* Chỉ lùi nhẹ và bẻ lái vừa đủ (`SEARCH_EVADE_BWD_TIME = 300 ms`, xoay `300 ms`).
- **Xóa trí nhớ mục tiêu (`lastSeenEnemyTime = 0`):** Hủy ngay trạng thái khóa mục tiêu ngay khi chạm vạch để xe không tiếp tục lao theo đối thủ ra ngoài biên.
- **Khóa mục tiêu chống mất dấu (`TARGET_LOCK_TIME = 400 ms`):** Duy trì lực ủi max ga (`255`) thêm 400 ms nếu sóng siêu âm bị nhiễu hoặc mất phản xạ lúc va chạm giáp lá cà.
- **Khiên chống lặp vạch (`EVADE_COOLDOWN = 400 ms`):** Tạm bỏ qua tín hiệu biên sau khi hoàn tất né vạch để tránh kẹt vòng lặp lùi – xoay liên tục trên vạch trắng.

## 4. Demo thực tế
![Test hoạt động](media/test_evade.gif)

## 5. Hướng dẫn nạp code
1. Tải repository này về máy.
2. Đảm bảo file `coderobot.ino` nằm trong thư mục cùng tên `coderobot/coderobot.ino` và mở bằng Arduino IDE.
3. Chọn Board **Arduino Uno** và đúng cổng **COM**, sau đó nhấn **Upload**.
4. Tinh chỉnh nhanh thông số tốc độ, khoảng cách quét (`MAX_ATTACK_DIST`) hoặc mức logic vạch trắng (`WHITE_LINE_SIGNAL`) trực tiếp tại **Phần 2: BẢNG ĐIỀU KHIỂN** ở đầu file code.
