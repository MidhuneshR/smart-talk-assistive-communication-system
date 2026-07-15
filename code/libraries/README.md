# Required Arduino Libraries

To successfully compile the **Smart Talk** code (`SmartTalk.ino`) in the Arduino IDE, you must install the following libraries. 

You can find all of them in the **Arduino Library Manager** (`Sketch -> Include Library -> Manage Libraries...`).

## Dependency List

| Library Name | Version Tested | Purpose | Developer / Source |
| :--- | :--- | :--- | :--- |
| **Adafruit APDS9960 Library** | `1.2.5` | Interfaces with the APDS-9960 Gesture and Proximity Sensor. | [Adafruit](https://github.com/adafruit/Adafruit_APDS9960) |
| **LiquidCrystal I2C** | `1.1.2` | Controls the 16x2 character LCD via the I2C backpack interface. | [Frank de Brabander](https://github.com/johnrickman/LiquidCrystal_I2C) |
| **DFRobotDFPlayerMini** | `1.0.6` | Sends serial commands to control the DFPlayer Mini MP3 board. | [DFRobot](https://github.com/DFRobot/DFRobotDFPlayerMini) |
| **BluetoothSerial** | `Inbuilt` | Uses the ESP32's native Classic Bluetooth hardware for mobile notifications. | [Expressive Systems (Inbuilt ESP32 Core)](https://github.com/espressif/arduino-esp32) |

---

## Installation Steps

1. Open the **Arduino IDE**.
2. Navigate to **Sketch** -> **Include Library** -> **Manage Libraries...**
3. Search for each library name from the table above (e.g., `Adafruit APDS9960`).
4. Click **Install**.
5. Once all libraries are installed, restart the Arduino IDE to ensure they load correctly.
