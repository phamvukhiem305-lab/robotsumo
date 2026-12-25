

https://github.com/user-attachments/assets/23d9ec90-ed4e-496e-a7f0-5b2df9b4ccda



https://github.com/user-attachments/assets/5b0e324b-98e6-441e-aa61-a7057ff3d026

# Mini Sumo Robot – Nhóm 3 (V3)

Dự án môn **Nhập môn ngành Cơ điện tử** — thiết kế, chế tạo và lập trình **Mini Sumo Robot 4 bánh** tự hành sử dụng Arduino Uno R3. Xe tối ưu theo lối đánh ép lực với 4 động cơ giảm tốc GA25, sử dụng 2 mạch cầu H BTS7960 (IBT-2) chịu dòng cao, tổng chi phí thực tế **997.000 VNĐ**[cite: 2].

![Ảnh tổng thể robot](media/robot_front.jpg)<img width="1020" height="1020" alt="image" src="https://github.com/user-attachments/assets/ee7fad43-3cfe-44ab-911d-364f93bcfea1" />


## 1. Mục tiêu & Ràng buộc thiết kế
- **Kích thước:** Tối đa `200mm × 200mm × 200mm` (dung sai `±10mm`).
- **Khối lượng:** Tối đa `2 kg` (dung sai `±100g`).
- **Chi phí:** Tối đa `1.000.000 VNĐ` (thực tế: `997.000 VNĐ`).
- **Vận hành:** Tự hành hoàn toàn trong suốt hiệp đấu, đứng yên **5 giây** đầu rồi mới chuyển động, có lực đẩy mạnh và không tự rơi khỏi sân[cite: 2].

## 2. Phương án thiết kế đã chọn: Robot 4 bánh
- **Ưu điểm:** Độ bám tốt, ít bị chao đảo khi va chạm, tạo lực đẩy hiệu quả nhờ độ bám bánh xe tốt và trọng lượng đầm, duy trì hướng đi ổn định.
- **Khắc phục nhược điểm:** Tối ưu ngân sách sát mức giới hạn, phân bổ nguồn điện hợp lý bằng pin 18650 (3 cell) kết hợp mạch giảm áp và lập trình điều khiển linh hoạt[cite: 2].

## 3. Cấu hình phần cứng & Bảng kê chi phí (BOM)

| STT | Tên linh kiện | SL | Đơn giá (VNĐ) | Thành tiền (VNĐ) |
| :-: | :--- | :-: | ---: | ---: |
| 1 | Mạch giảm áp | 1 | 16.000/cái | 16.000 |
| 2 | In 3D | 12,5 (giờ) | 15.000/giờ | 187.000 |
| 3 | Động cơ GA25 (160 RPM) | 4 | 80.000/cái | 320.000 |
| 4 | Mạch BTS7960 (ghi `BTS9760` trong bản ghi) | 2 | 81.000/cái | 162.000 |
| 5 | Pin 18650 | 3 | 22.000/cái | 66.000 |
| 6 | Khay pin | 1 | 8.000/cái | 8.000 |
| 7 | Mạch Arduino Uno R3 | 1 | 90.000/cái | 90.000 |
| 8 | Bánh xe | 4 | 20.000/cái | 80.000 |
| 9 | Trục bánh xe | 4 | 8.000/cái | 32.000 |
| 10 | Cảm biến siêu âm (HC-SR04) | 1 | 9.000/cái | 9.000 |
| 11 | Cảm biến hồng ngoại (dò line) | 2 | 11.000/cái | 22.000 |
| 12 | Dây điện | 1 (m) | 3.000/m | 3.000 |
| 13 | Tấm alu | 42 (cm²) | 47/cm² | 2.000 |
| | **TỔNG CỘNG** | | | **997.000** |[cite: 2]

## 4. Sơ đồ chân kết nối (Pinout)

| Linh kiện | Chân tín hiệu | Chân Arduino Uno | Ghi chú |
| :--- | :--- | :--- | :--- |
| Motor Trái - Tiến | `L_FWD` | `D5` | PWM |
| Motor Trái - Lùi | `L_BWD` | `D6` | PWM |
| Motor Phải - Tiến | `R_FWD` | `D11` | PWM |
| Motor Phải - Lùi | `R_BWD` | `D10` | PWM |
| Siêu âm HC-SR04 | `TRIG` / `ECHO` | `D7` / `D8` | Tầm quét tối đa `60 cm` |
| Dò line Trái | `OUT` | `A5` | Active-HIGH |
| Dò line Phải | `OUT` | `A0` | Active-HIGH |
| Nút bắt đầu | `BTN_START` | `D2` | Kéo trở nội `INPUT_PULLUP` |
| LED báo trạng thái | `LED_BOARD` | `D13` | Nháy đếm ngược 5 giây |[cite: 1]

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

  ML["BTS7960 Trái (2x GA25)"]
  MR["BTS7960 Phải (2x GA25)"]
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

