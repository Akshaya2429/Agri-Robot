# 🌱 Agri-Bot – Smart Agriculture Robot

Agri-Bot is a smart agriculture robot designed for wireless manual control and sensor-based automatic irrigation.

## 🎯 Objective

The robot is designed to:

- Be wirelessly controlled using a mobile application
- Navigate through a field or test area
- Monitor soil moisture
- Automatically water plants when soil moisture falls below a predefined threshold
- Support both manual control and sensor-based automation

## 📝 Problem Statement

Agriculture faces challenges such as inefficient water usage, lack of real-time soil monitoring, and labor-intensive irrigation. Traditional irrigation can result in overwatering or underwatering, water wastage, reduced crop yield, and increased operational cost.

Agri-Bot provides a smart, low-cost approach for monitoring soil conditions and managing irrigation while reducing manual intervention.


## ⚙️ Operating Modes

### 1. Manual Mode – Bluetooth Control

The user controls the robot from a mobile application.

**Supported operations:**

- Forward
- Backward
- Left
- Right
- Stop
- Water pump ON/OFF

**Control flow:**

```text
Mobile App
    ↓
HC-05 Bluetooth
    ↓
Arduino
    ↓
Command Processing
    ↓
L298N Motor Driver
    ↓
DC Motors
    ↓
Robot Movement
```

### 2. Automatic Mode – Smart Irrigation

The soil moisture sensor continuously checks the soil condition.

```text
Soil Moisture Sensor
        ↓
      Arduino
        ↓
Compare with Threshold
      ↙       ↘
   Dry Soil   Moist Soil
      ↓           ↓
   Pump ON      Pump OFF
```

- Soil moisture below threshold → **Pump ON**
- Sufficient moisture → **Pump OFF**
- DHT11 measures temperature and humidity
- Automatic irrigation works even when the robot is not moving

## 🧩 System Architecture
![](assets/image2.png)

## 🔩 Hardware Components

| Component | Purpose |
|---|---|
| Arduino | Main controller |
| DC Motors with Wheels | Robot movement |
| L298N Motor Driver | Controls DC motors |
| Soil Moisture Sensor | Detects soil dryness |
| DHT11 | Measures temperature and humidity |
| Water Pump | Irrigation |
| Relay / Transistor | Pump switching |
| HC-05 Bluetooth Module | Wireless control |
| Battery | Power supply |
| Robot Chassis | Structural platform |
| Pipes and Wires | Water delivery and electrical connections |

## 🧠 Control Logic

The Arduino continuously monitors Bluetooth commands and sensor inputs and controls the motors and pump accordingly.

### Manual Control

```text
Bluetooth Command
       ↓
HC-05
       ↓
Arduino
       ↓
Decode Command
       ↓
Motor Driver
       ↓
Robot Movement
```

### Automatic Irrigation

```text
Read Soil Moisture
       ↓
Compare Threshold
       ↓
 ┌───────────────┐
 │ Moisture Low? │
 └───────┬───────┘
       Yes / No
       ↓     ↓
   Pump ON  Pump OFF
```

## 📱 Mobile Application

It was developed using **MIT App Inventor** for wireless control.

## 📊 Final Outcome

- Wireless robot movement
- Soil moisture monitoring
- Manual pump control
- Automatic irrigation
- Temperature and humidity display
- Integration of mechanical, electrical, and software systems

![](assets/image5.jpeg)


## 🏷️ Technologies Used

`Arduino` `Embedded C` `Bluetooth` `HC-05` `MIT App Inventor` `Soil Moisture Sensor` `DHT11` `L298N` `Relay` `Robotics` `Smart Agriculture`


