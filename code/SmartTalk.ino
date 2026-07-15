/**
 * @file SmartTalk.ino
 * @brief Smart Talk: An Inclusive and IoT-Enabled Assistive Communication Aid for Non-Verbal Special Children
 * @author Midhunesh R
 * @date 2026-07-15
 * 
 * Hardware Requirements:
 *  - ESP32 Development Board (ESP-WROOM-32)
 *  - APDS9960 Gesture and Proximity Sensor (I2C)
 *  - HC-SR04 Ultrasonic Distance Sensor
 *  - 16x2 LCD Display with I2C Backpack Module
 *  - DFPlayer Mini MP3 Player Module + 8 Ohm Speaker
 *  - LEDs: Green (Hungry), Yellow (Thirsty), Red (Help)
 *  - Active Buzzer (Help Alert)
 *  - Regulated Power Supply (3x Li-ion + Buck Converter 5V/3A)
 */

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Adafruit_APDS9960.h>
#include <DFRobotDFPlayerMini.h>
#include "BluetoothSerial.h"

// ==========================================
// 1. PIN DEFINITIONS
// ==========================================
// HC-SR04 Ultrasonic Distance Sensor Pins
#define PIN_US_TRIG   12
#define PIN_US_ECHO   13

// Alert Output Pins
#define PIN_BUZZER    5
#define PIN_LED_GREEN 4    // Mapped to "I'm Hungry" (Right Gesture)
#define PIN_LED_YELLOW 2   // Mapped to "I'm Thirsty" (Left Gesture)
#define PIN_LED_RED   15   // Mapped to "I Need Help" (Random/Emergency Gesture)

// Note: I2C Pins are default ESP32 pins: SDA = GPIO 21, SCL = GPIO 22
// Note: Hardware Serial 2 pins are used for DFPlayer: RX2 = GPIO 16, TX2 = GPIO 17

// ==========================================
// 2. CONSTANTS AND PERIPHERAL SETTINGS
// ==========================================
// Ultrasonic Distance Screening Threshold (in cm)
const int US_MIN_DISTANCE = 3;
const int US_MAX_DISTANCE = 10; // Screen gesture detection for hands in 3-10 cm range

// Debounce and delay timers
const unsigned long ACTION_COOLDOWN_MS = 2500; // Delay to prevent multiple double-triggers
unsigned long lastActionTime = 0;

// ==========================================
// 3. OBJECT INITIALIZATIONS
// ==========================================
LiquidCrystal_I2C lcd(0x27, 16, 2);      // I2C LCD object at address 0x27
Adafruit_APDS9960 apds;                  // APDS9960 Sensor object
DFRobotDFPlayerMini myDFPlayer;          // DFPlayer Mini control object
BluetoothSerial SerialBT;                // Bluetooth Serial object

// ==========================================
// 4. FUNCTION DECLARATIONS
// ==========================================
long readUltrasonicDistance();
void triggerAction(const String& message, int ledPin, int mp3TrackIndex, bool soundAlarm);
void resetOutputs();
void playMP3Track(int trackIndex);
void beepBuzzer(int count, int durationMs);