## 5. Thuật toán chiến đấu (State Machine V3)
Chương trình chạy không chặn (`non-blocking`) bằng `millis()` trong pha chiến đấu, gồm 3 trạng thái:
1. **`WAIT`:** Dừng toàn bộ động cơ, chờ nhấn nút tại chân `D2`.
2. **`COUNTDOWN`:** Nháy LED `D13` 10 nhịp (tổng 5 giây) trước khi xuất phát theo yêu cầu đề bài.
3. **`COMBAT`:** Xử lý theo thứ tự ưu tiên **Né vạch trắng (Số 1) → Tấn công mục tiêu (Số 2) → Xoay tìm địch (Số 3)**.

### Các cơ chế tối ưu thực chiến
- **Tách riêng 2 kịch bản né vạch:**
  - *Chạm vạch khi đang húc địch:* Lùi sâu hơn để hãm trớn xe 2 kg (`ATTACK_EVADE_BWD_TIME = 500 ms`, xoay `400 ms` ở tốc độ `220`).
  - *Chạm vạch khi đang xoay tìm:* Lùi nhẹ và bẻ lái vừa đủ (`SEARCH_EVADE_BWD_TIME = 300 ms`, xoay `300 ms`).
- **Xóa trí nhớ mục tiêu (`lastSeenEnemyTime = 0`):** Hủy ngay trạng thái khóa mục tiêu khi chạm vạch để xe không tiếp tục lao theo đối thủ ra ngoài biên.
- **Khóa mục tiêu chống mất dấu (`TARGET_LOCK_TIME = 400 ms`):** Duy trì tốc độ tối đa (`255`) thêm 400 ms khi mất phản xạ siêu âm lúc áp sát va chạm.
- **Khiên chống lặp vạch (`EVADE_COOLDOWN = 400 ms`):** Tạm bỏ qua tín hiệu biên sau khi né xong để tránh kẹt vòng lặp lùi – xoay trên vạch trắng.[cite: 1]

## 6. Nhật ký chạy thử & Điều chỉnh

| Vấn đề gặp phải khi chạy thử | Giải pháp đã điều chỉnh |
| :--- | :--- |
| Chập mạch do lỏng dây, tiếp xúc kém | Kiểm tra lại các mối nối, cắm chặt và cố định dây dẫn chắc chắn. |
| Khoảng cách cảm biến siêu âm quá xa, bắt sai mục tiêu | Điều chỉnh lại vị trí lắp cảm biến và giới hạn khoảng cách quét (`MAX_ATTACK_DIST = 60 cm`). |
| Xe thường lao ra ngoài biên | Căn chỉnh vị trí cảm biến hồng ngoại và cập nhật thuật toán ưu tiên né biên. |
| Bánh xe không đi lùi được | Kiểm tra lại đấu dây động cơ/mạch điều khiển và chỉnh code đảo chiều PWM. |[cite: 1, 2]

## 7. Phân công nhóm (Nhóm 3)

| STT | Họ và tên | Nhiệm vụ |
| :-: | :--- | :--- |
| 1 | Phùng An | Phụ trách bản vẽ |
| 2 | Nguyễn Ngọc Diễm | Thiết kế, làm bản ghi, hỗ trợ |
| 3 | Trần Anh Khoa | Thiết kế phần cứng |
| 4 | Đặng Võ Anh Khoa | Mua linh kiện, phụ thiết kế phần cứng |
| 5 | Nguyễn Tuấn Khiêm | Mua linh kiện, thiết kế khung |
| 6 | Phạm Vũ Khiêm | Lập trình, đấu dây |
| 7 | Nguyễn Hoàng Minh | Lập trình, đấu dây |
| 8 | Vũ Trung Nghĩa | Phụ làm bản ghi, mua linh kiện |[cite: 2]
## Demo thực tế
- **Clip test né vạch & đẩy mục tiêu:** *(Kéo thả video .mp4 vào đây, hoặc dán link YouTube theo Cách 2)*
- 


https://github.com/user-attachments/assets/7a7160b7-6a8c-4b53-9eea-28eb7f83a572










## 8. Hướng dẫn nạp code
1. Tải repository này về máy.
2. Đảm bảo file `coderobot.ino` nằm trong thư mục cùng tên `coderobot/coderobot.ino` và mở bằng Arduino IDE.
3. Chọn Board **Arduino Uno** và đúng cổng **COM**, sau đó nhấn **Upload**.
4. Tinh chỉnh nhanh tốc độ, khoảng cách quét (`MAX_ATTACK_DIST`) hoặc mức logic vạch trắng (`WHITE_LINE_SIGNAL`) tại **Phần 2: BẢNG ĐIỀU KHIỂN** ở đầu file code.[cite: 1]

(Lưu ý nhỏ: Trong file Word gốc, dòng 4 ghi là BTS9760 — trên thực tế tên đúng của module là BTS7960, mình đã sửa giúp trong bảng để người đọc trên GitHub tra cứu đúng linh kiện. Nếu có ảnh bản phác thảo tay hoặc ảnh xe thật, bạn chỉ cần kéo thả vào cuối mục 2 hoặc đầu trang là rất đẹp!)
