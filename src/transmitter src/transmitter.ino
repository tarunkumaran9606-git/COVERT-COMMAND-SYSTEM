/**
 * ============================================================
 *  COVERT COMMAND SYSTEM — TRANSMITTER UNIT
 * ============================================================
 *  Project     : Covert Command System
 *  Institution : Sri Krishna College of Engineering & Technology
 *  Department  : Electrical and Electronics Engineering
 *  Course      : 23EE605 — Prototype Lab
 *  Year        : 2025–2026
 * 
 *  Description :
 *    Reads gesture data from MPU6050 accelerometer via I2C.
 *    Maps wrist tilt gestures to command codes.
 *    Encodes and transmits command packets over LoRa 433MHz.
 *    Implements Arm/Disarm security logic (5-second forward hold).
 * 
 *  Hardware    : ESP32 Dev Module + MPU6050 + LoRa SX1278
 * 
 *  Pin Map:
 *    MPU6050  → SDA: GPIO21  | SCL: GPIO22
 *    LoRa     → SS: GPIO5   | RST: GPIO14 | DIO0: GPIO26
 *               SCK: GPIO18 | MOSI: GPIO23 | MISO: GPIO19
 * ============================================================
 */

#include <Wire.h>
#include <SPI.h>
#include <LoRa.h>

// ─── LoRa Pin Definitions ─────────────────────────────────────
#define LORA_SS    5
#define LORA_RST   14
#define LORA_DIO0  26
#define LORA_FREQ  433E6   // 433 MHz frequency band

// ─── MPU6050 I2C Address ──────────────────────────────────────
#define MPU6050_ADDR  0x68
#define MPU6050_SDA   21
#define MPU6050_SCL   22

// ─── Gesture Threshold Values ─────────────────────────────────
#define THRESHOLD_BACKWARD   10000   // AX positive → backward tilt
#define THRESHOLD_ARM_HOLD  -10000   // AX negative → forward hold
#define THRESHOLD_LEFT       8000    // AY positive → left tilt
#define THRESHOLD_RIGHT     -8000    // AY negative → right tilt
#define ARM_HOLD_COUNT       50      // 50 × 100ms = 5 seconds

// ─── System State Variables ───────────────────────────────────
int16_t ax, ay;              // Raw accelerometer readings
bool    systemArmed  = false;
int     holdCounter  = 0;
String  lastCommand  = "";
int     packetCounter = 0;

// ─────────────────────────────────────────────────────────────
void setup() {
  Serial.begin(115200);
  delay(2000);

  // Initialize I2C and wake MPU6050 from sleep mode
  Wire.begin(MPU6050_SDA, MPU6050_SCL);
  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(0x6B);  // Power Management register
  Wire.write(0x00);  // Set to 0 to wake up
  Wire.endTransmission(true);
  Serial.println("[MPU6050] Initialized and Ready");

  // Initialize LoRa module
  LoRa.setPins(LORA_SS, LORA_RST, LORA_DIO0);
  if (!LoRa.begin(LORA_FREQ)) {
    Serial.println("[LoRa] Initialization FAILED. Check wiring.");
    while (1);
  }

  Serial.println("[LoRa] Initialized at 433MHz");
  Serial.println("[SYSTEM] Transmitter Ready. Awaiting ARM signal...");
}

// ─────────────────────────────────────────────────────────────
void loop() {

  // ── Step 1: Read Accelerometer Data from MPU6050 ──────────
  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(0x3B);            // Starting register for ACCEL_XOUT_H
  Wire.endTransmission(false);
  Wire.requestFrom(MPU6050_ADDR, 6, true);  // Read 6 bytes (X, Y, Z)

  ax = (Wire.read() << 8) | Wire.read();
  ay = (Wire.read() << 8) | Wire.read();
  // az ignored (not needed for this application)
  Wire.read(); Wire.read();

  // ── Step 2: Arm / Disarm Logic (5-second forward hold) ────
  if (ax < THRESHOLD_ARM_HOLD) {
    holdCounter++;
    if (holdCounter % 10 == 0) {
      Serial.print("[ARM] Holding forward... ");
      Serial.print((holdCounter * 100) / 1000);
      Serial.println("s");
    }
  } else {
    holdCounter = 0;
  }

  if (holdCounter >= ARM_HOLD_COUNT) {
    systemArmed  = !systemArmed;
    holdCounter  = 0;
    lastCommand  = "";

    if (systemArmed) {
      Serial.println("[SYSTEM] >>> ARMED <<<");
    } else {
      Serial.println("[SYSTEM] >>> DISARMED <<<");
    }
    delay(600);
    return;
  }

  // Block commands during arm/disarm transition
  if (holdCounter > 5) {
    delay(100);
    return;
  }

  // ── Step 3: Command Mode (only when armed) ────────────────
  if (!systemArmed) {
    delay(100);
    return;
  }

  // ── Step 4: Map Gesture to Command Code ───────────────────
  String command = "";

  if      (ax > THRESHOLD_BACKWARD)  command = "B";  // Backward tilt → MISSION ABORT
  else if (ay > THRESHOLD_LEFT)      command = "C";  // Left tilt     → PHASE ALPHA
  else if (ay < THRESHOLD_RIGHT)     command = "D";  // Right tilt    → PHASE BETA

  // ── Step 5: Transmit if New Command Detected ──────────────
  if (command != "" && command != lastCommand) {

    // Packet format: <CMD,<code>,<sequence_number>>
    String packet = "<CMD," + command + "," + String(packetCounter) + ">";

    LoRa.beginPacket();
    LoRa.print(packet);
    LoRa.endPacket();

    Serial.print("[TX] Packet Sent: ");
    Serial.println(packet);

    lastCommand = command;
    packetCounter++;
  }

  delay(100);
}
