#include <Arduino.h>

// 定义LED引脚
const int ledPins[] = {33, 26, 14, 13};  // LED1=33, LED2=26, LED3=14, LED4=13
const int ledCount = 4;

// LED当前状态（true=亮，false=灭）
bool ledState[] = {false, false, false, false};

// 存储接收到的串口数据
String receivedString = "";

// 函数声明（告诉编译器这些函数存在）
void processCommand(String cmd);
void toggleLED(int ledIndex, String ledName);

// 翻转LED状态的函数定义
void toggleLED(int ledIndex, String ledName) {
  if (ledState[ledIndex] == false) {
    digitalWrite(ledPins[ledIndex], HIGH);
    ledState[ledIndex] = true;
    Serial.print("✅ ");
    Serial.print(ledName);
    Serial.println(" 亮");
  } else {
    digitalWrite(ledPins[ledIndex], LOW);
    ledState[ledIndex] = false;
    Serial.print("❌ ");
    Serial.print(ledName);
    Serial.println(" 灭");
  }
}

// 处理串口指令的函数定义
void processCommand(String cmd) {
  cmd.trim();
  
  Serial.print("收到指令: ");
  Serial.println(cmd);
  
  if (cmd == "1") {
    toggleLED(0, "LED1");
  } 
  else if (cmd == "2") {
    toggleLED(1, "LED2");
  } 
  else if (cmd == "3") {
    toggleLED(2, "LED3");
  } 
  else if (cmd == "4") {
    toggleLED(3, "LED4");
  } 
  else {
    Serial.print("无效指令: ");
    Serial.println(cmd);
    Serial.println("请发送 1, 2, 3, 4 中的任意一个数字");
  }
  Serial.println("----------------------------------------");
}

void setup() {
  Serial.begin(115200);
  Serial.println("串口控制LED程序已启动");
  Serial.println("可用指令：1, 2, 3, 4");
  Serial.println("说明：发送数字，对应LED会翻转状态");
  Serial.println("----------------------------------------");
  
  for (int i = 0; i < ledCount; i++) {
    pinMode(ledPins[i], OUTPUT);
    digitalWrite(ledPins[i], LOW);
    ledState[i] = false;
  }
}

void loop() {
  while (Serial.available() > 0) {
    char receivedChar = Serial.read();
    
    if (receivedChar == '\n' || receivedChar == '\r') {
      if (receivedString.length() > 0) {
        processCommand(receivedString);
        receivedString = "";
      }
    } else {
      receivedString += receivedChar;
    }
  }
}