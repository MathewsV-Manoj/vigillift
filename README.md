# VigilLift — Elevator Safety Monitoring System

A real-time elevator safety monitoring system built on the MYOSA ESP32 platform. VigilLift uses multi-sensor fusion to detect dangerous elevator conditions — free fall, sudden stops, door obstructions and abnormal vibration — and streams live telemetry to a web dashboard for monitoring and predictive maintenance. Developed for the **MYOSA 5.0 innovation event** (IEEE Sensors Council affiliated).

## Problem

Elevator faults often go undetected until failure. Mechanical issues such as free-fall events, abrupt braking, door obstructions and progressive vibration usually give measurable early warning signals, but conventional elevators expose none of this data. VigilLift adds a low-cost sensor node that makes these signals observable in real time.

## How it works

The ESP32 node samples three sensors continuously and applies threshold and pattern logic to classify the elevator's state, then pushes the results to a live dashboard over Wi-Fi.

| Condition | Detected using | Signal |
| --- | --- | --- |
| Free fall | MPU6050 accelerometer | Sustained downward acceleration toward 0 g |
| Sudden stop | MPU6050 accelerometer | Sharp deceleration spike |
| Door obstruction | APDS9960 proximity | Object within proximity threshold |
| Irregular vibration | MPU6050 gyro / accel | Abnormal vibration pattern over time |
| Altitude / floor motion | BMP180 barometric | Pressure-derived altitude change |

## Sensors and hardware

ESP32 (MYOSA ecosystem) as controller and Wi-Fi, MPU6050 6-axis accelerometer and gyroscope, BMP180 barometric pressure and altitude sensor, APDS9960 proximity sensor, and an SSD1306 OLED for on-device status.

## Dashboard

A browser-based dashboard shows acceleration, altitude, temperature, live alerts and system status in real time, charted with Chart.js. It supports event logging for post-incident review and vibration-trend tracking for predictive maintenance.

## Tech stack

ESP32, Arduino / C++, HTML, CSS, JavaScript, Chart.js. Sensors: MPU6050, BMP180, APDS9960, SSD1306 OLED.

## Getting started

Required Arduino libraries are Adafruit MPU6050, Adafruit BMP280, Adafruit SSD1306, Adafruit GFX and Wire.

Wire the MPU6050, BMP180 and APDS9960 to the MYOSA ESP32 over I2C. Open `vigillift.ino` in the Arduino IDE and install the libraries above. Set your Wi-Fi credentials in the sketch, then flash the ESP32 over USB-C. Open the OLED readout and the dashboard served by the node, then simulate elevator events to observe detection and logging.

## Repository structure



## Repository structure

The repository contains `vigillift.ino` (the ESP32 firmware), `vigillift-demo.mp4` (a demonstration video), and `assets/images/vigillift/` (hardware and dashboard photos).

## Team

Built by Mathews V Manoj, Jordan Noby Eralil, George Amal Renju and Deon Lukose Shince for MYOSA 5.0.
