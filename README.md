# Wireless 5-Axis Robotic Arm

## Abstract
This project implements a wireless 5-axis robotic arm controlled via ESP32 Wi-Fi communication with an Arduino Uno acting as the motor controller. The system enables remote control of the robotic arm over Wi-Fi, with the ESP32 receiving commands and forwarding them via UART to the Arduino, which drives the servo motors.

## Hardware List
- **ESP32 DevKit V1** - Wi-Fi/Bluetooth microcontroller (main controller)
- **Arduino Uno** - Motor/servo controller
- **5x Servo Motors** (e.g., MG996R, SG90) - For 5-axis movement
- **External Power Supply** (5V/6V, 3A+) - For servo power
- **Jumper Wires & Breadboard/PCB** - Connections
- **Robot Arm Chassis** - 5-axis mechanical structure

## Project Gallery
![Gallery 1](media/gallery_1.jpg)
*Gallery 1: Arm construction view 1*

![Gallery 2](media/gallery_2.jpg)
*Gallery 2: Arm construction view 2*

![Gallery 3](media/gallery_3.jpg)
*Gallery 3: Arm construction view 3*

![Gallery 4](media/gallery_4.jpg)
*Gallery 4: Arm construction view 4*

![Gallery 5](media/gallery_5.jpg)
*Gallery 5: Arm assembled view 1*

![Gallery 6](media/gallery_6.jpg)
*Gallery 6: Arm assembled view 2*

## Code Architecture

### ESP32 (src/esp32.ino) - Wi-Fi Controller
- Creates a Wi-Fi Access Point or connects to existing network
- Hosts a web server for receiving HTTP/WebSocket commands
- Parses incoming control commands (joint angles, gripper state)
- Forwards commands via **UART (Serial2)** to Arduino at 115200 baud
- Handles Wi-Fi reconnection and command acknowledgment

### Arduino Uno (src/arduino.ino) - Motor Controller
- Receives serial commands from ESP32 via UART (Serial)
- Parses joint angle values (0-180°) for 5 servos + gripper
- Drives 6 servo motors using PWM (Servo library)
- Implements safety limits and smooth motion interpolation
- Reports status back to ESP32 via serial

### Communication Protocol (UART)
```
Format: <JOINT1>,<JOINT2>,<JOINT3>,<JOINT4>,<JOINT5>,<GRIPPER>\n
Example: 90,45,135,90,0,180\n
```
- All values: 0-180 degrees
- Newline-terminated packets
- 115200 baud, 8N1

## Wiring
| ESP32 Pin | Arduino Pin | Function |
|-----------|-------------|----------|
| GPIO 17 (TX2) | Pin 0 (RX) | UART TX → RX |
| GPIO 16 (RX2) | Pin 1 (TX) | UART RX ← TX |
| GND | GND | Common Ground |

| Arduino Pin | Servo |
|-------------|-------|
| Pin 3 | Base (Joint 1) |
| Pin 5 | Shoulder (Joint 2) |
| Pin 6 | Elbow (Joint 3) |
| Pin 9 | Wrist Rotate (Joint 4) |
| Pin 10 | Wrist Tilt (Joint 5) |
| Pin 11 | Gripper |

## Getting Started
1. **Hardware Assembly**: Wire servos to Arduino per table above, connect ESP32 UART to Arduino
2. **Flash ESP32**: Upload `src/esp32.ino` to ESP32 DevKit
3. **Flash Arduino**: Upload `src/arduino.ino` to Arduino Uno
4. **Power**: Connect external 5V/6V power to servo rail, USB to both boards
5. **Control**: Connect to ESP32 Wi-Fi AP, open web interface at `http://192.168.4.1`

## Project Structure
```
wireless-5-axis-robotic-arm/
├── src/
│   ├── esp32.ino          # ESP32 Wi-Fi controller code
│   └── arduino.ino        # Arduino motor controller code
├── media/
│   ├── gallery_1.jpg      # Gallery image 1
│   ├── gallery_2.jpg      # Gallery image 2
│   ├── gallery_3.jpg      # Gallery image 3
│   ├── gallery_4.jpg      # Gallery image 4
│   ├── gallery_5.jpg      # Gallery image 5
│   └── gallery_6.jpg      # Gallery image 6
├── .gitignore
├── LICENSE
└── README.md
```

## License
MIT License - Feel free to use and modify for your projects.