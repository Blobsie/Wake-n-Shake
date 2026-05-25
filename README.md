# Wake-n-Shake: Smart Alarm Clock System ⏰🛌

A hardware-software co-designed smart alarm clock system built on the **ARM Mbed OS** platform using the **STM32 Nucleo-F439ZI** microcontroller. Developed as a final project for the Microcontrollers (MCP201) course at FPT University.

## 🌟 Overview

The **Wake-n-Shake** system is designed to solve a common modern problem: traditional alarm clocks that are too easy to snooze or ignore. Instead of relying solely on repetitive sound, this system integrates multiple physical modalities—**shaking/flipping the blanket**, **flashing bright LEDs**, **ringing a buzzer**, and **turning on a physical room lamp**—to actively force the user out of bed. 

The alarm triggers dynamically when natural morning light (measured via a light sensor) exceeds a user-configured threshold, or when manually activated. The alarm will continue to ring and shake until the user physically sits up or gets out of bed, ensuring high waking reliability.

---

## 🛠️ System Features

*   **Multi-Sensory Alerting:** Simutaneously activates a buzzer (audio), flashing LEDs (visual), a desk lamp (ambient light), and a servo motor mechanism (physical motion) to shake or flip the blanket.
*   **Dynamic LDR Sensing:** Reads analog values from a Light Dependent Resistor (LDR) in real-time, mapping ambient light levels from $0\%$ to $100\%$.
*   **Automated Lamp Control:** Integrated relay circuit automatically powers a $220\text{V}$ room lamp when the alarm is triggered.
*   **Local LCD Interface:** I2C-driven 16x2 character LCD displays real-time ambient light percentage and alarm status (Lamp ON/OFF).
*   **Dual-LED Warning:** Primary warning LED syncs with the alarm buzzer, while a secondary high-intensity warning LED lights up when flashlight/direct sun is detected.
*   **High Performance Core:** Developed on Mbed OS utilizing PWM signals and multi-threaded sleep control on the ARM Cortex-M4 architecture.

---

## 📐 Hardware Architecture & Pin Map

The system utilizes the **STM32 Nucleo-F439ZI** board as the master processor, running on a $5\text{V}$ bus power supply.

| Peripheral / Component | Pin Name (Nucleo) | Type | Purpose |
|---|---|---|---|
| **LDR Light Sensor** | `A0` | Analog Input | Reads ambient light levels ($0\text{V}$ to $3.3\text{V}$) |
| **I2C 16x2 LCD** | `D14` (SDA) / `D15` (SCL) | I2C Protocol | Displays system status and light level |
| **Piezo Buzzer** | `D3` | Digital Output | Emits loud alarm sounds |
| **5V Relay Module** | `D4` | Digital Output | Controls high-voltage desk lamp |
| **SG90 Servo Motor** | `D5` | PWM Output | Actuates blanket shaking mechanism ($50\text{Hz}$) |
| **Alarm LED (Red)** | `D6` | Digital Output | Primary flashing indicator |
| **High Light LED (Yellow)**| `D7` | Digital Output | Secondary bright-light indicator |

---

## 🔄 Block Diagram & Operational Logic

```mermaid
graph TD
    A[Start System] --> B[Initialize I/O & LCD]
    B --> C[Read LDR Sensor A0]
    C --> D[Calculate Light Value 0-100%]
    D --> E{Light Value > Threshold 40%?}
    
    E -- Yes [Alarm Active] --> F[Turn ON Lamp Relay]
    E -- Yes [Alarm Active] --> G[Flash Indicator LED 1]
    E -- Yes [Alarm Active] --> H[Set Servo to 180 deg]
    E -- Yes [Alarm Active] --> I[Enable Buzzer]
    
    E -- No [Alarm Idle] --> J[Turn OFF Lamp Relay]
    E -- No [Alarm Idle] --> K[Turn OFF Indicator LED 1]
    E -- No [Alarm Idle] --> L[Set Servo to 0 deg]
    E -- No [Alarm Idle] --> M[Disable Buzzer]
    
    F & G & H & I & J & K & L & M --> N[Update 16x2 LCD Display]
    N --> O[Delay 500ms]
    O --> C
```

---

## 💻 Source Code Structure

The source code is located in the [src/main.cpp](src/main.cpp) file. Key modules include:
1.  **I2C LCD Driver:** Native low-level I2C commands configured for the `PCF8574` expander on a 16x2 screen.
2.  **PWM Servo Controller:** Configures a $20\text{ms}$ ($50\text{Hz}$) PWM period, driving a $0.6\text{ms}$ pulse for $0^\circ$ and a $2.4\text{ms}$ pulse for $180^\circ$.
3.  **Sensor Mapping Logic:** Smooths out raw analog values and implements hysteresis logic to avoid alarm bouncing.

---

## 👥 Authors

This project was developed by Group 4 of class **IC2007** (Semiconductor Manufacturing Technology major) at FPT University:
*   **Nguyen Duc Duy** - Lead Hardware Integrator & Embedded Firmware Developer
*   Nguyen Thanh Lam
*   Phan Tran Duy Khuong
*   Pham Huu Quoc Khang
*   Do Quang Viet Bach
