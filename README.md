Debris Flow Early Detection System
Project Overview
The Debris Flow Early Detection System is an Arduino-based monitoring system designed to identify environmental conditions that may indicate a potential debris flow or slope instability.
Objectives
- Monitor rainfall conditions.
- Measure soil moisture.
- Detect ground vibrations.
- Monitor movement using an MPU6050 accelerometer.
- Generate warning alerts using LEDs and a buzzer.
Components Used
- Arduino UNO
- Rain Sensor
- Soil Moisture Sensor
- SW-420 Vibration Sensor
- MPU6050 Accelerometer
- HC-SR04 Ultrasonic Sensor
- Green, Yellow and Red LEDs
- Buzzer
Working Principle
The sensors collect environmental readings and send them to the Arduino UNO. The Arduino processes the readings and indicates normal, warning or danger conditions through LEDs and a buzzer according to programmed thresholds.
Output
- Green LED – Normal condition
- Yellow LED – Warning condition
- Red LED – Danger condition
- Buzzer – Audio alert
Technologies Used
- Arduino UNO
- Arduino IDE
- Embedded C/C++
Future Improvements
- Wireless monitoring
- Remote alert notifications
- Data logging and analysis
