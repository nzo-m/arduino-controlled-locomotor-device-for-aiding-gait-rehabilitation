#include <Arduino.h>
#include <WiFi.h>
#include <ESPAsyncWebServer.h>
#include <ESP32Servo.h>

// ---------------------- YOUR GAIT ARRAYS -------------------------
const int GAIT_SAMPLES = 100;

float hipLeft[GAIT_SAMPLES] = { 78.76, 77.71, 76.72, 75.79, 74.93, 74.15, 73.43, 72.79, 72.24, 71.77,
  71.38, 71.08, 70.87, 70.75, 70.72, 70.78, 70.94, 71.18, 71.51, 71.92,
  72.43, 73.01, 73.67, 74.42, 75.23, 76.11, 77.06, 78.07, 79.14, 80.25,
  81.42, 82.62, 83.86, 85.13, 86.41, 87.72, 89.04, 90.36, 91.68, 92.99,
  94.29, 95.57, 96.82, 98.04, 99.22, 100.36, 101.45, 102.49, 103.46, 104.38,
  105.22, 106.00, 106.70, 107.32, 107.86, 108.31, 108.68, 108.96, 109.16, 109.26,
  109.27, 109.19, 109.02, 108.77, 108.42, 107.99, 107.47, 106.87, 106.19, 105.43,
  104.61, 103.71, 102.75, 101.73, 100.65, 99.53, 98.36, 97.15, 95.90, 94.63,
  93.34, 92.03, 90.71, 89.39, 88.07, 86.76, 85.46, 84.19, 82.94, 81.73,
  80.56, 79.43, 78.35, 77.32, 76.36, 75.46, 74.62, 73.86, 73.18, 72.57,};

float kneeLeft[GAIT_SAMPLES] = { 104.26, 103.53, 102.73, 101.86, 100.94, 99.95, 98.92, 97.84, 96.72, 95.57,
  94.39, 93.19, 91.97, 90.74, 89.50, 88.27, 87.05, 85.84, 84.66, 83.50,
  82.37, 81.29, 80.25, 79.25, 78.31, 77.43, 76.62, 75.87, 75.20, 74.60,
  74.08, 73.64, 73.28, 73.01, 72.82, 72.72, 72.71, 72.79, 72.95, 73.20,
  73.54, 73.96, 74.46, 75.04, 75.70, 76.43, 77.22, 78.09, 79.01, 79.99,
  81.02, 82.10, 83.21, 84.37, 85.54, 86.75, 87.97, 89.19, 90.43, 91.66,
  92.88, 94.09, 95.28, 96.44, 97.56, 98.65, 99.70, 100.69, 101.64, 102.52,
  103.34, 104.09, 104.77, 105.37, 105.90, 106.34, 106.70, 106.98, 107.17, 107.28,
  107.29, 107.22, 107.06, 106.82, 106.48, 106.07, 105.57, 104.99, 104.34, 103.62,
  102.82, 101.96, 101.04, 100.07, 99.04, 97.96, 96.85, 95.70, 94.52, 93.32,};

float hipRight[GAIT_SAMPLES] = {  105.22, 106.00, 106.70, 107.32, 107.86, 108.31, 108.68, 108.96, 109.16, 109.26,
  109.27, 109.19, 109.02, 108.77, 108.42, 107.99, 107.47, 106.87, 106.19, 105.43,
  104.61, 103.71, 102.75, 101.73, 100.65, 99.53, 98.36, 97.15, 95.90, 94.63,
  93.34, 92.03, 90.71, 89.39, 88.07, 86.76, 85.46, 84.19, 82.94, 81.73,
  80.56, 79.43, 78.35, 77.32, 76.36, 75.46, 74.62, 73.86, 73.18, 72.57,
  78.76, 77.71, 76.72, 75.79, 74.93, 74.15, 73.43, 72.79, 72.24, 71.77,
  71.38, 71.08, 70.87, 70.75, 70.72, 70.78, 70.94, 71.18, 71.51, 71.92,
  72.43, 73.01, 73.67, 74.42, 75.23, 76.11, 77.06, 78.07, 79.14, 80.25,
  81.42, 82.62, 83.86, 85.13, 86.41, 87.72, 89.04, 90.36, 91.68, 92.99,
  94.29, 95.57, 96.82, 98.04, 99.22, 100.36, 101.45, 102.49, 103.46, 104.38,};

