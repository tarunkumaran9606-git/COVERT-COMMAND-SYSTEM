/**
 * ============================================================
 *  COVERT COMMAND SYSTEM — RECEIVER UNIT
 * ============================================================
 *  Project     : Covert Command System
 *  Institution : Sri Krishna College of Engineering & Technology
 *  Department  : Electrical and Electronics Engineering
 *  Course      : 23EE605 — Prototype Lab
 *  Year        : 2025–2026
 * 
 *  Description :
 *    Listens for incoming LoRa 433MHz packets.
 *    Validates, parses, and decodes command packets.
 *    Displays decoded command + RSSI on 16x2 I2C LCD.
 *    Detects signal loss and displays alert after 5 seconds.
 * 
 *  Hardware    : ESP32 Dev Module + LoRa SX1278 + LCD 16x2 I2C
 * 
 *  Pin Map:
 *    LoRa  → SS: GPIO5   | RST: GPIO14 | DIO0: GPIO26
 *            SCK: GPIO18 | MOSI: GPIO23 | MISO: GPIO19
 *    LCD   → SDA: GPIO21 | SCL: GPIO22  (I2C Address: 0x27)
 * ============================================================
 */

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <SPI.h>
#include <LoRa.h>

// ─── LoRa Pin Definitions ─────────────────────────────────────
#define LORA_SS    5
#define LORA_RST   14
#define LORA_DIO0  26
#define LORA_FREQ  433E6   // Must match transmitter frequency

// ─── LCD Configuration ────────────────────────────────────────
#define LCD_I2C_ADDR  0x27
#define LCD_COLS      16
#define LCD_ROWS      2

// ─── Signal Loss Timeout ──────────────────────────────────────
#define SIGNAL_LOSS_TIMEOUT  5000  // 5 seconds in milliseconds

// ─── Objects ──────────────────────────────────────────────────
LiquidCrystal_I2C lcd(LCD_I2C_ADDR, LCD_COLS, LCD_ROWS);

// ─── State Variables ──────────────────────────────────────────
String         lastMessage       = "";
unsigned long  lastReceiveTime   = 0;
bool           signalLostShown   = false;

// ─────────────────────────────────────────────────────────────
void displayCommand(String commandText, int rssi) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(commandText);
  lcd.setCursor(0, 1);
  lcd.print("RSSI: ");
  lcd.print(rssi);
  lcd.print(" dBm");
}

// ─────────────────────────────────────────────────────────────
void setup() {
  Serial.begin(115200);
  delay(2000);

  // Initialize LCD
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("COVERT CMD SYS");
  lcd.setCursor(0, 1);
  lcd.print("Initializing...");
  delay(1500);

  // Initialize LoRa
  LoRa.setPins(LORA_SS, LORA_RST, LORA_DIO0);
  if (!LoRa.begin(LORA_FREQ)) {
    Serial.println("[LoRa] Initialization FAILED. Check wiring.");
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("LoRa FAILED");
    lcd.setCursor(0, 1);
    lcd.print("Check Wiring!");
    while (1);
  }

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("RX READY");
  lcd.setCursor(0, 1);
  lcd.print("Awaiting Signal");

  Serial.println("[LoRa] Initialized at 433MHz");
  Serial.println("[SYSTEM] Receiver Ready. Listening for packets...");

  lastReceiveTime = millis();
}

// ─────────────────────────────────────────────────────────────
void loop() {

  // ── Step 1: Listen for Incoming LoRa Packet ───────────────
  int packetSize = LoRa.parsePacket();

  if (packetSize) {
    String rawMessage = "";
    while (LoRa.available()) {
      rawMessage += (char)LoRa.read();
    }
    int rssi = LoRa.packetRssi();

    Serial.print("[RX] Raw Packet: ");
    Serial.println(rawMessage);
    Serial.print("[RX] RSSI: ");
    Serial.print(rssi);
    Serial.println(" dBm");

    // ── Step 2: Validate Packet Format ──────────────────────
    // Expected format: <CMD,<code>,<seq>>
    if (!(rawMessage.startsWith("<") && rawMessage.endsWith(">"))) {
      Serial.println("[RX] Invalid packet format — discarded.");
      return;
    }

    // ── Step 3: Deduplicate (ignore repeated packets) ────────
    if (rawMessage == lastMessage) {
      return;
    }
    lastMessage    = rawMessage;
    lastReceiveTime = millis();
    signalLostShown = false;

    // ── Step 4: Parse the Packet ─────────────────────────────
    // Strip angle brackets
    rawMessage.remove(0, 1);
    rawMessage.remove(rawMessage.length() - 1);

    int comma1  = rawMessage.indexOf(',');
    int comma2  = rawMessage.indexOf(',', comma1 + 1);

    String msgType    = rawMessage.substring(0, comma1);
    String cmdCode    = rawMessage.substring(comma1 + 1, comma2);
    String seqNumber  = rawMessage.substring(comma2 + 1);

    Serial.print("[PARSE] Type: "); Serial.println(msgType);
    Serial.print("[PARSE] Command: "); Serial.println(cmdCode);
    Serial.print("[PARSE] Sequence: "); Serial.println(seqNumber);

    // ── Step 5: Decode and Display Command ───────────────────
    if (msgType == "CMD") {
      String displayText = "";

      if      (cmdCode == "A")  displayText = "MISSION DONE";
      else if (cmdCode == "B")  displayText = "MISSION ABORT";
      else if (cmdCode == "C")  displayText = "PHASE ALPHA";
      else if (cmdCode == "D")  displayText = "PHASE BETA";
      else                      displayText = "UNKNOWN CMD";

      Serial.print("[DISPLAY] Command: ");
      Serial.println(displayText);

      displayCommand(displayText, rssi);
    }
  }

  // ── Step 6: Signal Loss Detection ─────────────────────────
  if ((millis() - lastReceiveTime > SIGNAL_LOSS_TIMEOUT) && !signalLostShown) {
    Serial.println("[WARNING] Signal Lost — No packet received for 5 seconds.");
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("!! NO SIGNAL !!");
    lcd.setCursor(0, 1);
    lcd.print("Check TX Unit");
    signalLostShown = true;
  }
}
