# Vehicle Fault Detection and Logging System (VFDLS)
### Dual ECU Design using ATmega32 (8 MHz)

---

## Overview
The **Vehicle Fault Detection and Logging System (VFDLS)** is a modular embedded system that continuously monitors vehicle subsystems, detects faults, logs diagnostic codes, and provides a driver interface through a secondary ECU.  
It demonstrates **multi-MCU communication**, **sensor fusion**, and **modular driver design** using **bare-metal C** on **ATmega32**.

---

## System Architecture

### 1. HMI ECU (ATmega32 #1)
**Role:** Human-Machine Interface  
**Purpose:** Display data, collect user commands, and communicate with the Control ECU.  

**Connected Modules:**
- 4×4 **Keypad** for command input  
- 4×16 **LCD** for displaying system information  
- **UART** for communication with the Control ECU  
- **Timer1** for timed message screens  

**Main Functions:**
- Show main menu  
- Send commands to start/stop monitoring  
- Request live or stored fault data  
- Display temperature, distance, and fault logs  

---

### 2. Control ECU (ATmega32 #2)
**Role:** Core System Controller  
**Purpose:** Sensor reading, fault detection, motor control, and data logging.  

**Connected Modules:**
- **LM35** temperature sensor (ADC)  
- **Ultrasonic sensor** (ICU)  
- **DC Motors** for windows  
- **Buttons** for manual window control  
- **24C16 EEPROM** (I2C/TWI) for fault logging  
- **UART** for data exchange with HMI ECU  

**Subsystems and Fault Detection:**

| Subsystem | Function | Fault Trigger | DTC Code |
|------------|-----------|---------------|-----------|
| Ultrasonic Sensor | Measures obstacle distance | Distance < 10 cm | `P001` |
| LM35 Sensor | Measures engine temperature | Temperature > 90 °C | `P002` |
| DC Motors | Controls windows | — | — |

---

## UART Communication Protocol

### HMI → Control ECU
| Command | Description |
|----------|--------------|
| `"Start Monitoring"` | Activates sensors and motors |
| `"Send Live Sensor Values"` | Requests real-time data |
| `"Retrieve Faults"` | Requests stored DTCs |
| `"Stop Monitoring"` | Stops monitoring |

### Control ECU → HMI
| Data | Description |
|------|-------------|
| `Temperature, Distance, Window States` | Live sensor data |
| `Stored DTCs` | Fault history |

---

## Folder Structure

```bash
FinalProject_SED/
│
├── APP/                        # Application Layer
│   ├── HMI/                    # LCD, Keypad, Menu, UART Commands
│   └── Control/                # Fault detection, EEPROM logging
│
├── HAL/                        # Hardware Abstraction Layer
│   ├── motor.c/.h
│   ├── lm35_sensor.c/.h
│   ├── ultrasonic.c/.h
│   ├── external_eeprom.c/.h
│   ├── button.c/.h
│   └── lcd.c/.h
│
├── MCAL/                       # Microcontroller Abstraction Layer
│   ├── adc.c/.h
│   ├── gpio.c/.h
│   ├── uart.c/.h
│   ├── timer.c/.h
│   ├── twi.c/.h
│   ├── icu.c/.h
│   └── pwm.c/.h
│
├── CONFIG/                     # User Configurations
│   ├── std_types.h
│   └── common_macros.h
│
├── main.c                  # HMI ECU main application
├── main.c              # Control ECU main application
