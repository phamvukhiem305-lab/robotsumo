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
