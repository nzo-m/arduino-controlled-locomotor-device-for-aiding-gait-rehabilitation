/*
 * ========================================
 * Arduino-Controlled Locomotor Device
 * Gait Rehabilitation Assistance System
 * ========================================
 * 
 * File: Cirkit_Designercode.ino
 * Purpose: ESP8266 based exoskeleton controller for gait rehabilitation
 * 
 * Features:
 *  - Web-based control interface
 *  - Real-time gait pattern generation
 *  - PID feedback control for servo positioning
 *  - Multiple safety modes (START/STOP/EMERGENCY)
 *  - Live telemetry streaming
 * 
 * Hardware: ESP8266 microcontroller with servo motor and potentiometer
 * 
 * ========================================
 */

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <Servo.h>

// ==================== WIFI CONFIGURATION ====================
const char* ssid = "Wokwi-GUEST";  // Simulator default
const char* password = "";         // No password in simulator

// ==================== PIN DEFINITIONS ====================
#define SERVO_PIN D1
#define POT_PIN A0
#define SW_START D2
#define SW_STOP D5
#define SW_EMERGENCY D6
#define SW_MODE D7
#define LED_RUNNING D8
#define LED_EMERGENCY D0

// ==================== CONTROL VARIABLES ====================
Servo joint;
ESP8266WebServer server(80);

bool running = false;
unsigned long t0;
float refAngle = 90.0, measuredAngle = 90.0;

// Gait parameters
float amplitude = 15.0;
float frequency = 1.0;
float offset = 90.0;
float phase = 0.0;

// PID control
float Kp = 2.0, Ki = 0.1, Kd = 0.5;
float lastError = 0, integral = 0;

void setup() {
  Serial.begin(115200);
  
  // Initialize hardware
  joint.attach(SERVO_PIN);
  joint.write(90);
  
  pinMode(SW_START, INPUT_PULLUP);
  pinMode(SW_STOP, INPUT_PULLUP);
  pinMode(SW_EMERGENCY, INPUT_PULLUP);
  pinMode(SW_MODE, INPUT_PULLUP);
  pinMode(LED_RUNNING, OUTPUT);
  pinMode(LED_EMERGENCY, OUTPUT);
  
  digitalWrite(LED_RUNNING, LOW);
  digitalWrite(LED_EMERGENCY, LOW);
  
  // Simulator WiFi (usually auto-connected)
  Serial.println("Connecting to WiFi...");
  WiFi.begin(ssid, password);
  
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 15) {
    delay(500);
    Serial.print(".");
    attempts++;
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\n✅ WiFi Connected!");
    Serial.print("📡 IP Address: ");
    Serial.println(WiFi.localIP());
  }
  
  // Web server routes
  server.on("/", handleRoot);
  server.on("/api/control", handleControl);
  server.on("/api/param", handleParam);
  server.on("/api/telemetry", handleTelemetry);
  
  server.begin();
  Serial.println("🌐 Web server started on port 80");
}

void loop() {
  server.handleClient();
  checkSwitches();
  
  if (running) {
    // Generate gait pattern
    float t = (millis() - t0) / 1000.0f;
    refAngle = amplitude * sin(2 * 3.14159 * frequency * t + phase) + offset;
    refAngle = constrain(refAngle, 0, 180);
    
    // Read potentiometer
    int potValue = analogRead(POT_PIN);
    measuredAngle = (potValue / 1023.0f) * 180.0f;
    
    // PID control
    float error = refAngle - measuredAngle;
    integral += error * 0.01;
    integral = constrain(integral, -10, 10);
    
    float u = Kp * error + Ki * integral + Kd * (error - lastError);
    lastError = error;
    
    u = constrain(u, -90, 90);
    float cmdAngle = 90 + u;
    joint.write(cmdAngle);
    
  } else {
    joint.write(90); // Neutral position
  }
  
  delay(10); // 100Hz control loop
}

void checkSwitches() {
  if (digitalRead(SW_START) == LOW) {
    delay(20);
    if (digitalRead(SW_START) == LOW) {
      running = true;
      t0 = millis();
      digitalWrite(LED_RUNNING, HIGH);
      Serial.println("🟢 START pressed");
      while (digitalRead(SW_START) == LOW) delay(10);
    }
  }
  
  if (digitalRead(SW_STOP) == LOW) {
    delay(20);
    if (digitalRead(SW_STOP) == LOW) {
      running = false;
      digitalWrite(LED_RUNNING, LOW);
      Serial.println("🔴 STOP pressed");
      while (digitalRead(SW_STOP) == LOW) delay(10);
    }
  }
  
  if (digitalRead(SW_EMERGENCY) == LOW) {
    running = false;
    joint.write(90);
    digitalWrite(LED_EMERGENCY, HIGH);
    Serial.println("🛑 EMERGENCY STOP!");
    while (digitalRead(SW_EMERGENCY) == LOW) delay(10);
    delay(100);
    digitalWrite(LED_EMERGENCY, LOW);
  }
}

