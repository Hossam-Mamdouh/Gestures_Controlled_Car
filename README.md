# Gesture-Controlled Car with Health Monitoring

A wireless hand gesture-controlled car system with integrated real-time health monitoring capabilities. This project consists of two main components: a Smart Glove (transmitter) that reads hand movements and vital signs, and a Car (receiver) that responds to gesture commands while providing obstacle detection and emergency alert functionality.

## Overview

This innovative assistive technology project helps individuals with mobility challenges navigate safely using gesture-controlled commands. The Smart Glove equipped with sensors reads hand movements to control the car wirelessly while simultaneously monitoring the user's vital signs, creating a comprehensive mobility assistance device with health tracking.

## System Architecture

### **Smart Glove (Transmitter)**
- Gesture detection via 3-axis accelerometer
- Health monitoring with bio sensors
- RF transmission of control commands
- Real-time vital signs display

### **Car (Receiver)**
- RF command reception and processing
- Dual motor system for movement
- Ultrasonic obstacle detection
- GSM emergency alert system

## Features

### 🎮 **Gesture Control**
- **Forward/Backward Movement**: X-axis tilt control
- **Left/Right Turning**: Y-axis tilt control  
- **Emergency Stop**: Z-axis gesture detection
- **Wireless RF Communication**: Real-time command transmission (433MHz)
- **Multiple Movement Commands**: Forward, backward, left turn, right turn, and stop
- **Real-time Response**: Immediate reaction to gesture commands

### 💓 **Health Monitoring**
- **Heart Rate Monitoring**: Real-time BPM tracking with SparkFun Bio Sensor Hub
- **Blood Oxygen Levels**: SpO2 measurement
- **LCD Display**: Live vital signs display on 16x2 I2C screen
- **Health Alerts**: Automatic emergency notifications

### 🚨 **Safety Features**
- **Obstacle Detection**: HC-SR04 ultrasonic sensor for automatic collision avoidance
- **Maximum Distance Threshold**: Configurable obstacle detection range (35cm default)
- **Automatic Stop**: Emergency braking when obstacles detected during forward movement
- **High Heart Rate Alert**: Warning when BPM > 100
- **Low Oxygen Alert**: Warning when SpO2 < 90%
- **Emergency SMS**: Automatic distress signal transmission via GSM
- **Real-time Status Updates**: Continuous health monitoring
- **Visual Indicators**: LED feedback for movement status

## Hardware Components

### **Smart Glove Components**

#### Microcontroller
- Arduino Uno (ATmega328P)
- Operating voltage: 5V

#### Sensors
- 3-axis Accelerometer (X: A0, Y: A1, Z: A2)
- SparkFun Bio Sensor Hub (MAX32664 + MAX30101)
  - Reset Pin: Digital Pin 4
  - MFIO Pin: Digital Pin 5

#### Communication
- RF Module 433MHz (RX: Pin 3, TX: Pin 2)

#### Display
- 16x2 I2C LCD Display (Address: 0x27)

#### Communication Protocols
- I2C: Bio sensor and LCD communication
- SoftwareSerial: RF wireless communication
- Hardware Serial: Debug and monitoring (9600 baud)

### **Car Components**

#### Microcontroller
- Arduino Uno R3
- Operating voltage: 5V

#### Communication Modules
- RF Module (433MHz) - Pin 2, 3 (RX, TX)
- GSM Module (SIM800L) - Pin 0, 1 (RX, TX)

#### Sensors
- HC-SR04 Ultrasonic Distance Sensor
  - Trigger: A0
  - Echo: A1

#### Actuators
- 2x DC Motors with Motor Driver (L298N recommended)
- LED Indicator (Pin 12)
- Buzzer (optional)

#### Power Supply
- Battery pack suitable for motors and electronics
- Voltage regulator for stable power distribution

## Pin Configuration

### **Smart Glove Pin Mapping**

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

### **Car Pin Mapping**

| Component | Arduino Pin | Function |
|-----------|-------------|-----------|
| RF Module | Pin 2, 3 | RX, TX |
| LED | Pin 12 | Status Indicator |
| Ultrasonic Trig | A0 | Trigger Pin |
| Ultrasonic Echo | A1 | Echo Pin |
| Motor A | Pin 5, 7, 6 | IN1, IN2, ENA |
| Motor B | Pin 8, 10, 9 | IN3, IN4, ENB |
| GSM Module | Pin 0, 1 | RX, TX (Hardware Serial) |

## Control Commands

The glove sends single-character commands via RF that the car interprets:

