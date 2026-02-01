# Gesture-Controlled Car Project

A wireless hand gesture-controlled car with integrated health monitoring capabilities.

## Overview

This project combines gesture-based car control with real-time health monitoring using a smart glove equipped with sensors. The glove reads hand movements to control a car wirelessly while simultaneously monitoring the user's vital signs.

## Features

### 🎮 **Gesture Control**
- **Forward/Backward Movement**: X-axis tilt control
- **Left/Right Turning**: Y-axis tilt control  
- **Emergency Stop**: Z-axis gesture detection
- **Wireless RF Communication**: Real-time command transmission

### 💓 **Health Monitoring**
- **Heart Rate Monitoring**: Real-time BPM tracking
- **Blood Oxygen Levels**: SpO2 measurement
- **LCD Display**: Live vital signs display
- **Health Alerts**: Automatic emergency notifications

### 🚨 **Safety Features**
- **High Heart Rate Alert**: Warning when BPM > 100
- **Low Oxygen Alert**: Warning when SpO2 < 90%
- **Emergency SMS**: Automatic distress signal transmission
- **Real-time Status Updates**: Continuous health monitoring

## Hardware Components

### **Microcontroller**
- Arduino Uno (ATmega328P)

### **Sensors**
- 3-axis Accelerometer (X: A0, Y: A1, Z: A2)
- SparkFun Bio Sensor Hub (MAX32664 + MAX30101)
  - Reset Pin: Digital Pin 4
  - MFIO Pin: Digital Pin 5

### **Communication**
- SoftwareSerial RF Module (RX: Pin 3, TX: Pin 2)

### **Display**
- 16x2 I2C LCD Display (Address: 0x27)

### **Communication Protocols**
- I2C: Bio sensor and LCD communication
- SoftwareSerial: RF wireless communication
- Hardware Serial: Debug and monitoring (9600 baud)

## Pin Configuration

| Component | Pin | Description |
|-----------|-----|-------------|
| X-Axis | A0 | Accelerometer X-axis |
| Y-Axis | A1 | Accelerometer Y-axis |
| Z-Axis | A2 | Accelerometer Z-axis |
| Bio Sensor Reset | 4 | MAX32664 reset pin |
| Bio Sensor MFIO | 5 | MAX32664 MFIO pin |
| RF RX | 3 | RF module receive |
| RF TX | 2 | RF module transmit |
| SDA | A4 | I2C data line |
| SCL | A5 | I2C clock line |

## Control Commands

The glove sends single-character commands via RF:

| Command | Description | Trigger Condition |
|---------|-------------|-------------------|
| `F` | Forward | X-axis > 550 |
| `B` | Backward | X-axis < 450 |
| `L` | Turn Left | Y-axis > 550 |
| `R` | Turn Right | Y-axis < 450 |
| `S` | Stop X-axis | X-axis 450-550 |
| `T` | Straight Y-axis | Y-axis 450-550 |
| `E` | Emergency Stop | Z-axis < 430 |
| `H` | Health Alert - High HR | Heart rate > 100 |
| `K` | Health Alert - Low O2 | Oxygen < 90% |

## Software Architecture

### **Files Structure**
```
├── src/
│   └── main.cpp          # Main program logic
├── include/
│   └── main.h            # Header definitions and declarations  
└── platformio.ini        # Project configuration and dependencies
```

### **Key Functions**
- `directions(int x, int y)` - Processes accelerometer data for movement control
- `setup()` - Initializes hardware components and sensors
- `loop()` - Main control loop for sensor reading and command processing

### **Dependencies**
- `marcoschwartz/LiquidCrystal_I2C@^1.1.2` - I2C LCD control
- `sparkfun/SparkFun Bio Sensor Hub Library@^1.1` - Bio sensor interface

## Installation

### **Prerequisites**
- PlatformIO IDE or VS Code with PlatformIO extension
- Arduino Uno board
- Required hardware components

### **Setup Steps**
1. **Clone the repository**
   ```bash
   git clone [repository-url]
   cd Smart_Glove
   ```

2. **Install dependencies**
   ```bash
   pio lib install
   ```

3. **Build the project**
   ```bash
   pio run
   ```

4. **Upload to Arduino**
   ```bash
   pio run --target upload
   ```

## Configuration

### **Alarm Thresholds**
```cpp
#define Oxygen_Alarm_Level    90   // SpO2 threshold (%)
#define BPM_Alarm_Level       100  // Heart rate threshold (BPM)
```

### **Movement Sensitivity**
```cpp
#define ANGLE_MAX 550  // Maximum tilt threshold
#define ANGLE_MIN 450  // Minimum tilt threshold
```

## Usage

1. **Power on the device** - Arduino will initialize sensors and display
2. **Wear the glove** - Ensure bio sensor makes good contact with skin
3. **Wait for sensor calibration** - LCD will show "Wireless Hand Control Robot"
4. **Begin operation** - Move hand to control robot:
   - Tilt forward/back for movement
   - Tilt left/right for turning
   - Quick Z-axis movement for emergency stop
5. **Monitor vitals** - LCD displays real-time heart rate and oxygen levels

## Troubleshooting

### **Common Issues**

**Sensor not detected**
- Check I2C connections (SDA/SCL)
- Verify sensor power supply
- Ensure proper bio sensor contact

**RF communication failure**
- Verify RF module connections
- Check baud rate settings (9600)
- Ensure RF modules are paired

**Inaccurate readings**
- Calibrate accelerometer thresholds
- Clean bio sensor contact area
- Check for loose connections

### **Debug Mode**
Enable debug output by setting:
```cpp
#define DEBUG true
```

## Memory Usage

- **RAM**: 49.4% (1012/2048 bytes)
- **Flash**: 30.6% (9878/32256 bytes)

## Contributing

1. Fork the repository
2. Create a feature branch
3. Commit your changes
4. Push to the branch
5. Create a Pull Request

## License

This project is open source. Please check the LICENSE file for details.

## Authors

Hossam Mamdouh

---

**Note**: This device is for experimental purposes. For medical applications, proper calibration and certification would be required.
