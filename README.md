ESP32 Smart Environmental Monitoring System

Project Overview

An ESP32-based IoT environmental monitoring prototype designed to monitor temperature and humidity, analyze environmental conditions, and provide real-time alerts and cloud-based visualization.

Key Features

- Real-time temperature and humidity monitoring
- Finite State Machine (FSM)
- Non-blocking sensor scheduling using millis()
- Circular buffer for the last 10 measurements
- Moving average filtering
- Hysteresis-based state transitions
- Dynamic risk scoring (0–100)
- LED and buzzer notifications
- ThingSpeak IoT integration
- Real-time monitoring dashboard

System Architecture

DHT22 Sensor → ESP32 → Data Processing → Risk Analysis → Alert System & ThingSpeak Dashboard

Hardware Components

Component| Quantity
ESP32 DevKit| 1
DHT22 Sensor| 1
Red LED| 1
Yellow LED| 1
Green LED| 1
220Ω Resistor| 3
Buzzer| 1

GPIO Configuration

Component| GPIO
DHT22| 13
Red LED| 14
Yellow LED| 26
Green LED| 25
Buzzer| 27

Algorithms

Circular Buffer

Stores the last 10 valid sensor measurements using fixed-size memory.

Moving Average

Reduces the effect of short-term sensor fluctuations.

Hysteresis

Prevents frequent state transitions when temperature fluctuates near threshold values.

Risk Scoring

Calculates a heuristic environmental risk score based on current temperature, average temperature, humidity, and temperature deviation.

Simulation Test Results

Temperature| System State| Output
25°C| NORMAL| Green LED
30°C| WARNING| Yellow LED
36°C| CRITICAL| Red LED + Buzzer
34°C| CRITICAL| Red LED + Buzzer
33°C| WARNING| Yellow LED
27°C| WARNING| Yellow LED
26°C| NORMAL| Green LED

IoT Dashboard

The system transmits six parameters to ThingSpeak:

- Current temperature
- Current humidity
- Average temperature
- Average humidity
- Risk score
- System state

Technologies Used

- C++
- Arduino Framework
- ESP32
- Wokwi Simulator
- ThingSpeak
- Wi-Fi
- Embedded Systems
- Internet of Things (IoT)

Getting Started

1. Open the project in Wokwi.
2. Install the required libraries listed in libraries.txt.
3. Create a ThingSpeak channel with six fields.
4. Configure your own Channel ID and Write API Key.
5. Start the simulation.

Never publish your personal API keys.

Current Limitations

- Tested in simulation, not yet on physical hardware.
- Risk scoring is heuristic and has not been scientifically validated.
- Secure HTTPS communication is planned for a future version.

Future Improvements

- Physical hardware implementation
- Secure HTTPS communication
- Advanced sensor fault detection
- Historical data analysis
- Adaptive environmental risk assessment

Project Status

Functional simulation prototype with tested sensor processing, state transitions, alert mechanisms, and IoT data transmission.

---

## ThingSpeak Dashboard

Real-time visualization of environmental measurements, risk scores, and system states collected during Wokwi simulation tests.

### Environmental Monitoring

| Temperature Monitor | Humidity Monitor |
| :---: | :---: |
| ![Temperature](screenshots/temperature_gauge.jpg) | ![Humidity](screenshots/humidity_gauge.jpg) |

### Environmental Risk Score

![Risk Gauge](screenshots/risk_gauge.jpg)

### System State Indicators

| Normal | Warning | Critical |
| :---: | :---: | :---: |
| ![Normal](screenshots/normal_state.jpg) | ![Warning](screenshots/warning_state.jpg) | ![Critical](screenshots/critical_state.jpg) |

The screenshots show the system in its CRITICAL state, with the normal and warning indicators inactive.

### Real-Time Sensor Data

| Temperature | Humidity |
| :---: | :---: |
| ![Temperature Graph](screenshots/temperature.jpg) | ![Humidity Graph](screenshots/humidity.jpg) |

### Moving Average Analysis

| Average Temperature | Average Humidity |
| :---: | :---: |
| ![Average Temperature](screenshots/average_temperature.jpg) | ![Average Humidity](screenshots/average_humidity.jpg) |

### Risk and State Analysis

| Risk Score | Machine State |
| :---: | :---: |
| ![Risk Score](screenshots/risk_score.jpg) | ![Machine State](screenshots/machine_state.jpg) |

**Machine State Definitions:**

- 0: NORMAL
- 1: WARNING
- 2: CRITICAL
- 3: SENSOR_ERROR

---

