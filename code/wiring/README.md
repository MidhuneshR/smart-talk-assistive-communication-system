# Hardware Wiring & Pin Configuration

The **Smart Talk** system is built around the **ESP32 Dev Module** (ESP-WROOM-32). Below is the complete pin mapping configuration and connection instructions.

---

## ESP32 Connection Reference Table

| Component Name | Pin Name | Connected To | ESP32 GPIO Pin | Description |
| :--- | :--- | :--- | :--- | :--- |
| **APDS-9960 Gesture** | `SDA` | I2C Data Pin | **GPIO 21** | I2C Data interface for gesture detection. |
| | `SCL` | I2C Clock Pin | **GPIO 22** | I2C Clock interface for gesture detection. |
| | `VCC` | Power Pin | **3.3V** | Logic high voltage supply. |
| | `GND` | Ground Pin | **GND** | Ground reference. |
| **16x2 LCD Display** | `SDA` | I2C Data Pin | **GPIO 21** | Shares the I2C Data bus with the APDS9960. |
| | `SCL` | I2C Clock Pin | **GPIO 22** | Shares the I2C Clock bus with the APDS9960. |
| | `VCC` | Power Pin | **5V / VIN** | Requires 5V supply for screen backlight. |
| | `GND` | Ground Pin | **GND** | Ground reference. |
| **HC-SR04 Ultrasonic** | `Trig` | Trigger Pin | **GPIO 12** | Sends ultrasonic pulses. |
| | `Echo` | Echo Pin | **GPIO 13** | Receives reflected pulses. |
| | `VCC` | Power Pin | **5V / VIN** | Requires 5V for acoustic transducer. |
| | `GND` | Ground Pin | **GND** | Ground reference. |
| **DFPlayer Mini MP3** | `RX` | Serial RX Pin | **GPIO 17 (TX2)** | Microcontroller TX transmits to Player RX (use 1k&ohm; resistor). |
| | `TX` | Serial TX Pin | **GPIO 16 (RX2)** | Player TX transmits back to Microcontroller RX. |
| | `VCC` | Power Pin | **5V / VIN** | Requires stable 5V for quality audio amplification. |
| | `GND` | Ground Pin | **GND** | Ground reference. |
| **Green LED (Hungry)** | `Anode` | Digital IO | **GPIO 4** | Visual indication for Hunger request (use 220&ohm; resistor). |
| **Yellow LED (Thirsty)** | `Anode` | Digital IO | **GPIO 2** | Visual indication for Thirst request (use 220&ohm; resistor). |
| **Red LED (Help)** | `Anode` | Digital IO | **GPIO 15** | Visual indication for Help request (use 220&ohm; resistor). |
| **Active Buzzer** | `Positive` | Digital IO | **GPIO 5** | Audible alarm for emergency help requests (use 100&ohm; resistor). |

---

## Hardware Assembly & Layout Diagram

```mermaid
graph TD
    ESP32[ESP32 Microcontroller]
    
    %% Input Section
    subgraph Inputs [Input Sensing Unit]
        APDS[APDS-9960 Gesture Sensor]
        US[HC-SR04 Ultrasonic Sensor]
    end
    
    %% Output Section
    subgraph Outputs [Output Feedback Unit]
        LCD[16x2 I2C LCD Display]
        DFP[DFPlayer Mini Module]
        LEDs[LED Indicators Green/Yellow/Red]
        Buzzer[Audible Buzzer]
        Speaker[3W 8Ω Mini Speaker]
    end

    %% Mobile connection
    Phone[Caretaker Mobile Phone]

    %% Wiring Connections
    ESP32 -- "I2C (GPIO 21, 22)" --> APDS
    ESP32 -- "I2C (GPIO 21, 22)" --> LCD
    ESP32 -- "Trigger (GPIO 12)" --> US
    ESP32 -- "Echo (GPIO 13)" --> US
    ESP32 -- "Hardware Serial 2 (GPIO 16, 17)" --> DFP
    DFP -- "DAC Audio Output" --> Speaker
    ESP32 -- "GPIO 4, 2, 15" --> LEDs
    ESP32 -- "GPIO 5" --> Buzzer
    ESP32 -. "Bluetooth Wireless Link" .-> Phone
```

---

## Component Power Wiring Notes

> [!WARNING]
> While the ESP32 logic operates at **3.3V**, the LCD Display, HC-SR04 Ultrasonic Sensor, and DFPlayer Mini operate much more reliably at **5V**. Ensure that the 5V output of your Buck Converter is connected to the common 5V rail on your breadboard or power distribution board. 
> 
> A **1k&ohm; resistor** must be placed in series on the connection between **ESP32 GPIO 17 (TX2)** and the **DFPlayer RX** pin. This suppresses voltage spikes and prevents speaker humming/distortions.