float kneeRight[GAIT_SAMPLES] = { 81.02, 82.10, 83.21, 84.37, 85.54, 86.75, 87.97, 89.19, 90.43, 91.66,
  92.88, 94.09, 95.28, 96.44, 97.56, 98.65, 99.70, 100.69, 101.64, 102.52,
  103.34, 104.09, 104.77, 105.37, 105.90, 106.34, 106.70, 106.98, 107.17, 107.28,
  107.29, 107.22, 107.06, 106.82, 106.48, 106.07, 105.57, 104.99, 104.34, 103.62,
  102.82, 101.96, 101.04, 100.07, 99.04, 97.96, 96.85, 95.70, 94.52, 93.32,
  104.26, 103.53, 102.73, 101.86, 100.94, 99.95, 98.92, 97.84, 96.72, 95.57,
  94.39, 93.19, 91.97, 90.74, 89.50, 88.27, 87.05, 85.84, 84.66, 83.50,
  82.37, 81.29, 80.25, 79.25, 78.31, 77.43, 76.62, 75.87, 75.20, 74.60,
  74.08, 73.64, 73.28, 73.01, 72.82, 72.72, 72.71, 72.79, 72.95, 73.20,
  73.54, 73.96, 74.46, 75.04, 75.70, 76.43, 77.22, 78.09, 79.01, 79.99,};

// ---------------------- WIFI SETTINGS ----------------------------
const char* ssid = " ";
const char* password = " ";

AsyncWebServer server(80);

// ---------------------- SERVO SETUP ------------------------------
Servo hipLeftServo, kneeLeftServo, hipRightServo, kneeRightServo;

const int HIP_LEFT_PIN = 13;
const int KNEE_LEFT_PIN = 12;
const int HIP_RIGHT_PIN = 14;
const int KNEE_RIGHT_PIN = 27;

// ---------------------- GAIT CONTROL ------------------------------
volatile bool gaitRunning = false;
volatile bool emergencyStop = false;

int gaitIndex = 0;
unsigned long previousMillis = 0;
const long gaitInterval = 20;

// ---------------------- FUNCTION: STOP EVERYTHING ------------------
void emergencyShutdown() {
  hipLeftServo.detach();
  kneeLeftServo.detach();
  hipRightServo.detach();
  kneeRightServo.detach();
}

// ---------------------- FUNCTION: RE-ATTACH SERVOS -----------------
void reattachServos() {
  hipLeftServo.attach(HIP_LEFT_PIN, 500, 2400);
  kneeLeftServo.attach(KNEE_LEFT_PIN, 500, 2400);
  hipRightServo.attach(HIP_RIGHT_PIN, 500, 2400);
  kneeRightServo.attach(KNEE_RIGHT_PIN, 500, 2400);
}

// ---------------------- SETUP --------------------------------------
void setup() {
  Serial.begin(115200);
  Serial.println("Starting Robotic Leg Controller...");

  // Allocate timers
  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);
  ESP32PWM::allocateTimer(2);
  ESP32PWM::allocateTimer(3);

  // Attach servos initially
  reattachServos();

  hipLeftServo.setPeriodHertz(50);
  kneeLeftServo.setPeriodHertz(50);
  hipRightServo.setPeriodHertz(50);
  kneeRightServo.setPeriodHertz(50);

  // WiFi Setup
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(300);
    Serial.print(".");
  }
  Serial.println("\nConnected!");
  Serial.print("ESP32 IP: ");
  Serial.println(WiFi.localIP());

  // --------------------- GUI ENDPOINTS ------------------------

  // START GAIT
  server.on("/start", HTTP_GET, [](AsyncWebServerRequest *request){
    emergencyStop = false;
    gaitRunning = true;
    reattachServos();
    gaitIndex = 0;
    request->send(200, "text/plain", "Gait Started");
  });

  // STOP GAIT (freeze position)
  server.on("/stop", HTTP_GET, [](AsyncWebServerRequest *request){
    gaitRunning = false;
    request->send(200, "text/plain", "Gait Stopped");
  });

  // EMERGENCY STOP (detaches servos)
  server.on("/emergency", HTTP_GET, [](AsyncWebServerRequest *request){
    gaitRunning = false;
    emergencyStop = true;
    emergencyShutdown();
    request->send(200, "text/plain", "EMERGENCY STOP");
  });

  server.begin();
}

// ---------------------- LOOP --------------------------------------
void loop() {
  
  if (!gaitRunning || emergencyStop) return;

  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= gaitInterval) {
    previousMillis = currentMillis;

    // Move servos
    hipLeftServo.write(hipLeft[gaitIndex]);
    kneeLeftServo.write(kneeLeft[gaitIndex]);
    hipRightServo.write(hipRight[gaitIndex]);
    kneeRightServo.write(kneeRight[gaitIndex]);

    gaitIndex = (gaitIndex + 1) % GAIT_SAMPLES;
  }
}
