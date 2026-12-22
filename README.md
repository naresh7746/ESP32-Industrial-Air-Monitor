# ESP32-Industrial-Air-Monitor
ESP32-based industrial air pollution monitoring prototype using MQ-2 sensor, LCD, LED and buzzer

ESP32 Industrial Air Pollution Monitoring System

Project Overview

This project is an ESP32-based industrial air pollution monitoring prototype using an MQ-2 gas sensor.

It monitors sensor readings and provides an alert through an LED, buzzer and LCD when the reading exceeds a predefined threshold.

Components Used

- ESP32 Development Board
- MQ-2 Gas Sensor
- 16x2 I2C LCD
- LED
- Buzzer
- Jumper Wires

Working Principle

1. The MQ-2 sensor reads smoke and certain combustible gas responses.
2. ESP32 reads the analog sensor value every 1 second.
3. The reading is compared with predefined thresholds.
4. If the reading reaches the high threshold, the LED and buzzer turn ON.
5. The LCD displays the sensor reading and pollution alert.
6. When the reading falls to the safe threshold, the LED and buzzer turn OFF.

Pin Connections

Component| ESP32 GPIO
MQ-2 AO| GPIO 34
LCD SDA| GPIO 21
LCD SCL| GPIO 22
LED| GPIO 18
Buzzer| GPIO 19

Sensor Reading Interval

1 second (1000 milliseconds).

Software Used

- Arduino IDE
- Wokwi Simulator
- ESP32 Arduino Core

How to Run

1. Open the Wokwi project.
2. Run the ESP32 simulation.
3. Adjust the simulated gas sensor reading.
4. Observe the LCD, LED and buzzer response.

Project Files

- "smoke_monitor.ino" – ESP32 source code.
- "wiring_diagram.png" – Circuit wiring diagram.
- "README.md" – Project documentation.

Limitations

The MQ-2 is a smoke and combustible-gas response sensor. It does not directly measure PM2.5, PM10, SO2, NOx or CO2. The configured thresholds are demonstration values, not certified industrial pollution limits.