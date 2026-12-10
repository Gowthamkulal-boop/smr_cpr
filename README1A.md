
# Smart CPR Glove Using FSR Sensor

**Team Name:** Echo Waves

## 1. Introduction

The Smart CPR Glove is an educational prototype designed to demonstrate pressure sensing and compression counting during CPR training.

It uses an FSR pressure sensor and ESP32-C3 microcontroller to collect sensor readings.

## 2. Objectives

- Monitor pressure sensor readings.
- Count compressions.
- Provide feedback using LEDs and buzzer.
- Display information on an OLED.
- Display readings through a web dashboard.
- Explore remote monitoring using Firebase.

## 3. Hardware Components

- ESP32-C3 SuperMini
- FSR Pressure Sensor
- RGB LEDs
- Buzzer
- OLED Display
- CPR Glove

## 4. Software and Technologies

- Arduino IDE
- HTML, CSS and JavaScript
- GitHub Pages
- Firebase Realtime Database

## 5. Project Files

| File | Description |
|---|---|
| index.html | Web monitoring dashboard |
| HACH.ino | ESP32-C3 Arduino firmware |
| README.md | Project documentation |

## 6. Website Features

- Pressure reading display
- Compression count display
- Session status
- Pressure graph
- Firebase data reading

## 7. Working Principle

The FSR sensor detects applied pressure. The ESP32-C3 processes the sensor readings and controls the connected output components.

The web dashboard reads the available data from Firebase and displays it to the user.

## 8. Future Enhancements

- Real-time ESP32 to Firebase communication
- Mobile monitoring
- Session history and analytics
- Website notifications
- SMS notification integration

## 9. Team

**Echo Waves**

## 10. Safety Note

This project is an educational prototype and is not a certified medical device or emergency response system.