// ==================== WEB SERVER HANDLERS ====================

void handleRoot() {
  String html = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>Exoskeleton Simulator</title>
  <style>
    body { font-family: Arial; margin: 20px; background: #f0f0f0; }
    .panel { background: white; padding: 20px; margin: 10px 0; border-radius: 10px; box-shadow: 0 2px 5px rgba(0,0,0,0.1); }
    .button { padding: 15px 25px; margin: 5px; font-size: 16px; border: none; border-radius: 5px; cursor: pointer; }
    .start { background: #4CAF50; color: white; }
    .stop { background: #f44336; color: white; }
    .emergency { background: #ff9800; color: white; font-weight: bold; }
    .slider { width: 100%; margin: 10px 0; }
    .telemetry { background: #333; color: #0f0; padding: 15px; font-family: monospace; }
    label { display: block; margin: 10px 0 5px 0; font-weight: bold; }
  </style>
</head>
<body>
  <h1>🦿 ESP8266 Exoskeleton Simulator</h1>
  
  <div class="panel">
    <h2>Control Panel</h2>
    <button class="button start" onclick="sendControl('start')">START</button>
    <button class="button stop" onclick="sendControl('stop')">STOP</button>
    <button class="button emergency" onclick="sendControl('emergency')">EMERGENCY STOP</button>
  </div>
  
  <div class="panel">
    <h2>Gait Parameters</h2>
    <label>Amplitude: <span id="ampVal">15.0</span>°</label>
    <input type="range" class="slider" min="0" max="45" step="0.5" value="15.0" oninput="updateParam('amplitude', this.value)">
    
    <label>Frequency: <span id="freqVal">1.0</span> Hz</label>
    <input type="range" class="slider" min="0.1" max="3.0" step="0.1" value="1.0" oninput="updateParam('frequency', this.value)">
    
    <label>Offset: <span id="offsetVal">90.0</span>°</label>
    <input type="range" class="slider" min="0" max="180" step="1" value="90.0" oninput="updateParam('offset', this.value)">
  </div>
  
  <div class="panel">
    <h2>Live Telemetry</h2>
    <div class="telemetry" id="telemetryDisplay">Waiting for data...</div>
  </div>

  <script>
    function sendControl(action) {
      fetch('/api/control?action=' + action).catch(e => console.error('Control error:', e));
    }
    
    function updateParam(name, value) {
      document.getElementById(name + 'Val').textContent = value;
      fetch('/api/param?name=' + name + '&value=' + value).catch(e => console.error('Param error:', e));
    }
    
    function updateTelemetry() {
      fetch('/api/telemetry')
        .then(r => r.json())
        .then(data => {
          document.getElementById('telemetryDisplay').innerHTML = 
            `Target: ${data.ref.toFixed(1)}° | Actual: ${data.meas.toFixed(1)}° | Status: ${data.running ? 'RUNNING' : 'STOPPED'}`;
        })
        .catch(e => console.error('Telemetry error:', e));
    }
    
    setInterval(updateTelemetry, 100);
  </script>
</body>
</html>
  )rawliteral";
  server.send(200, "text/html", html);
}

void handleControl() {
  String action = server.arg("action");
  
  if (action == "start") {
    running = true;
    t0 = millis();
    digitalWrite(LED_RUNNING, HIGH);
    Serial.println("🌐 WEB: START");
  } else if (action == "stop") {
    running = false;
    digitalWrite(LED_RUNNING, LOW);
    Serial.println("🌐 WEB: STOP");
  } else if (action == "emergency") {
    running = false;
    joint.write(90);
    digitalWrite(LED_EMERGENCY, HIGH);
    Serial.println("🌐 WEB: EMERGENCY");
  }
  
  server.send(200, "text/plain", "OK");
}

void handleParam() {
  String name = server.arg("name");
  float value = server.arg("value").toFloat();
  
  if (name == "amplitude") amplitude = value;
  else if (name == "frequency") frequency = value;
  else if (name == "offset") offset = value;
  
  Serial.print("🌐 Parameter updated: ");
  Serial.print(name);
  Serial.print(" = ");
  Serial.println(value);
  
  server.send(200, "text/plain", "OK");
}

void handleTelemetry() {
  String json = "{\"ref\": " + String(refAngle, 2) + 
                ", \"meas\": " + String(measuredAngle, 2) + 
                ", \"running\": " + String(running ? "true" : "false") + "}";
  server.send(200, "application/json", json);
}