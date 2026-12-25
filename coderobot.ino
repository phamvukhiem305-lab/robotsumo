/* 
 * CODE SUMO ROBOT V3 - LUẬT BẢO TOÀN TÍNH MẠNG (CHỐNG TỰ TỬ)
 */

// ==========================================
// 1. KHAI BÁO CHÂN 
// ==========================================
const int L_FWD = 5;  
const int L_BWD = 6;  
const int R_FWD = 11; 
const int R_BWD = 10; 

const int TRIG_PIN = 7;
const int ECHO_PIN = 8;
const int LINE_LEFT  = A5;
const int LINE_RIGHT = A0;

const int BTN_START = 2;
const int LED_BOARD = 13; 

// ==========================================
// 2. BẢNG ĐIỀU KHIỂN (CÁC THÔNG SỐ SỐNG CÒN)
// ==========================================
const int MAX_ATTACK_DIST = 60;   
const int TARGET_LOCK_TIME = 400; 
const int ATTACK_SPEED = 255;     

const int SEARCH_SPIN_SPEED = 120; // Lực xoay tìm địch
const int EVADE_SPIN_SPEED = 220;  // Lực bẻ lái quay đầu khi né vạch
const int EVADE_COOLDOWN = 400;    // Khiên bất tử (chống kẹt vạch)

// ----------------------------------------------------
// [TÍNH NĂNG MỚI] - TÁCH RIÊNG 2 LOẠI NÉ VẠCH
// ----------------------------------------------------
// LOẠI 1: CHẠM VẠCH KHI ĐANG HÚC ĐỊCH (Trớn đang rất mạnh)
const int ATTACK_EVADE_BWD_TIME = 500;  // Lùi lâu hơn (500ms) để hãm trớn, không rớt đài
const int ATTACK_EVADE_TURN_TIME = 400; // Xoay đầu mạnh hơn để quay hẳn về giữa sân

// LOẠI 2: CHẠM VẠCH KHI ĐANG ĐI TÌM (Không có trớn)
const int SEARCH_EVADE_BWD_TIME = 300;  // Chỉ lùi nhẹ 300ms là đủ thoát vạch
const int SEARCH_EVADE_TURN_TIME = 300; // Xoay đầu vừa phải
// ----------------------------------------------------

const int WHITE_LINE_SIGNAL = HIGH;

// ==========================================
// 3. BIẾN HỆ THỐNG
// ==========================================
enum Mode { WAIT, COUNTDOWN, COMBAT };
Mode currentMode = WAIT;

unsigned long lastSeenEnemyTime = 0;
bool isEvading = false;
unsigned long evadeStartTime = 0;
unsigned long lastEvadeEndTime = 0; 
int evadeStep = 0;
int evadeType = 0; 

// Biến lưu trữ thời gian né vạch động (tùy tình huống)
int currentEvadeBwdTime = 0;
int currentEvadeTurnTime = 0;

// ==========================================
// 4. SETUP
// ==========================================
void setup() {
  pinMode(L_FWD, OUTPUT); pinMode(L_BWD, OUTPUT);
  pinMode(R_FWD, OUTPUT); pinMode(R_BWD, OUTPUT);
  setMotor(0, 0); 

  pinMode(TRIG_PIN, OUTPUT); pinMode(ECHO_PIN, INPUT);
  pinMode(LINE_LEFT, INPUT); pinMode(LINE_RIGHT, INPUT);
  pinMode(BTN_START, INPUT_PULLUP);
  pinMode(LED_BOARD, OUTPUT);
}

