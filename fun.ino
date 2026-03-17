// 左前
#define AIN1_LF 18
#define AIN2_LF 19
#define PWMA_LF 23

// 左后
#define BIN1_LR 22
#define BIN2_LR 21
#define PWMB_LR 25

// 右前
#define AIN1_RF 14
#define AIN2_RF 12
#define PWMA_RF 13

// 右后
#define BIN1_RR 5
#define BIN2_RR 4
#define PWMB_RR 2

void setup() {
  Serial.begin(115200);

  pinMode(AIN1_LF, OUTPUT);
  pinMode(AIN2_LF, OUTPUT);
  pinMode(PWMA_LF, OUTPUT);

  pinMode(BIN1_LR, OUTPUT);
  pinMode(BIN2_LR, OUTPUT);
  pinMode(PWMB_LR, OUTPUT);

  pinMode(AIN1_RF, OUTPUT);
  pinMode(AIN2_RF, OUTPUT);
  pinMode(PWMA_RF, OUTPUT);

  pinMode(BIN1_RR, OUTPUT);
  pinMode(BIN2_RR, OUTPUT);
  pinMode(PWMB_RR, OUTPUT);

  delay(1000);

  // 开始逐个测试轮子
  Serial.println("=== 左前轮 转 2秒 ===");
  digitalWrite(AIN1_LF, HIGH);
  digitalWrite(AIN2_LF, LOW);
  analogWrite(PWMA_LF, 180);
  delay(2000);
  stopAll();

  Serial.println("=== 左后轮 转 2秒 ===");
  digitalWrite(BIN1_LR, HIGH);
  digitalWrite(BIN2_LR, LOW);
  analogWrite(PWMB_LR, 180);
  delay(2000);
  stopAll();

  Serial.println("=== 右前轮 转 2秒 ===");
  digitalWrite(AIN1_RF, HIGH);
  digitalWrite(AIN2_RF, LOW);
  analogWrite(PWMA_RF, 180);
  delay(2000);
  stopAll();

  Serial.println("=== 右后轮 转 2秒 ===");
  digitalWrite(BIN1_RR, HIGH);
  digitalWrite(BIN2_RR, LOW);
  analogWrite(PWMB_RR, 180);
  delay(2000);
  stopAll();

  Serial.println("=== 测试完成 ===");
}

void loop() {
  // 这里空着，只跑一次测试
}

void stopAll() {
  digitalWrite(AIN1_LF, LOW);
  digitalWrite(AIN2_LF, LOW);
  digitalWrite(BIN1_LR, LOW);
  digitalWrite(BIN2_LR, LOW);
  digitalWrite(AIN1_RF, LOW);
  digitalWrite(AIN2_RF, LOW);
  digitalWrite(BIN1_RR, LOW);
  digitalWrite(BIN2_RR, LOW);
  analogWrite(PWMA_LF, 0);
  analogWrite(PWMB_LR, 0);
  analogWrite(PWMA_RF, 0);
  analogWrite(PWMB_RR, 0);
  delay(100);
}