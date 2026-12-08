#include <Servo.h>

Servo baseServo;
Servo shoulderServo;
Servo elbowServo;
Servo wristServo;
Servo gripperServo;

void setup() {
  Serial.begin(115200); // Talk to ESP32
  
  baseServo.attach(9);
  shoulderServo.attach(10);
  elbowServo.attach(11);
  wristServo.attach(5);
  gripperServo.attach(6);
  
  // Center on startup
  baseServo.write(90);
  shoulderServo.write(90);
  elbowServo.write(90);
  wristServo.write(90);
  gripperServo.write(90);
  
  Serial.println("Arduino Ready for Wireless Commands!");
}

void loop() {
  if (Serial.available() > 0) {
    String data = Serial.readStringUntil('\n'); 
    
    // Print to verify we are receiving the data
    Serial.print("Received: ");
    Serial.println(data);

    int baseAngle = getValue(data, 'B', 'S');
    int shoulderAngle = getValue(data, 'S', 'E');
    int elbowAngle = getValue(data, 'E', 'W');
    int wristAngle = getValue(data, 'W', 'G');
    int gripperAngle = getValue(data, 'G', '\n');

    baseServo.write(baseAngle);
    shoulderServo.write(shoulderAngle);
    elbowServo.write(elbowAngle);
    wristServo.write(wristAngle);
    gripperServo.write(gripperAngle);
  }
}

int getValue(String data, char prefix, char nextPrefix) {
  int startIndex = data.indexOf(prefix) + 1;
  int endIndex = data.indexOf(nextPrefix);
  if (endIndex == -1) endIndex = data.length();
  
  String valueStr = data.substring(startIndex, endIndex);
  valueStr.trim();
  if (valueStr.length() == 0) return 90; 
  
  int val = valueStr.toInt();
  if (val < 0) val = 0;
  if (val > 180) val = 180;
  return val;
}