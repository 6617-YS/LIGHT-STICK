// === 加油棒四模式循環 ===
// 模式1：紅→白漸亮漸暗循環（呼吸效果）
// 模式2：紅白交替閃爍（0.5秒）
// 模式3：紅閃三下(1秒) → 白閃三下(1秒) 循環
// 模式4：關燈
// LED 為共陽極 (U接5V)
// 按鈕模組按下輸出 LOW

const int R_PIN = 3;
const int G_PIN = 5;
const int B_PIN = 6;
const int BUTTON_PIN = 2;

const bool COMMON_ANODE = true; // ✅ 你的是共陽極

int mode = 1;
bool lastButtonState = HIGH;
unsigned long lastDebounce = 0;
const unsigned long DEBOUNCE_MS = 200;

unsigned long t_now = 0;

// 模式1參數
int fadeValue = 0;
int fadeDir = 1; // 1=變亮, -1=變暗
bool fadeToWhite = false; // false=紅, true=白
unsigned long lastFadeTime = 0;
const unsigned long fadeInterval = 15; // 調整漸變速度（數字越小越快）

// 模式2參數
unsigned long t_mode2 = 0;
bool mode2_state = false;

// 模式3參數
unsigned long t_mode3 = 0;
int mode3_phase = 0; // 0:red, 1:white
int mode3_blinkIndex = 0;
bool mode3_ledOn = false;

void setup() {
  pinMode(R_PIN, OUTPUT);
  pinMode(G_PIN, OUTPUT);
  pinMode(B_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT);
  setColor(0, 0, 0);
}

void loop() {
  t_now = millis();

  // --- 按鈕邊緣偵測 ---
  int reading = digitalRead(BUTTON_PIN);
  static int stableState = HIGH;

  if (reading != lastButtonState) lastDebounce = t_now;
  if ((t_now - lastDebounce) > DEBOUNCE_MS) {
    if (reading != stableState) {
      stableState = reading;
      if (stableState == LOW) {
        mode++;
        if (mode > 4) mode = 1;
        // 重置變數
        mode2_state = false;
        mode3_phase = 0;
        mode3_blinkIndex = 0;
        mode3_ledOn = false;
        fadeValue = 0;
        fadeDir = 1;
        fadeToWhite = false;
        t_mode2 = t_now;
        t_mode3 = t_now;
      }
    }
  }
  lastButtonState = reading;

  // --- 模式執行 ---
  switch (mode) {
    // ===== 模式1：紅→白漸亮漸暗 =====
    case 1:
      if (t_now - lastFadeTime >= fadeInterval) {
        lastFadeTime = t_now;
        fadeValue += fadeDir * 5; // 每次改變亮度幅度
        if (fadeValue >= 255) {
          fadeValue = 255;
          fadeDir = -1;
        } else if (fadeValue <= 0) {
          fadeValue = 0;
          fadeDir = 1;
          fadeToWhite = !fadeToWhite; // 一輪結束換顏色
        }

        if (!fadeToWhite) {
          // 紅色漸亮漸暗
          setColor(fadeValue, 0, 0);
        } else {
          // 白色漸亮漸暗
          setColor(fadeValue, fadeValue, fadeValue);
        }
      }
      break;

    // ===== 模式2：紅白閃爍 =====
    case 2:
      if (t_now - t_mode2 >= 500) {
        t_mode2 = t_now;
        mode2_state = !mode2_state;
      }
      if (mode2_state) setColor(255, 0, 0);
      else setColor(255, 255, 255);
      break;

    // ===== 模式3：紅閃三下→白閃三下 =====
    case 3:
      if (mode3_ledOn && t_now - t_mode3 >= 125) {
        mode3_ledOn = false;
        t_mode3 = t_now;
      } else if (!mode3_ledOn && t_now - t_mode3 >= 42) {
        mode3_ledOn = true;
        t_mode3 = t_now;
        mode3_blinkIndex++;
        if (mode3_blinkIndex >= 3) {
          mode3_blinkIndex = 0;
          mode3_phase = (mode3_phase == 0) ? 1 : 0;
        }
      }
      if (mode3_ledOn) {
        if (mode3_phase == 0) setColor(255, 0, 0);
        else setColor(255, 255, 255);
      } else {
        setColor(0, 0, 0);
      }
      break;

    // ===== 模式4：關燈 =====
    case 4:
      setColor(0, 0, 0);
      break;
  }
}

// 共陽處理
void setColor(int r, int g, int b) {
  if (COMMON_ANODE) {
    analogWrite(R_PIN, 255 - r);
    analogWrite(G_PIN, 255 - g);
    analogWrite(B_PIN, 255 - b);
  } else {
    analogWrite(R_PIN, r);
    analogWrite(G_PIN, g);
    analogWrite(B_PIN, b);
  }
}