| Command | Description | Trigger Condition | Car Action |
|---------|-------------|-------------------|------------|
| `F` | Forward | X-axis > 550 | Move forward (with obstacle check) |
| `B` | Backward | X-axis < 450 | Move backward |
| `L` | Turn Left | Y-axis > 550 | Turn left |
| `R` | Turn Right | Y-axis < 450 | Turn right |
| `S` | Stop X-axis | X-axis 450-550 | Stop all movement |
| `T` | Straight Y-axis | Y-axis 450-550 | Stop turning only |
| `E` | Emergency Stop | Z-axis < 430 | Send general emergency alert |
| `H` | Health Alert - High HR | Heart rate > 100 | Send heart rate emergency SMS |
| `K` | Health Alert - Low O2 | Oxygen < 90% | Send oxygen level emergency SMS |

## Software Architecture

### **Project Structure**
```
Gestures_Controlled_Car/
├── Smart_Glove/
│   ├── src/
│   │   └── main.cpp          # Glove control logic
│   ├── include/
│   │   └── main.h            # Header definitions
│   ├── platformio.ini        # Glove configuration
│   └── README.md
└── Car/
    ├── src/
    │   └── main.cpp          # Car control logic
    ├── include/
    │   └── main.h            # Header definitions
    ├── platformio.ini        # Car configuration
    └── README.md
```

### **Smart Glove Key Functions**
- `directions(int x, int y)` - Processes accelerometer data for movement control
- `setup()` - Initializes hardware components and sensors
- `loop()` - Main control loop for sensor reading and command processing

### **Car Key Functions**
- `setup()` - Initialize all pins and serial communications
- `loop()` - Main program loop handling RF commands and obstacle detection
- `dis()` - Ultrasonic distance measurement
- **Movement Functions**: `FD()`, `BK()`, `ST()`, `LT()`, `RT()`, `TT()`
- **Emergency Functions**: `SMS_ALERT()`, `Emergency_SMS_HR()`, `Emergency_SMS_O2()`

### **Dependencies**

**Smart Glove**
- `marcoschwartz/LiquidCrystal_I2C@^1.1.2` - I2C LCD control
- `sparkfun/SparkFun Bio Sensor Hub Library@^1.1` - Bio sensor interface

**Car**
- Standard Arduino libraries for motor control and serial communication

## Installation and Setup

### **Prerequisites**
- PlatformIO IDE or VS Code with PlatformIO extension
- 2x Arduino Uno boards
- All required hardware components
- SIM card for GSM module (for emergency alerts)

### **Setup Steps**

#### 1. Hardware Assembly

**Smart Glove Assembly**
1. Connect accelerometer to analog pins A0, A1, A2
2. Wire bio sensor hub (I2C) to SDA/SCL pins
3. Connect LCD display via I2C
4. Attach RF transmitter module
5. Ensure proper power distribution to all modules

**Car Assembly**
1. Connect motors to motor driver (L298N)
2. Wire ultrasonic sensor to A0 (Trig) and A1 (Echo)
3. Attach RF receiver module
4. Connect GSM module to hardware serial
5. Install LED indicator on pin 12
6. Test individual components before final assembly

#### 2. Software Installation

**Clone the repository**
```bash
git clone [repository-url]
cd Gestures_Controlled_Car
```

**Smart Glove Setup**
```bash
cd Smart_Glove
pio lib install
pio run
pio run --target upload
```

**Car Setup**
```bash
cd Car
pio lib install
pio run
pio run --target upload
```

#### 3. Configuration

**Smart Glove Configuration**
```cpp
// Alarm Thresholds
#define Oxygen_Alarm_Level    90   // SpO2 threshold (%)
#define BPM_Alarm_Level       100  // Heart rate threshold (BPM)

// Movement Sensitivity
#define ANGLE_MAX 550  // Maximum tilt threshold
#define ANGLE_MIN 450  // Minimum tilt threshold
```

**Car Configuration**
```cpp
// Obstacle Detection
#define MAX_DIS 35  // Maximum detection distance (cm)

// Motor Speed
#define MAX_SPEED 255  // PWM value (0-255)
```

**Emergency Contact Setup**
Update phone numbers in the car's emergency SMS functions:
```cpp
// In Emergency_SMS_HR(), Emergency_SMS_O2(), SMS_ALERT()
Serial.println("AT+CMGS=\"+1234567890\"");  // Replace with actual number
```

## Usage

### **Getting Started**

1. **Power On Both Systems**
   - Power the Smart Glove Arduino
   - Power the Car Arduino and motors
   - Ensure GSM module has network connection

2. **Initialize Smart Glove**
   - Arduino will initialize sensors and display
   - LCD shows "Wireless Hand Control Robot"
   - Wait for bio sensor calibration
   - Wear the glove ensuring bio sensor makes good contact with skin

3. **Establish RF Communication**
   - RF modules should auto-pair (same frequency)
   - LED on car should indicate connection status

4. **Begin Operation**
   - **Tilt forward/back** for forward/backward movement
   - **Tilt left/right** for turning
   - **Quick Z-axis movement** for emergency stop
   - Monitor vitals on LCD display

5. **Monitor Safety Features**
   - Car automatically stops when obstacles detected within 35cm
   - Health alerts trigger automatically when thresholds exceeded
   - Emergency SMS sent for critical situations

