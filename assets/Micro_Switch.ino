#include <ESP32Servo.h>

Servo myServo;
const int servoPin = 5;

// 定义开关引脚
const int btnLeft = 1;
const int btnRight = 2;

// 定义 LED 引脚
const int ledLeft = 3;
const int ledRight = 4;

void setup() {
  Serial.begin(115200);
  
  myServo.attach(servoPin, 500, 2400);
  
  // 设置按键为输入上拉模式（未按下时为高电平，按下为低电平）
  pinMode(btnLeft, INPUT_PULLUP);
  pinMode(btnRight, INPUT_PULLUP);
  
  pinMode(ledLeft, OUTPUT);
  pinMode(ledRight, OUTPUT);
  
  // 初始位置
  myServo.write(90); 
}

// 闪烁三次的函数
void blinkLED(int pin) {
  for (int i = 0; i < 3; i++) {
    digitalWrite(pin, HIGH);
    delay(150);
    digitalWrite(pin, LOW);
    delay(150);
  }
}

void loop() {
  // 检测左转开关 (按下时读取到 LOW)
  if (digitalRead(btnLeft) == LOW) {
    Serial.println("向左转...");
    myServo.write(0);      // 舵机转到 0 度
    blinkLED(ledLeft);     // 对应 LED 闪烁三下
    while(digitalRead(btnLeft) == LOW); // 等待松开，防止重复触发
  }

  // 检测右转开关
  if (digitalRead(btnRight) == LOW) {
    Serial.println("向右转...");
    myServo.write(180);    // 舵机转到 180 度
    blinkLED(ledRight);    // 对应 LED 闪烁三下
    while(digitalRead(btnRight) == LOW); // 等待松开
  }
  
  delay(10);
}