/*
  🚗 ESP32 Bluetooth RC Car
  ------------------------------------------
  Control your car using a Bluetooth app (e.g. Bluetooth Terminal).

  Author: Aadil SP  
  Version: 1.0  
  Date: October 2025  
  License: MIT

  🧠 Description:
  This program allows an ESP32-based car to be controlled over Bluetooth.
  You can send commands from your phone to move the car forward, backward,
  left, right, and stop. It also includes startup, connect, disconnect,
  error, and fun sound effects generated using the motor driver.

  🪫 Hardware Setup:
  - Motor Driver (L298N / L293D)
    LM1 -> GPIO 27 (Left Motor Forward)
    LM2 -> GPIO 26 (Left Motor Backward)
    RM1 -> GPIO 25 (Right Motor Forward)
    RM2 -> GPIO 33 (Right Motor Backward)

  📱 Bluetooth:
  - Name: "ESP32_RC_CAR"
  - Baud Rate: 9600
  - Example Commands:
      F = Forward
      B = Backward
      L = Left
      R = Right
      S = Stop
      X = Fun sound

  🧩 Dependencies:
  - Requires "BluetoothSerial.h" (built into ESP32 core)
*/

#include "BluetoothSerial.h"
BluetoothSerial SerialBT;

// --- Motor Pins ---
#define LM1 27
#define LM2 26
#define RM1 25
#define RM2 33

char command;

// --- Setup ---
void setup() {
  Serial.begin(9600);
  SerialBT.begin("ESP32_RC_CAR");
  Serial.println("✅ Bluetooth RC Car Ready. Pair with 'ESP32_RC_CAR'");

  pinMode(LM1, OUTPUT);
  pinMode(LM2, OUTPUT);
  pinMode(RM1, OUTPUT);
  pinMode(RM2, OUTPUT);
  stopCar();

  // Play startup tone
  startupSound();
}

// --- Main Loop ---
void loop() {
  if (SerialBT.available()) {
    command = SerialBT.read();
    Serial.println(command);
    moveCar(command);
  }

  // Detect Bluetooth connect/disconnect
  static bool connected = false;
  if (SerialBT.hasClient() && !connected) {
    connected = true;
    connectSound();
  } else if (!SerialBT.hasClient() && connected) {
    connected = false;
    disconnectSound();
  }
}

// =====================================================
//                MOVEMENT CONTROL
// =====================================================
void moveCar(char c) {
  switch (c) {
    case 'F': forward(); break;
    case 'B': backward(); break;
    case 'L': left(); break;
    case 'R': right(); break;
    case 'G': forwardLeft(); break;
    case 'I': forwardRight(); break;
    case 'H': backwardLeft(); break;
    case 'J': backwardRight(); break;
    case 'S': stopCar(); break;
    case 'X': funSound(); break;
    default: stopCar(); errorSound(); break;
  }
}

// --- Motor Functions ---
void forward()       { digitalWrite(LM1,HIGH); digitalWrite(LM2,LOW);  digitalWrite(RM1,HIGH); digitalWrite(RM2,LOW); }
void backward()      { digitalWrite(LM1,LOW);  digitalWrite(LM2,HIGH); digitalWrite(RM1,LOW);  digitalWrite(RM2,HIGH);}
void left()          { digitalWrite(LM1,LOW);  digitalWrite(LM2,HIGH); digitalWrite(RM1,HIGH); digitalWrite(RM2,LOW);}
void right()         { digitalWrite(LM1,HIGH); digitalWrite(LM2,LOW);  digitalWrite(RM1,LOW);  digitalWrite(RM2,HIGH);}
void forwardLeft()   { digitalWrite(LM1,LOW);  digitalWrite(LM2,LOW);  digitalWrite(RM1,HIGH); digitalWrite(RM2,LOW);}
void forwardRight()  { digitalWrite(LM1,HIGH); digitalWrite(LM2,LOW);  digitalWrite(RM1,LOW);  digitalWrite(RM2,LOW);}
void backwardLeft()  { digitalWrite(LM1,LOW);  digitalWrite(LM2,HIGH); digitalWrite(RM1,LOW);  digitalWrite(RM2,LOW);}
void backwardRight() { digitalWrite(LM1,LOW);  digitalWrite(LM2,LOW);  digitalWrite(RM1,LOW);  digitalWrite(RM2,HIGH);}
void stopCar()       { digitalWrite(LM1,LOW);  digitalWrite(LM2,LOW);  digitalWrite(RM1,LOW);  digitalWrite(RM2,LOW);}

// =====================================================
//                SOUND FUNCTIONS
// =====================================================
void playMotorTone(int freq, int durationMs) {
  int period = 1000000L / freq;
  unsigned long cycles = (unsigned long)(durationMs * 1000L) / period;
  for (unsigned long i = 0; i < cycles; i++) {
    digitalWrite(LM1,HIGH); digitalWrite(LM2,LOW);
    digitalWrite(RM1,HIGH); digitalWrite(RM2,LOW);
    delayMicroseconds(period / 2);
    digitalWrite(LM1,LOW); digitalWrite(LM2,HIGH);
    digitalWrite(RM1,LOW); digitalWrite(RM2,HIGH);
    delayMicroseconds(period / 2);
  }
  stopCar();
}

// --- Sound Effects ---
void startupSound() {
  int notes[] = {400,600,800,1000,1200};
  int dur[] = {100,100,120,150,200};
  for (int i = 0; i < 5; i++) { playMotorTone(notes[i], dur[i]); delay(30); }
}

void connectSound() {
  int notes[] = {800,1000,1200};
  int dur[] = {100,100,200};
  for (int i = 0; i < 3; i++) { playMotorTone(notes[i], dur[i]); delay(30); }
}

void disconnectSound() {
  int notes[] = {1200,1000,800};
  int dur[] = {100,100,200};
  for (int i = 0; i < 3; i++) { playMotorTone(notes[i], dur[i]); delay(30); }
}

void errorSound() {
  int notes[] = {500,400,300};
  int dur[] = {100,100,200};
  for (int i = 0; i < 3; i++) { playMotorTone(notes[i], dur[i]); delay(20); }
}

void funSound() {
  int notes[] = {660,770,880};
  int dur[] = {100,100,150};
  for (int i = 0; i < 3; i++) { playMotorTone(notes[i], dur[i]); delay(20); }
}