// ==========================================
// 5. VÒNG LẶP CHÍNH
// ==========================================
void loop() {
  unsigned long currentMillis = millis();

  switch (currentMode) {
    case WAIT:
      setMotor(0, 0);
      digitalWrite(LED_BOARD, LOW);
      if (digitalRead(BTN_START) == LOW) {
        delay(50); 
        if (digitalRead(BTN_START) == LOW) {
          currentMode = COUNTDOWN;
          while (digitalRead(BTN_START) == LOW); 
        }
      }
      break;

    case COUNTDOWN:
      setMotor(0, 0);
      for (int i = 0; i < 10; i++) { 
        digitalWrite(LED_BOARD, HIGH); delay(250);
        digitalWrite(LED_BOARD, LOW);  delay(250);
      }
      currentMode = COMBAT; 
      break;

    case COMBAT:
      // 1. ĐỌC CẢM BIẾN
      long distance = getDistance();
      if (distance > 0 && distance <= MAX_ATTACK_DIST) {
        lastSeenEnemyTime = currentMillis; 
      }
      bool isAttacking = (currentMillis - lastSeenEnemyTime < TARGET_LOCK_TIME);

      bool hitLeft = (digitalRead(LINE_LEFT) == WHITE_LINE_SIGNAL);
      bool hitRight = (digitalRead(LINE_RIGHT) == WHITE_LINE_SIGNAL);

      // 2. XỬ LÝ CHẠM VẠCH (ƯU TIÊN TUYỆT ĐỐI SỐ 1)
      // Nếu đụng vạch + Chưa kích hoạt né + Đã hết khiên bất tử
      if ((hitLeft || hitRight) && !isEvading && (currentMillis - lastEvadeEndTime > EVADE_COOLDOWN)) {
        isEvading = true;
        evadeStartTime = currentMillis;
        evadeStep = 1;
        
        if (hitLeft && hitRight) evadeType = 3;      
        else if (hitLeft) evadeType = 1;             
        else if (hitRight) evadeType = 2;            

        // PHÂN LOẠI TÌNH HUỐNG NÉ VẠCH
        if (isAttacking) {
          // Tình huống A: Đang húc địch mà đè vạch -> Áp dụng bộ thông số lùi mạnh
          currentEvadeBwdTime = ATTACK_EVADE_BWD_TIME;
          currentEvadeTurnTime = ATTACK_EVADE_TURN_TIME;
          lastSeenEnemyTime = 0; // Xóa sạch trí nhớ, quên thằng địch đó đi để không lao ra húc tiếp
        } else {
          // Tình huống B: Đang xoay tìm mà đè vạch -> Áp dụng bộ thông số lùi nhẹ
          currentEvadeBwdTime = SEARCH_EVADE_BWD_TIME;
          currentEvadeTurnTime = SEARCH_EVADE_TURN_TIME;
        }
      }

      // 3. THỰC THI HÀNH ĐỘNG
      // Kịch bản A: Đang trong quá trình né vạch
      if (isEvading) {
        unsigned long timeInEvade = currentMillis - evadeStartTime;

        // Bước 1: Giật lùi
        if (evadeStep == 1) {
          setMotor(-255, -255); // Phanh gấp max ga
          if (timeInEvade > currentEvadeBwdTime) { 
            evadeStep = 2;
            evadeStartTime = currentMillis; 
          }
        }
        // Bước 2: Bẻ lái
        else if (evadeStep == 2) {
          timeInEvade = currentMillis - evadeStartTime;
          
          if (evadeType == 1) { setMotor(EVADE_SPIN_SPEED, -EVADE_SPIN_SPEED); } 
          else if (evadeType == 2) { setMotor(-EVADE_SPIN_SPEED, EVADE_SPIN_SPEED); } 
          else { setMotor(EVADE_SPIN_SPEED, -EVADE_SPIN_SPEED); }

          if (timeInEvade > currentEvadeTurnTime) { 
            isEvading = false; 
            lastEvadeEndTime = currentMillis; // Bật khiên bất tử
          }
        }
      } 
      // Kịch bản B: Đang thấy địch
      else if (isAttacking) {
        setMotor(ATTACK_SPEED, ATTACK_SPEED); 
      }
      // Kịch bản C: Đi loanh quanh tìm địch
      else {
        setMotor(SEARCH_SPIN_SPEED, -SEARCH_SPIN_SPEED); 
      }
      break;
  }
}

// ==========================================
// CÁC HÀM HỖ TRỢ
// ==========================================
void setMotor(int speedL, int speedR) {
  if (speedL > 0) {
    analogWrite(L_FWD, min(speedL, 255)); analogWrite(L_BWD, 0);
  } else if (speedL < 0) {
    analogWrite(L_FWD, 0); analogWrite(L_BWD, min(abs(speedL), 255));
  } else {
    analogWrite(L_FWD, 0); analogWrite(L_BWD, 0);
  }

  if (speedR > 0) {
    analogWrite(R_FWD, min(speedR, 255)); analogWrite(R_BWD, 0);
  } else if (speedR < 0) {
    analogWrite(R_FWD, 0); analogWrite(R_BWD, min(abs(speedR), 255));
  } else {
    analogWrite(R_FWD, 0); analogWrite(R_BWD, 0);
  }
}

long getDistance() {
  digitalWrite(TRIG_PIN, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  
  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duration == 0) return 999; 
  return (duration * 0.034) / 2; 
}