// ==========================================
// 5. MAIN ARDUINO SETUP
// ==========================================
void setup() {
  // Initialize USB Serial for debugging
  Serial.begin(115200);
  Serial.println("\n=============================================");
  Serial.println("Smart Talk - Initializing Hardware Peripherals...");
  Serial.println("=============================================");

  // Initialize GPIO Pins
  pinMode(PIN_US_TRIG, OUTPUT);
  pinMode(PIN_US_ECHO, INPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  pinMode(PIN_LED_GREEN, OUTPUT);
  pinMode(PIN_LED_YELLOW, OUTPUT);
  pinMode(PIN_LED_RED, OUTPUT);

  // Set all output indicators to LOW
  resetOutputs();

  // 1. Initialize LCD Display
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("   SMART TALK   ");
  lcd.setCursor(0, 1);
  lcd.print("INITIALIZING...");
  delay(1000);

  // 2. Initialize I2C Bus and APDS9960 Gesture Sensor
  if (!apds.begin()) {
    Serial.println("ERROR: Failed to initialize APDS9960 sensor. Check I2C wiring.");
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("APDS9960 ERROR");
    lcd.setCursor(0, 1);
    lcd.print("Check Wiring!");
    while (1) {
      beepBuzzer(1, 100);
      delay(1000);
    }
  }
  Serial.println("SUCCESS: APDS9960 initialized.");
  
  // Enable Gesture Detection Mode
  apds.enableGesture(true);

  // 3. Initialize Hardware Serial 2 for DFPlayer Mini
  // ESP32 Serial2 defaults to RX = GPIO 16, TX = GPIO 17
  Serial2.begin(9600, SERIAL_8N1, 16, 17);
  
  Serial.println("Connecting to DFPlayer Mini...");
  if (!myDFPlayer.begin(Serial2)) {
    Serial.println("ERROR: Failed to communicate with DFPlayer Mini.");
    Serial.println("1. Check MicroSD card formatting (FAT16/FAT32).");
    Serial.println("2. Check TX/RX connections and 1k Ohm series resistor.");
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("DFPLAYER ERROR");
    lcd.setCursor(0, 1);
    lcd.print("Check SD Card!");
    // Continue execution anyway as Bluetooth and screen can still work
  } else {
    Serial.println("SUCCESS: DFPlayer Mini connected.");
    myDFPlayer.volume(20); // Set volume (0 to 30)
    delay(500);
  }

  // 4. Initialize Bluetooth Classic
  // Device name broadcast to Caretaker's phone
  if (!SerialBT.begin("Smart Talk Assistive Aid")) {
    Serial.println("ERROR: Bluetooth failed to start.");
    lcd.clear();
    lcd.print("BT INITIAL ERROR");
    delay(1000);
  } else {
    Serial.println("SUCCESS: Bluetooth Broadcast Active ('Smart Talk Assistive Aid')");
  }

  // Finished initialization
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("  SYSTEM READY  ");
  lcd.setCursor(0, 1);
  lcd.print("Place Hand Close");
  
  beepBuzzer(2, 80); // Success double-beep
  Serial.println("System fully initialized. Waiting for user interaction...");
}

// ==========================================
// 6. MAIN ARDUINO LOOP
// ==========================================
void loop() {
  // Enforce Cooldown period between activations to avoid repeat triggers
  if (millis() - lastActionTime < ACTION_COOLDOWN_MS) {
    return;
  }

  // Step 1: Read proximity using the Ultrasonic sensor
  long distanceCm = readUltrasonicDistance();
  
  // Step 2: Screen hand presence. Only detect gesture if hand is close (3 - 10 cm)
  if (distanceCm >= US_MIN_DISTANCE && distanceCm <= US_MAX_DISTANCE) {
    Serial.print("Hand detected by Ultrasonic sensor at distance: ");
    Serial.print(distanceCm);
    Serial.println(" cm. Listening for gestures...");

    // Read gesture from APDS9960
    uint8_t gesture = apds.readGesture();
    
    if (gesture != APDS9960_DOWN && gesture != APDS9960_UP && gesture != APDS9960_LEFT && gesture != APDS9960_RIGHT) {
      // Small timeout to allow movement to complete
      delay(50);
      return;
    }

    Serial.print("APDS9960 gesture recognized index: ");
    Serial.println(gesture);

    // Step 3: State Machine representing Gestures to Actions
    switch (gesture) {
      case APDS9960_RIGHT: // User moves hand to the right
        Serial.println("ACTION: [Right Gesture] -> 'I'm Hungry'");
        triggerAction("I'm Hungry", PIN_LED_GREEN, 1, false);
        break;

      case APDS9960_LEFT:  // User moves hand to the left
        Serial.println("ACTION: [Left Gesture] -> 'I'm Thirsty'");
        triggerAction("I'm Thirsty", PIN_LED_YELLOW, 2, false);
        break;

      case APDS9960_UP:    // User moves hand UP or custom random movements
      case APDS9960_DOWN:
        Serial.println("ACTION: [Up/Down Gesture] -> 'I Need Help'");
        triggerAction("I Need Help", PIN_LED_RED, 3, true); // Sounds buzzer alarm
        break;

      default:
        // Handle random/undefined movements as Help triggers for safety
        Serial.println("ACTION: [Random Gesture] -> Emergency 'I Need Help'");
        triggerAction("I Need Help", PIN_LED_RED, 3, true);
        break;
    }
  }
}

// ==========================================
// 7. HELPER FUNCTIONS
// ==========================================

/**
 * @brief Reads distance from HC-SR04 ultrasonic sensor.
 * @return distance in centimeters (long). Returns 999 if out of range.
 */
long readUltrasonicDistance() {
  digitalWrite(PIN_US_TRIG, LOW);
  delayMicroseconds(2);
  
  // Send a 10 microsecond HIGH pulse
  digitalWrite(PIN_US_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_US_TRIG, LOW);
  
  // Measure pulse input duration in microseconds
  long duration = pulseIn(PIN_US_ECHO, HIGH, 30000); // 30ms timeout (~5 meters max)
  
  if (duration == 0) {
    return 999; // Pulse timed out
  }
  
  // Calculate distance in cm (Speed of sound = 340m/s or 29.1 microseconds/cm)
  long distanceCm = duration / 29.1 / 2.0;
  return distanceCm;
}

/**
 * @brief Triggers system-wide feedback loop for a detected gesture.
 * @param message Text message to display on screen and broadcast via Bluetooth.
 * @param ledPin GPIO Pin of the LED indicator to activate.
 * @param mp3TrackIndex Number of the MP3 track stored on the microSD card.
 * @param soundAlarm Set true to sound continuous warning buzzer.
 */
void triggerAction(const String& message, int ledPin, int mp3TrackIndex, bool soundAlarm) {
  // Mark the time of trigger activation
  lastActionTime = millis();

  // 1. Output to Serial Terminal
  Serial.println("---------------------------------------------");
  Serial.print("Broadcast Message: ");
  Serial.println(message);
  Serial.println("---------------------------------------------");

  // 2. Output to LCD Display
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Request Received");
  lcd.setCursor(0, 1);
  lcd.print(message);

  // 3. Send message wirelessly to Caretaker's phone via Bluetooth
  if (SerialBT.connected() || true) { // Send regardless of active connection flag
    SerialBT.print("[Smart Talk Alert] child requests: ");
    SerialBT.println(message);
  }

  // 4. Activate LED indicator
  digitalWrite(ledPin, HIGH);

  // 5. Play vocal speech file via DFPlayer Speaker
  playMP3Track(mp3TrackIndex);

  // 6. Sound buzzer
  if (soundAlarm) {
    // Sound continuous warning beep for emergency help requests
    for (int i = 0; i < 6; i++) {
      digitalWrite(PIN_BUZZER, HIGH);
      delay(200);
      digitalWrite(PIN_BUZZER, LOW);
      delay(150);
    }
  } else {
    // Standard double-acknowledgement beep
    beepBuzzer(2, 100);
    delay(1500); // Wait for audio to play
  }

  // Clear indicators and restore default screen
  resetOutputs();
}

/**
 * @brief Resets all feedback indicators and displays default LCD prompt.
 */
void resetOutputs() {
  // Turn off all output pins
  digitalWrite(PIN_LED_GREEN, LOW);
  digitalWrite(PIN_LED_YELLOW, LOW);
  digitalWrite(PIN_LED_RED, LOW);
  digitalWrite(PIN_BUZZER, LOW);

  // Restore LCD Screen default message
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("  SMART TALK  ");
  lcd.setCursor(0, 1);
  lcd.print("Waiting... (Ready)");
}

/**
 * @brief Commands DFPlayer Mini to play specific MP3 index.
 * @param trackIndex file index matching 0001.mp3, 0002.mp3, etc.
 */
void playMP3Track(int trackIndex) {
  // Only command playback if initialization was successful
  if (myDFPlayer.readState() != -1) {
    // Note: Files must be named '0001.mp3', '0002.mp3' and placed in a folder named 'mp3' on SD card
    myDFPlayer.playFolder(1, trackIndex);
  }
}

/**
 * @brief Utility function to double beep the buzzer.
 * @param count Number of beeps.
 * @param durationMs Length of each beep.
 */
void beepBuzzer(int count, int durationMs) {
  for (int i = 0; i < count; i++) {
    digitalWrite(PIN_BUZZER, HIGH);
    delay(durationMs);
    digitalWrite(PIN_BUZZER, LOW);
    if (i < count - 1) {
      delay(durationMs); // wait between beeps
    }
  }
}
