#include <WiFi.h>
#include <WebServer.h>
#include "soc/rtc_cntl_reg.h" // For disabling brownout

const char* ssid = "Robot_Arm";
const char* password = "12345678";

WebServer server(80);

// Use UART2 on ESP32 for Arduino Uno (Pins 16 and 17)
#define RXD2 16
#define TXD2 17

const char* htmlPage = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>Robot Arm Control</title>
  <style>
    body { font-family: Arial; text-align: center; background-color: #222; color: #fff; }
    .slider-container { margin: 15px; }
    input[type=range] { width: 80%; }
    h2 { color: #00d2ff; font-size: 18px; margin-bottom: 5px;}
  </style>
</head>
<body>
  <h1>5-Servo Arm</h1>
  
  <div class="slider-container">
    <h2>Base</h2>
    <input type="range" min="0" max="180" value="90" id="base" oninput="sendData()">
  </div>
  
  <div class="slider-container">
    <h2>Shoulder</h2>
    <input type="range" min="0" max="180" value="90" id="shoulder" oninput="sendData()">
  </div>
  
  <div class="slider-container">
    <h2>Elbow</h2>
    <input type="range" min="0" max="180" value="90" id="elbow" oninput="sendData()">
  </div>

  <div class="slider-container">
    <h2>Wrist Rotation</h2>
    <input type="range" min="0" max="180" value="90" id="wrist" oninput="sendData()">
  </div>
  
  <div class="slider-container">
    <h2>Gripper</h2>
    <input type="range" min="0" max="180" value="90" id="gripper" oninput="sendData()">
  </div>

  <script>
    function sendData() {
      var b = document.getElementById("base").value;
      var s = document.getElementById("shoulder").value;
      var e = document.getElementById("elbow").value;
      var w = document.getElementById("wrist").value;
      var g = document.getElementById("gripper").value;
      
      fetch(`/move?b=${b}&s=${s}&e=${e}&w=${w}&g=${g}`);
    }
  </script>
</body>
</html>
)rawliteral";

void setup() {
  Serial.begin(115200);
  
  // Disable brownout detector (prevents crashes if USB power dips)
  WRITE_PERI_REG(RTC_CNTL_BROWN_OUT_REG, 0); 
  
  // Start UART2 to talk to Arduino Uno
  Serial2.begin(115200, SERIAL_8N1, RXD2, TXD2);
  
  // Start Wi-Fi Access Point
  WiFi.softAP(ssid, password);
  Serial.println("Wi-Fi Started. Connect to: Robot_Arm");
  Serial.print("IP Address: ");
  Serial.println(WiFi.softAPIP());

  // Serve the web page
  server.on("/", []() {
    server.send(200, "text/html", htmlPage);
    Serial.println("Phone connected to the Web Page!");
  });

  // Handle the slider data
  server.on("/move", []() {
    String b = server.arg("b");
    String s = server.arg("s");
    String e = server.arg("e");
    String w = server.arg("w");
    String g = server.arg("g");
    
    // Format the string for the Arduino: B90,S90,E90,W90,G90\n
    String command = "B" + b + ",S" + s + ",E" + e + ",W" + w + ",G" + g + "\n";
    
    // --- NEW DEBUG LINE ---
    Serial.print("Sending to Arduino: ");
    Serial.print(command);
    // ----------------------
    
    // Send to Arduino Uno via UART
    Serial2.print(command);
    
    server.send(200, "text/plain", "OK");
  });

  server.begin();
}

void loop() {
  server.handleClient();
}