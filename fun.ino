#include <WiFi.h>
#include <WebServer.h>

// ====================== 改成你家的 WiFi ======================
const char* ssid     = "xxx";
const char* password = "xxx";
// ============================================================

#define AIN1_LF 18
#define AIN2_LF 19
#define PWMA_LF 23

#define BIN1_LR 22
#define BIN2_LR 21
#define PWMB_LR 25

#define AIN1_RF 14
#define AIN2_RF 12
#define PWMA_RF 13

#define BIN1_RR 5
#define BIN2_RR 4
#define PWMB_RR 2

WebServer server(80);

void stopAll() {
  digitalWrite(AIN1_LF, 0); digitalWrite(AIN2_LF, 0); analogWrite(PWMA_LF, 0);
  digitalWrite(BIN1_LR, 0); digitalWrite(BIN2_LR, 0); analogWrite(PWMB_LR, 0);
  digitalWrite(AIN1_RF, 0); digitalWrite(AIN2_RF, 0); analogWrite(PWMA_RF, 0);
  digitalWrite(BIN1_RR, 0); digitalWrite(BIN2_RR, 0); analogWrite(PWMB_RR, 0);
}

void forward() {
  stopAll();
  digitalWrite(AIN1_LF, 1); digitalWrite(AIN2_LF, 0); analogWrite(PWMA_LF, 180);
  digitalWrite(BIN1_LR, 1); digitalWrite(BIN2_LR, 0); analogWrite(PWMB_LR, 180);
  digitalWrite(AIN1_RF, 1); digitalWrite(AIN2_RF, 0); analogWrite(PWMA_RF, 180);
  digitalWrite(BIN1_RR, 1); digitalWrite(BIN2_RR, 0); analogWrite(PWMB_RR, 180);
  server.send(200, "text/plain", "ok");
}

void backward() {
  stopAll();
  digitalWrite(AIN1_LF, 0); digitalWrite(AIN2_LF, 1); analogWrite(PWMA_LF, 180);
  digitalWrite(BIN1_LR, 0); digitalWrite(BIN2_LR, 1); analogWrite(PWMB_LR, 180);
  digitalWrite(AIN1_RF, 0); digitalWrite(AIN2_RF, 1); analogWrite(PWMA_RF, 180);
  digitalWrite(BIN1_RR, 0); digitalWrite(BIN2_RR, 1); analogWrite(PWMB_RR, 180);
  server.send(200, "text/plain", "ok");
}

void left() {
  stopAll();
  digitalWrite(AIN1_LF, 0); digitalWrite(AIN2_LF, 1); analogWrite(PWMA_LF, 150);
  digitalWrite(BIN1_LR, 0); digitalWrite(BIN2_LR, 1); analogWrite(PWMB_LR, 150);
  digitalWrite(AIN1_RF, 1); digitalWrite(AIN2_RF, 0); analogWrite(PWMA_RF, 150);
  digitalWrite(BIN1_RR, 1); digitalWrite(BIN2_RR, 0); analogWrite(PWMB_RR, 150);
  server.send(200, "text/plain", "ok");
}

void right() {
  stopAll();
  digitalWrite(AIN1_LF, 1); digitalWrite(AIN2_LF, 0); analogWrite(PWMA_LF, 150);
  digitalWrite(BIN1_LR, 1); digitalWrite(BIN2_LR, 0); analogWrite(PWMB_LR, 150);
  digitalWrite(AIN1_RF, 0); digitalWrite(AIN2_RF, 1); analogWrite(PWMA_RF, 150);
  digitalWrite(BIN1_RR, 0); digitalWrite(BIN2_RR, 1); analogWrite(PWMB_RR, 150);
  server.send(200, "text/plain", "ok");
}

void stopCar() {
  stopAll();
  server.send(200, "text/plain", "ok");
}

void handleRoot() {
  String html = R"HTML(
<!DOCTYPE html>
<html lang="zh-CN">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>小车遥控</title>
<style>
  * {
    user-select: none;
    -webkit-user-select: none;
    touch-action: manipulation;
    -webkit-tap-highlight-color: transparent;
  }
  body {
    text-align: center;
    margin-top: 40px;
  }
  button {
    width: 220px;
    height: 110px;
    font-size: 36px;
    margin: 10px;
    border-radius: 10px;
    background: #4CAF50;
    color: white;
    border: none;
  }
</style>
</head>
<body>
<h1>小车遥控</h1>

<button
  touchstart="fetch('/forward')"
  touchend="fetch('/stop')"
  mousedown="fetch('/forward')"
  mouseup="fetch('/stop')"
>
前进
</button><br>

<button
  touchstart="fetch('/backward')"
  touchend="fetch('/stop')"
  mousedown="fetch('/backward')"
  mouseup="fetch('/stop')"
>
后退
</button><br>

<button
  touchstart="fetch('/left')"
  touchend="fetch('/stop')"
  mousedown="fetch('/left')"
  mouseup="fetch('/stop')"
>
左转
</button>

<button
  touchstart="fetch('/right')"
  touchend="fetch('/stop')"
  mousedown="fetch('/right')"
  mouseup="fetch('/stop')"
>
右转
</button><br>

<button onclick="fetch('/stop')">停止</button>

<script>
// 给按钮绑定触摸事件
document.querySelectorAll('button').forEach(btn => {
  btn.addEventListener('touchstart', (e) => {
    e.preventDefault();
    eval(btn.getAttribute('touchstart'));
  });
  btn.addEventListener('touchend', (e) => {
    e.preventDefault();
    eval(btn.getAttribute('touchend'));
  });
});
</script>
</body>
</html>
)HTML";
  server.send(200, "text/html; charset=utf-8", html);
}

void setup() {
  Serial.begin(115200);
  delay(500);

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

  stopAll();

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi 连接成功！");
  Serial.print("控制地址：");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/forward", forward);
  server.on("/backward", backward);
  server.on("/left", left);
  server.on("/right", right);
  server.on("/stop", stopCar);

  server.begin();
}

void loop() {
  server.handleClient();
}