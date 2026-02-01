# Gesture-Controlled Car Project

## Description

The Smart Glove is an innovative assistive technology project designed to help individuals with mobility challenges navigate safely using gesture-controlled commands. This Arduino-based system combines RF communication, ultrasonic obstacle detection, motor control, and emergency alert functionality to create a smart mobility assistance device.

## Features

### 🎮 Gesture Control
- **RF Communication**: Wireless control via RF module for remote operation
- **Multiple Movement Commands**: Forward, backward, left turn, right turn, and stop
- **Real-time Response**: Immediate reaction to gesture commands

### 🚨 Safety Features
- **Obstacle Detection**: Ultrasonic sensor (HC-SR04) for automatic collision avoidance
- **Maximum Distance Threshold**: Configurable obstacle detection range (35cm default)
- **Automatic Stop**: Emergency braking when obstacles are detected during forward movement
- **Visual Indicators**: LED feedback for movement status

### 📱 Emergency Alert System
- **GSM Integration**: Emergency SMS alerts via GSM module
- **Health Monitoring Alerts**: 
  - Heart rate emergency notifications
  - Oxygen level emergency alerts
- **General Emergency**: Manual emergency alert functionality
- **Customizable Recipients**: Configurable emergency contact numbers

### ⚙️ Motor Control
- **Dual Motor System**: Independent control for movement and steering
- **Variable Speed Control**: PWM-based speed regulation (0-255)
- **Precise Movement**: Separate functions for each direction and turning

## Hardware Requirements

### Microcontroller
- Arduino Uno R3 
- Operating voltage: 5V

### Communication Modules
- RF Module (433MHz)
- GSM Module (SIM800L)

### Sensors
- HC-SR04 Ultrasonic Distance Sensor

### Actuators
- 2x DC Motors with Motor Driver (L298N recommended)
- LED Indicator
- Buzzer (optional)

### Power Supply
- Battery pack suitable for motors and electronics
- Voltage regulator for stable power distribution

## Pin Configuration

| Component | Arduino Pin | Function |
|-----------|-------------|-----------|
| RF Module | Pin 2, 3 | RX, TX |
| LED | Pin 12 | Status Indicator |
| Ultrasonic Trig | A0 | Trigger Pin |
| Ultrasonic Echo | A1 | Echo Pin |
| Motor A | Pin 5, 7, 6 | IN1, IN2, ENA |
| Motor B | Pin 8, 10, 9 | IN3, IN4, ENB |
| GSM Module | Pin 0, 1 | RX, TX (Hardware Serial) |

## Software Architecture

### Core Functions

- **setup()**: Initialize all pins and serial communications
- **loop()**: Main program loop handling RF commands and obstacle detection
- **dis()**: Ultrasonic distance measurement
- **Movement Functions**: FD(), BK(), ST(), LT(), RT(), TT()
- **Emergency Functions**: SMS_ALERT(), Emergency_SMS_HR(), Emergency_SMS_O2()

### Command Protocol

| Command | Function | Description |
|---------|----------|-------------|
| 'F' | Forward | Move forward (with obstacle check) |
| 'B' | Backward | Move backward |
| 'L' | Left | Turn left |
| 'R' | Right | Turn right |
| 'S' | Stop | Stop all movement |
| 'T' | Turn Stop | Stop turning only |
| 'E' | Emergency | Send general emergency alert |
| 'K' | O2 Alert | Send oxygen level emergency SMS |
| 'H' | HR Alert | Send heart rate emergency SMS |

## Installation and Setup

### 1. Hardware Assembly
1. Connect all components according to the pin configuration table
2. Ensure proper power distribution to all modules
3. Test individual components before final assembly

### 2. Software Installation
1. Install PlatformIO IDE or Arduino IDE
2. Clone this repository
3. Open the project in your IDE
4. Configure the board settings in platformio.ini
5. Update phone numbers in emergency SMS functions

### 3. Configuration
1. Modify `MAX_DIS` for obstacle detection range
2. Adjust `MAX_SPEED` for motor speed control
3. Update emergency contact numbers in SMS functions
4. Calibrate sensors as needed

### 4. Upload and Test
```bash
# Using PlatformIO
platformio run --target upload

# Monitor serial output
platformio device monitor
```

## Usage

1. **Power On**: Ensure all modules are properly powered
2. **Pairing**: Establish RF communication between glove and receiver
3. **Gesture Control**: Use predefined gestures to control movement
4. **Emergency Response**: Activate emergency alerts when needed
5. **Safety**: Always monitor obstacle detection feedback

## Troubleshooting

### Common Issues
- **No RF Response**: Check RF module connections and power
- **False Obstacle Detection**: Adjust ultrasonic sensor mounting and MAX_DIS value
- **SMS Not Sending**: Verify GSM module SIM card and network connection
- **Motor Issues**: Check motor driver connections and power supply

### Debug Mode
Enable serial monitoring to view real-time system status and sensor readings.

## Authors

Hossam Mamdouh

## Contributing

Feel free to contribute to this project by:
- Reporting bugs
- Suggesting new features
- Submitting pull requests
- Improving documentation

## License

This project is open-source and available under the MIT License.
---

*This project aims to improve accessibility and independence for individuals with mobility challenges through innovative assistive technology.*
