# JSON Meter Data Serializer (Embedded-Friendly)

## Overview
This project implements a lightweight, embedded-oriented C library that serializes structured
meter measurement data into a fixed JSON format.  
It is designed to simulate a part of a smart-meter / w-M-Bus data pipeline, focusing purely on
data modeling and JSON serialization.

No radio communication, encryption, OMS, or hardware interaction is included.

---

## Platform & Language
- **Language:** C
- **Platform:** Desktop (console-based), written in an embedded-friendly style

**Justification:**  
The implementation avoids dynamic memory allocation, uses fixed-size buffers,
and does not rely on external libraries, making it suitable for embedded firmware
environments such as STM32 or ESP32.

---

## Project Structure
