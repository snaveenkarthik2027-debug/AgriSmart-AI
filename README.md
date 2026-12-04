# AgriSmart AI: Edge-First Precision Irrigation & Crop Diagnostic System

**Smart India Hackathon (SIH) 2026 | Problem Statement ID: SIH26180**  
*Developed by Team Agri Architects — PSG College of Technology*

---

## Overview
**AgriSmart AI** is a rugged, low-cost smart agriculture assistant designed for Indian smallholder farmers. It combines autonomous edge-first precision irrigation, dielectric soil moisture sensing, microclimate monitoring, and AI-assisted leaf disease diagnostics under a unit Bill of Materials (BOM) cost of **~₹1,800**.

### Key Features
* **Offline Edge Autonomy:** Local hysteresis thresholding on the ESP32 controls the 5V irrigation relay autonomously even during rural internet outages.
* **Anti-Corrosion Sensing:** Uses a capacitive soil moisture sensor (v1.2) instead of resistive probes to prevent galvanic corrosion in wet soil.
* **Low-Bandwidth Telemetry:** Publishes real-time soil moisture (ADC), temperature, and humidity feeds via MQTT to Adafruit IO.
* **Zero-Tech Literacy Advisory:** Designed to deliver actionable regional language audio alerts and WhatsApp notifications instead of complex technical graphs.
* **Leaf Disease Diagnostics:** Pairs soil telemetry with computer vision leaf scanning (TensorFlow Lite) to detect blights and nutrient deficiencies early.

---

## Hardware Pinout & Wiring

| Component | ESP32 Pin | Function |
| :--- | :--- | :--- |
| **Capacitive Soil Moisture Sensor v1.2** | `GPIO 34` (ADC) | Reads soil hydration levels (`> 2500` triggers pump) |
| **DHT11 Sensor** | `GPIO 4` | Monitors ambient temperature (°C) and humidity (%) |
| **5V Optocoupler Relay Module** | `GPIO 26` | Actuates irrigation pump ON/OFF |

---

## Setup & Deployment
1. Install **Arduino IDE** with the **ESP32 Board Manager** package.
2. Install required libraries via Library Manager:
   * `Adafruit MQTT Library`
   * `DHT sensor library` (by Adafruit)
3. Open `agrismart_esp32.ino` and configure your credentials:
   ```cpp
   #define WLAN_SSID       "YOUR_2.4GHZ_WIFI_SSID"
   #define WLAN_PASS       "YOUR_WIFI_PASSWORD"
   #define AIO_USERNAME    "YOUR_ADAFRUIT_USERNAME"
   #define AIO_KEY         "YOUR_ADAFRUIT_AIO_KEY"
