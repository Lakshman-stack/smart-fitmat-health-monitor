# Smart FitMat System using Arduino

## 📌 Project Overview

This project is a Smart Fitness Mat system that monitors user health parameters such as temperature, heart rate, and activity duration using sensors and displays the data on an LCD.

---

## 🎯 Objectives

* Monitor body temperature
* Measure heart rate (BPM)
* Track user activity (Yoga time)
* Allow user input (Age & Weight)
* Provide alerts using buzzer

---

## 🧰 Components Used

* Arduino UNO
* LCD 16x2 Display
* Heartbeat Sensor
* Temperature Sensor (LM35 / Module)
* Pressure Sensor
* Push Buttons (3)
* Buzzer
* ESP8266 (optional for cloud)

---

## 🔌 Pin Configuration

| Component          | Pin         |
| ------------------ | ----------- |
| LCD                | 9,8,7,6,5,4 |
| Temperature Sensor | A0          |
| Pressure Sensor    | A1          |
| Age Button         | A3          |
| Weight Button      | A4          |
| Select Button      | A5          |
| Heartbeat Sensor   | D2          |
| Buzzer             | D3          |

---

## ⚙️ Working Principle

* Sensors collect data continuously
* Timer interrupt manages real-time processing
* Buttons allow user input (Age, Weight, Select)
* LCD displays all parameters
* Buzzer alerts for abnormal conditions

---

## 🔊 Buzzer Conditions

* Short beep when Select button is pressed
* Continuous beep when heart rate is abnormal

---

## 📟 Features

* Real-time monitoring
* User interaction via buttons
* LCD display interface
* AI mode activation (future enhancement)

---

## 🧪 Results

* Temperature displayed correctly after calibration
* Heart rate calculated in BPM
* Activity time tracked using pressure sensor

---

## 🚀 Future Scope

* Cloud integration using ESP8266
* Mobile app monitoring
* AI-based health prediction

---

## 👨‍💻 Author

Lakshman Gowda H K

---
## 🎥 Demo Video
[Watch Demo](https://drive.google.com/file/d/1s7Y_9TMO8Ja31QpMdT9q7WyUxPEXUj0l/view?usp=sharing)