### **Gesture Guide**

| Hand Movement | Axis Reading | Command Sent | Car Response |
|--------------|--------------|--------------|--------------|
| Tilt Up | X > 550 | F | Forward (if clear) |
| Tilt Down | X < 450 | B | Backward |
| Tilt Left | Y > 550 | L | Turn Left |
| Tilt Right | Y < 450 | R | Turn Right |
| Neutral X | X 450-550 | S | Stop Movement |
| Neutral Y | Y 450-550 | T | Stop Turning |
| Quick Shake | Z < 430 | E | Emergency Alert |

## Troubleshooting

### **Smart Glove Issues**

**Sensor not detected**
- Check I2C connections (SDA/SCL)
- Verify sensor power supply
- Ensure proper bio sensor contact with skin
- Test with I2C scanner sketch

**Inaccurate gesture readings**
- Calibrate accelerometer thresholds
- Check for loose connections
- Verify analog pin connections

**LCD not displaying**
- Verify I2C address (default 0x27)
- Check SDA/SCL connections
- Adjust LCD contrast potentiometer

### **Car Issues**

**No RF Response**
- Check RF module connections and power
- Verify both modules on same frequency (433MHz)
- Test RF modules separately
- Check baud rate settings (9600)

**False Obstacle Detection**
- Adjust ultrasonic sensor mounting angle
- Modify MAX_DIS value
- Check for interference from other objects
- Clean sensor surfaces

**Motors Not Responding**
- Check motor driver connections
- Verify power supply voltage and current
- Test motors independently
- Check PWM pin connections

**SMS Not Sending**
- Verify GSM module SIM card and network connection
- Check antenna connection
- Ensure sufficient power to GSM module
- Update APN settings if required
- Verify phone number format

### **System Integration Issues**

**Commands received but not executed**
- Check car's serial monitor for received commands
- Verify command interpretation logic
- Test emergency stop functionality

**Delayed response**
- Check RF transmission power
- Reduce distance between modules
- Minimize interference sources
- Verify baud rates match

### **Debug Mode**

**Smart Glove Debug**
```cpp
#define DEBUG true
// Monitor Serial output at 9600 baud
```

**Car Debug**
- Enable serial monitoring to view real-time system status
- Monitor RF command reception
- Check distance sensor readings
- Verify motor control signals

## Memory Usage

### **Smart Glove**
- **RAM**: 49.4% (1012/2048 bytes)
- **Flash**: 30.6% (9878/32256 bytes)

### **Car**
- RAM and Flash usage depends on final implementation

## Performance Specifications

- **RF Range**: Up to 100m (line of sight)
- **Response Time**: <100ms
- **Obstacle Detection Range**: 2cm - 400cm
- **Heart Rate Range**: 60-100 BPM (normal)
- **SpO2 Range**: 95-100% (normal)
- **Operating Temperature**: 0°C - 50°C
- **Battery Life**: Varies based on usage and battery capacity

## Safety Guidelines

⚠️ **Important Safety Notes**

1. **Medical Disclaimer**: This device is for experimental purposes only. For medical applications, proper calibration and certification would be required.
2. **Always supervise** the car during operation
3. **Test in controlled environment** before regular use
4. **Check battery levels** regularly
5. **Ensure emergency contacts** are correctly configured
6. **Do not rely solely** on health monitoring for medical decisions
7. **Keep RF modules** away from water and moisture
8. **Proper ventilation** for motor driver to prevent overheating

## Future Enhancements

- [ ] Add GPS tracking for location monitoring
- [ ] Implement voice feedback system
- [ ] Add camera for remote viewing
- [ ] Integrate machine learning for gesture recognition
- [ ] Develop mobile app for monitoring and control
- [ ] Add temperature sensor for environmental monitoring
- [ ] Implement data logging to SD card
- [ ] Create web dashboard for real-time monitoring

## Contributing

We welcome contributions to this project! Here's how you can help:

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/AmazingFeature`)
3. Commit your changes (`git commit -m 'Add some AmazingFeature'`)
4. Push to the branch (`git push origin feature/AmazingFeature`)
5. Open a Pull Request

### **Contribution Areas**
- Reporting bugs
- Suggesting new features
- Improving documentation
- Code optimization
- Adding test cases
- Hardware design improvements

## License

This project is open-source and available under the MIT License. See the LICENSE file for details.

## Authors

**Hossam Mamdouh**

## Acknowledgments

- SparkFun for the Bio Sensor Hub Library
- Arduino community for extensive documentation
- PlatformIO for the development platform
- All contributors and testers

## Support

For issues, questions, or suggestions:
- Open an issue on GitHub
- Contact the maintainers
- Check existing documentation and troubleshooting section

---

**Project Status**: Active Development

*This project aims to improve accessibility and independence for individuals with mobility challenges through innovative assistive technology while providing peace of mind through integrated health monitoring.*
