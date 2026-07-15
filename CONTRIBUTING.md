# Contributing to Smart Talk

Thank you for your interest in contributing to **Smart Talk**! We welcome contributions from developers, embedded systems engineers, educators, and anyone passionate about assistive technology.

Here is a guide on how you can contribute:

## How to Contribute

### 1. Reporting Bugs
* Check the existing issues (if any) before creating a new one.
* Clearly describe the issue, including steps to reproduce, the hardware board you are using, and the library versions installed.
* Provide serial logs or screenshots if applicable.

### 2. Suggesting Enhancements
* We welcome suggestions for new gestures, hardware sensors, and integration options (like Wi-Fi, LoRa, or custom mobile apps).
* Explain the use case and how it benefits non-verbal children.

### 3. Submitting Pull Requests
* **Fork** the repository and create a new branch from `main`.
* Keep the code styling clean, functional, and heavily commented.
* If you are modifying the pinout configuration, update `code/wiring/README.md`.
* Ensure the code compiles in the Arduino IDE (or Arduino CLI) before submitting.
* Write a clear PR description detailing what has changed.

## Development Checklist

- [ ] Target Board: ESP32 Dev Module (ESP-WROOM-32)
- [ ] Code formatted with standard indentation
- [ ] All external dependencies documented in `code/libraries/README.md`
- [ ] No hardcoded configuration parameters in the main logic (use `#define` or constants)

We appreciate your support in making assistive technologies more accessible!
