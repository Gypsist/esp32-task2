#include <Arduino.h>

const int ledPin = 2;
bool ledState = false;

void setup() {
    Serial.begin(115200);
    pinMode(ledPin, OUTPUT);
    digitalWrite(ledPin, LOW);
    Serial.println("ESP32 串口控制 LED 已启动");
}

void loop() {
    if (Serial.available() > 0) {
        String cmd = Serial.readStringUntil('\n');
        cmd.trim();
        
        if (cmd == "1") {
            ledState = !ledState;
            digitalWrite(ledPin, ledState ? HIGH : LOW);
            Serial.print("LED 已");
            Serial.println(ledState ? "点亮" : "熄灭");
        }
        else if (cmd.length() > 0) {
            Serial.println("未知指令，请发送 1");
        }
    }
}