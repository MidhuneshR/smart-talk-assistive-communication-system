# Smart Talk – An Inclusive and IoT-Enabled Assistive Communication Aid for Non-Verbal Special Children

![Smart Talk Banner](images/banner.png)

## Professional Badges
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)
[![Platform: ESP32](https://img.shields.io/badge/Platform-ESP32-blue.svg)](https://www.espressif.com/en/products/socs/esp32)
[![Language: C++](https://img.shields.io/badge/Language-C%2B%2B-orange.svg)](https://en.cppreference.com/)
[![Framework: Arduino](https://img.shields.io/badge/Framework-Arduino-00878F.svg?style=flat&logo=arduino)](https://www.arduino.cc/)
[![Status: Production-Ready](https://img.shields.io/badge/Status-Production--Ready-brightgreen.svg)](#)
[![Contributions: Welcome](https://img.shields.io/badge/Contributions-Welcome-blueviolet.svg)](CONTRIBUTING.md)

---

## Navigation Menu
* [Project Overview](#project-overview)
* [Abstract](#abstract)
* [Problem Statement](#problem-statement)
* [Objectives](#objectives)
* [System Design](#system-design)
  * [Proposed Block Diagram](#proposed-block-diagram)
  * [System Flowchart](#system-flowchart)
* [Hardware Architecture](#hardware-architecture)
  * [Component Gallery](#component-gallery)
  * [Pin Interconnections](#pin-interconnections)
* [Software Implementation](#software-implementation)
* [Installation & Configuration](#installation--configuration)
* [System Results & Demonstrations](#system-results--demonstrations)
  * [Interactive Results Gallery](#interactive-results-gallery)
* [Performance Evaluation](#performance-evaluation)
* [Future Scope & Conclusion](#future-scope--conclusion)
* [Team & Credits](#team--credits)
* [References](#references)

---

## Project Overview
**Smart Talk** is an inclusive, non-wearable, and IoT-enabled assistive communication aid designed for non-verbal special children (e.g., children with autism, cerebral palsy, or speech impairments). The device translates simple, intuitive hand gestures into multiple formats—vocalized audio messages, LCD screen notifications, color-coded LED alerts, and wireless Bluetooth messages sent to a caretaker's mobile device—providing a voice to children who cannot express their basic needs verbally.

---

## Abstract
Communication is a vital part of human interaction, yet many non-verbal special children struggle to express their basic needs. To address this challenge, we propose Smart Talk, an inclusive and sensor-enabled assistive communication device designed to help children convey essential messages using simple gestures. The system integrates an **APDS-9960 gesture sensor** and an **ultrasonic sensor** to detect hand movements. When a gesture is recognized, the device processes the input using an **ESP32 microcontroller** and triggers outputs such as a predefined voice message through a **DF Player Mini**, an emoji with text on a **16x2 LCD display**, and alert indicators like **LEDs** and a **buzzer**. This combination allows caregivers to understand whether the child is hungry, thirsty, or in need of help. The system resets automatically after a brief period, awaiting the next input, ensuring smooth and repeated communication. Smart Talk is designed to be non-wearable, user-friendly, and affordable, making it suitable for use in schools, homes, and therapy centres. This project aims to enhance the quality of life for non-verbal children by offering them a voice through simple, reliable technology.

---

## Problem Statement
Non-verbal individuals, particularly children with developmental or neurological conditions, face immense difficulties in conveying fundamental daily requirements such as hunger, thirst, or discomfort. Traditional alternatives present significant barriers:
1. **Sign Language**: Requires specialized training for both the child and caretakers, which is often unfeasible.
2. **Wearable Assistive Gloves**: Bulky, uncomfortable for continuous wear, prone to sensor wear and tear, and expensive.
3. **Camera-Based Systems**: High computing complexity, costly, sensitive to ambient lighting, and lacking portability.

**Smart Talk** resolves these limitations by providing a stationary, non-wearable, multi-sensory feedback station that is cost-effective, portable, and reliable.

---

## Objectives
* **Provide an Intuitive Voice**: Enable non-verbal children to communicate critical daily needs (Hunger, Thirst, Help) through simple, natural hand movements.
* **Establish Proximity Screening**: Eliminate false gesture triggers by incorporating ultrasonic screening, ensuring actions are only registered when the child's hand is intentionally within a 3–10 cm zone.
* **Deliver Multi-Modal Output**: Alert caregivers through simultaneous visual (LCD text & color LEDs), audio (speaker speech playback & buzzer beeps), and IoT wireless notifications.
* **Design for Comfort and Portability**: Avoid wearable sensor gloves or complex camera arrays to maximize comfort, affordability, and ease of deployment.

---

## System Design

### Proposed Block Diagram
The following block diagram represents the overall system architecture, showing the interaction between the input sensors, processing unit, and output interfaces.

![Block Diagram](images/block-diagram.png)

* **Inputs**: APDS-9960 Gesture Sensor and HC-SR04 Ultrasonic Distance Sensor.
* **Core Controller**: ESP32 Microcontroller (handles logic processing and native Bluetooth Classic transmission).
* **Outputs**: 16x2 LCD (I2C), Green/Yellow/Red LEDs, Active Buzzer, and DFPlayer Mini with speaker.

---

### System Flowchart
The system operates on an event-driven loop that constantly checks proximity before allowing gesture translation.

![System Flowchart](images/flowchart.png)

1. **Initialization**: On boot, the ESP32 configures digital IOs, initializes I2C communication (for APDS9960 and LCD), opens Hardware Serial 2 (for DFPlayer), and starts the Bluetooth server.
2. **Ultrasonic Screen**: The sensor measures the distance of objects in front of the station.
3. **Gesture Wait**: If an object is detected between **3 cm and 10 cm**, the APDS9960 gesture engine is activated to check for hand movements.
4. **Gesture Interpretation**:
   * *Right Gesture* $\rightarrow$ "I'm Hungry" (Green LED + Vocal Speech Track 1 + Caretaker Bluetooth Msg).
   * *Left Gesture* $\rightarrow$ "I'm Thirsty" (Yellow LED + Vocal Speech Track 2 + Caretaker Bluetooth Msg).
   * *Random/Up Gesture* $\rightarrow$ "I Need Help" (Red LED + Buzzing Alarm + Vocal Speech Track 3 + Caretaker Bluetooth Msg).
5. **Cooldown**: The system enters a brief cooldown (2.5 seconds) to avoid duplicate readings and automatically resets all outputs for the next gesture.

---

## Hardware Architecture

### Component Gallery
The following gallery showcases the high-quality component photos extracted from the project report:

| **ESP32 Microcontroller** | **APDS9960 Gesture Sensor** | **HC-SR04 Ultrasonic Sensor** |
| :---: | :---: | :---: |
| ![ESP32](images/esp32.jpg) | ![APDS9960](images/apds9960.jpg) | ![Ultrasonic Sensor](images/ultrasonic.jpg) |
| Core 32-bit dual-core processor with onboard Bluetooth. | Recognizes Left, Right, Up, and Down gesture vectors. | Screens proximity (3-10 cm) to prevent false triggers. |

| **16x2 LCD Display with I2C** | **DFPlayer Mini MP3 Player** | **Existing Wearable Setup** |
| :---: | :---: | :---: |
| ![LCD](images/lcd.jpg) | ![DFPlayer](images/dfplayer.jpg) | ![Hardware Setup](images/hardware-setup.jpg) |
| Renders descriptive text requests clearly. | Decodes vocal tracks from MicroSD and drives the speaker. | Shows the comparison wearable glove model. |

---

### Pin Interconnections
A consolidated summary of the physical wiring layout is detailed below. For step-by-step schematics, refer to [code/wiring/README.md](file:///c:/Users/MIDHUNESH/OneDrive/Midhun%20github/3rd%20yr%20project/code/wiring/README.md).

| Module Name | Pin Name | ESP32 GPIO / Pin | Operating Voltage |
| :--- | :--- | :--- | :--- |
| **Common I2C Bus** | SDA | **GPIO 21** | 3.3V / 5V |
| | SCL | **GPIO 22** | 3.3V / 5V |
| **HC-SR04 Ultrasonic** | Trig | **GPIO 12** | 5V |
| | Echo | **GPIO 13** | 5V (Use level shifter or divider) |
| **DFPlayer Mini** | RX | **GPIO 17 (TX2)** | 5V (Use 1k&ohm; series resistor) |
| | TX | **GPIO 16 (RX2)** | 5V |
| **Active Buzzer** | Positive | **GPIO 5** | 3.3V |
| **LED Indicators** | Green (Hungry) | **GPIO 4** | 3.3V |
| | Yellow (Thirsty) | **GPIO 2** | 3.3V |
| | Red (Help) | **GPIO 15** | 3.3V |

---

## Software Implementation
The firmware is written in C++ using the Arduino framework, optimized for the ESP32. It utilizes:
* **`BluetoothSerial`** for Classic Bluetooth SPP (Serial Port Profile) client transmission.
* **`Adafruit_APDS9960`** for gesture direction extraction over I2C.
* **`LiquidCrystal_I2C`** to write request labels to the 16x2 LCD screen.
* **`DFRobotDFPlayerMini`** for serial communications (9600 baud) commanding the MP3 voice playback.

The fully documented source code can be reviewed in [code/SmartTalk.ino](file:///c:/Users/MIDHUNESH/OneDrive/Midhun%20github/3rd%20yr%20project/code/SmartTalk.ino).

---

## Installation & Configuration
To set up the development environment and upload the code:

### 1. Arduino IDE Setup
1. Download and install the [Arduino IDE](https://www.arduino.cc/en/software).
2. Go to `File` $\rightarrow$ `Preferences`.
3. Add the following URL to the **Additional Boards Manager URLs**:
   ```text
   https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
   ```
4. Navigate to `Tools` $\rightarrow$ `Board` $\rightarrow$ `Boards Manager...`, search for `esp32`, and install the official package by **Expressif Systems**.

### 2. Dependency Installation
Refer to [code/libraries/README.md](file:///c:/Users/MIDHUNESH/OneDrive/Midhun%20github/3rd%20yr%20project/code/libraries/README.md) to install the necessary libraries (`Adafruit APDS9960`, `LiquidCrystal I2C`, and `DFRobotDFPlayerMini`) via the Library Manager.

### 3. SD Card Setup
1. Format a MicroSD card to **FAT16** or **FAT32**.
2. Create a folder named `mp3` in the root directory.
3. Save the following audio voice clips inside the `mp3` folder:
   * `0001.mp3`: *"I am hungry, please give me food."*
   * `0002.mp3`: *"I am thirsty, please give me water."*
   * `0003.mp3`: *"I need help, please come here."*
4. Insert the card into the DFPlayer Mini slot.

### 4. Uploading Code
1. Connect the ESP32 to your PC using a Micro-USB or USB-C cable.
2. Select your board (`ESP32 Dev Module`) and the correct COM Port under `Tools`.
3. Open `code/SmartTalk.ino` and click **Upload**.

---

## System Results & Demonstrations

The system was tested extensively with different hand gestures. Below are the visual demonstrations of the results:

### Interactive Results Gallery

<details>
<summary><b>📷 View Result Images (Click to Expand)</b></summary>

### 1. LCD Screen Output
![LCD Output](images/lcd-output.jpg)
* **Description**: Shows the close-up of the 16x2 I2C LCD screen. When a right-hand gesture is detected, the display prints "I'm Hungry". For a left-hand movement, it displays "I'm Thirsty", and for random/up movements, it displays "I Need Help".

### 2. Breadboard Prototype
![Prototype Setup](images/prototype.jpg)
* **Description**: The fully connected prototype layout mounted on a breadboard. This setup was used during the initial hardware validation phase to test component communication over I2C and Serial interfaces.

### 3. Gesture Detection Demo
![Gesture Detection](images/gesture-demo.jpg)
* **Description**: Shows a user performing hand gestures within the screened 3–10 cm range of the APDS9960 gesture sensor, triggering the appropriate visual, audio, and Bluetooth alerts.

### 4. Bluetooth Caretaker Notification
![Bluetooth Output](images/bluetooth-output.jpg)
* **Description**: Screenshot of the *Serial Bluetooth Terminal* mobile application on the caretaker's phone, showing real-time notifications received wirelessly ("I'm Hungry", "I'm Thirsty", "I Need Help") from the ESP32.

### 5. Cased Working Model
![Working Model](images/working-model.jpg)
* **Description**: The final, compact working prototype housed inside a protective plastic enclosure box. The cased model provides a robust, portable, and child-safe physical form factor for deployability.

</details>

---

## Performance Evaluation

The performance of the proposed **Smart Talk** system was compared with existing wearable glove-based setups to evaluate accuracy, response latency, reliability, complexity, and comfort.

### Performance Comparison Table

| Performance Metric | Existing Wearable Gloves | Proposed Smart Talk System |
| :--- | :---: | :---: |
| **Gesture Recognition Accuracy** | 80% | **95%** |
| **Response Time** | 3 – 5 seconds | **1 – 2 seconds** |
| **System Reliability** | Moderate (Wearable wear/tear) | **High (Solid-state non-wearable)** |
| **Hardware Complexity** | High (Bulk wiring on glove) | **Low (Compact sensor array)** |
| **Communication Outputs** | Limited (Text or buzzer only) | **LCD text, voice playback, LEDs, buzzer, and Bluetooth** |
| **User Comfort** | Moderate (Requires wearing glove) | **High (Non-wearable, stationary unit)** |

---

## Future Scope & Conclusion

### Conclusion
The **Smart Talk** system was successfully designed, implemented, and validated as a functional assistive communication aid. By pairing an APDS9960 gesture sensor with an ultrasonic proximity screen, the system achieves a **95% accuracy rate** in gesture translation, responding within **1–2 seconds**. The device delivers multiple, concurrent feedback responses (LCD screen, speech audio, LED lights, buzzer, and Bluetooth), offering non-verbal children a simple, reliable, and affordable voice to communicate critical daily needs.

### Future Scope
* **Cloud Integration (IoT)**: Replace Classic Bluetooth with ESP32 Wi-Fi and MQTT protocols to send notifications to caretakers over the Internet (e.g., via AWS IoT, Blynk, or Telegram bot).
* **Machine Learning**: Implement Edge Impulse / TinyML on the ESP32 to train custom, complex gesture recognition models tailored to a child's specific motor capabilities.
* **Expanded Vocabulary**: Increase the number of recognized gestures (up, down, forward, backward, swipe) to support a larger library of phrases and requests.
* **Enclosure Miniaturization**: Redesign the housing case as a smaller, wall-mountable or wheelchair-attachable modular unit.

---

## Team & Credits

### Developers (ECE Batch 2026)
* **Kiruthika. K. R** (Reg No: 710723106050) - *Hardware Integration & Schematics*
* **Manoj. S** (Reg No: 710723106058) - *Asset Sourcing & Documentation*
* **Midhunesh. R** (Reg No: 710723106060) - *Firmware Development & IoT Configuration*

### Project Supervisor
* **Mrs. S. Anbumani, M.E., (Ph.D.)**  
  Assistant Professor, Department of Electronics and Communication Engineering,  
  Dr. N.G.P. Institute of Technology, Coimbatore.

### Academic Acknowledgements
* **Dr. N. Chandrasekharan, M.E., Ph.D.** (Professor & Head of ECE Department)
* **Dr. K. Sakthisudhan, M.E., Ph.D.** (Mini-project Coordinator)
* **Dr. S. U. Prabha, M.E., Ph.D.** (Principal, Dr. N.G.P. IT)

---

## References
1. Pradhan, A., Mehta, K., & Findlater, L. (2018). *"Accessibility Came by Accident" Use of IPAs by People with Disabilities.* ACM CHI Conference.
2. Monti, L., & Delnevo, G. (2018). *On improving GlovePi: Towards communication among deaf-blind users.* IEEE CCNC.
3. Qiu, S., An, P., Hu, J., Han, T., & Rauterberg, M. (2020). *Understanding visually impaired people's experiences of social signal perception.* Universal Access in the Info Society.
4. Krishna Chaitanya, N., et al. (2023). *The Hand Glove Enabling Voice and Text Communication.* Springer Soft Computing.
5. Bai, M. K., Rohith, K., Srikanth, K., & Kumar, N. Y. (2025). *Speaking System for Dumb People Using Hand Gestures.* Journal on Electronic and Automation Engineering.

---

## Contact Information
For questions, academic inquiries, or industrial collaboration, feel free to contact:
* **Midhunesh R**: [midhunesh.ece@gmail.com](mailto:midhunesh.ece@gmail.com) | [GitHub Profile](https://github.com/MidhuneshR)
* **Department Email**: [ece@drngpit.ac.in](mailto:ece@drngpit.ac.in)
* **Institution Portal**: [Dr. N.G.P. Institute of Technology](https://www.drngpit.ac.in)
